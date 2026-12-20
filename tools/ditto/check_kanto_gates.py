#!/usr/bin/env python3
"""Whole-Kanto reachability checker: which maps can the player reach in a given story state?

Usage:
  python3 tools/ditto/check_kanto_gates.py                 # every story state: reachable maps, gate table, bypasses
  python3 tools/ditto/check_kanto_gates.py --state brock   # one story state only
  python3 tools/ditto/check_kanto_gates.py --paths         # print the full path for every bypass found
  python3 tools/ditto/check_kanto_gates.py --markdown      # tables in the form docs/ditto/kanto_gates.md uses
  python3 tools/ditto/check_kanto_gates.py --self-check    # reproduce results the in-game tests prove
  python3 tools/ditto/check_kanto_gates.py --reach MAP [--state S]   # path to a map in a state
  python3 tools/ditto/check_kanto_gates.py --list          # story states and the roadblock rules

The model (the engine rules are those of src/field_player_avatar.c, src/event_object_movement.c and
src/metatile_behavior.c):
  * every Kanto map's collision, elevation and metatile behaviour (data/layouts/*/map.bin and each
    tileset's metatile_attributes.bin); directionally impassable edges; one-way ledges; elevation
    mismatches (water is elevation 1, land 3, 0 and 15 are "any"); Surf starts only from land at
    elevation 3 facing surfable water and ends only on elevation 3; waterfalls need Waterfall;
    currents, spinner arrows and stop tiles slide the player the way the engine does;
  * warps (any step onto a warp tile), map connections with their offsets, Rock Climb spots;
  * object events: each is present unless its `flag` is set; stationary NPCs, trainers, boats and
    Snorlax block their tile; item balls and wandering NPCs do not (a wanderer cannot block for
    long); cut trees need Cut, rocks Rock Smash, boulders Strength (a boulder is taken as movable
    whenever the tile beyond it is open, which over-approximates);
  * hand-scripted roadblocks (the ROADBLOCKS table below): coordinate triggers that push the player
    back, objects a script moves, each with the condition (story flags, vars, items) under which it
    holds;
  * story states: a cumulative set of badges, HMs, flags, vars and items, in FireRed's order.

What it does NOT model (so a "gate holds" claim is only as good as this list):
  Fly, Teleport, Dig and Escape Rope, whiting out to a Pokemon Center, the Mach/Acro bike's extra
  moves, NPC movement (wanderers, an NPC that steps aside when spoken to, NPCs a script moves that
  are not in the table), trainer line of sight, scripts that change tiles at run time
  (setmetatile: Rocket Hideout barriers, locked doors), item-gated doors that are not in the table,
  Safari Zone steps, Hoenn and Johto (a map outside Kanto is recorded as an EXIT and not entered),
  and anything a coordinate trigger or map script does that is not in ROADBLOCKS.
Reachability errs toward "reachable" (boulders, wanderers, unmodelled one-shot scenes), so "this
gate holds" is the safer claim and "this is a bypass" is a candidate to confirm in game.
"""
import argparse
import json
import re
import sys
from collections import deque
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import render_map  # noqa: E402

# --------------------------------------------------------------------------------------------
# Engine constants
# --------------------------------------------------------------------------------------------
N, S, W, E = "N", "S", "W", "E"
DIRS = {N: (0, -1), S: (0, 1), W: (-1, 0), E: (1, 0)}
OPP = {N: S, S: N, W: E, E: W}


def parse_mb():
    text = (REPO / "include/constants/metatile_behaviors.h").read_text()
    body = text[text.index("enum"):]
    body = body[body.index("{") + 1: body.index("}")]
    body = re.sub(r"//.*", "", body)
    names = re.findall(r"MB_\w+", body)
    return {n: i for i, n in enumerate(names)}


MB = parse_mb()


def mbset(*names):
    return frozenset(MB[n] for n in names if n in MB)


BLOCKS = {  # directions in which a behaviour closes the edge of its tile (MetatileBehavior_Is*Blocked)
    N: mbset("MB_IMPASSABLE_NORTH", "MB_IMPASSABLE_NORTHEAST", "MB_IMPASSABLE_NORTHWEST", "MB_IMPASSABLE_SOUTH_AND_NORTH"),
    S: mbset("MB_IMPASSABLE_SOUTH", "MB_IMPASSABLE_SOUTHEAST", "MB_IMPASSABLE_SOUTHWEST", "MB_IMPASSABLE_SOUTH_AND_NORTH"),
    E: mbset("MB_IMPASSABLE_EAST", "MB_IMPASSABLE_NORTHEAST", "MB_IMPASSABLE_SOUTHEAST", "MB_IMPASSABLE_WEST_AND_EAST",
             "MB_SECRET_BASE_BREAKABLE_DOOR"),
    W: mbset("MB_IMPASSABLE_WEST", "MB_IMPASSABLE_NORTHWEST", "MB_IMPASSABLE_SOUTHWEST", "MB_IMPASSABLE_WEST_AND_EAST",
             "MB_SECRET_BASE_BREAKABLE_DOOR"),
}
LEDGE = {E: MB["MB_JUMP_EAST"], W: MB["MB_JUMP_WEST"], N: MB["MB_JUMP_NORTH"], S: MB["MB_JUMP_SOUTH"]}
SURFABLE = mbset("MB_POND_WATER", "MB_INTERIOR_DEEP_WATER", "MB_DEEP_WATER", "MB_WATERFALL", "MB_SOOTOPOLIS_DEEP_WATER",
                 "MB_OCEAN_WATER", "MB_NO_SURFACING", "MB_SEAWEED", "MB_SEAWEED_NO_SURFACING", "MB_EASTWARD_CURRENT",
                 "MB_WESTWARD_CURRENT", "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT", "MB_WATER_DOOR",
                 "MB_WATER_SOUTH_ARROW_WARP", "MB_UNUSED_6F")
FISHABLE = mbset("MB_POND_WATER", "MB_OCEAN_WATER", "MB_INTERIOR_DEEP_WATER", "MB_DEEP_WATER", "MB_SOOTOPOLIS_DEEP_WATER",
                 "MB_EASTWARD_CURRENT", "MB_WESTWARD_CURRENT", "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT")
WATERFALL = MB["MB_WATERFALL"]
CURRENT = {MB["MB_EASTWARD_CURRENT"]: E, MB["MB_WESTWARD_CURRENT"]: W, MB["MB_NORTHWARD_CURRENT"]: N,
           MB["MB_SOUTHWARD_CURRENT"]: S}
SPIN = {MB["MB_SPIN_RIGHT"]: E, MB["MB_SPIN_LEFT"]: W, MB["MB_SPIN_UP"]: N, MB["MB_SPIN_DOWN"]: S}
SPIN_STOP = MB["MB_STOP_SPINNING"]
ELEV_ANY, ELEV_SURF, ELEV_LAND, ELEV_MULTI = 0, 1, 3, 15
# Warps (src/field_control_avatar.c): stepping onto a warp tile whose behaviour is in STEP_WARP warps;
# pressing north at an animated door warps even though the door tile has collision; an arrow warp
# fires when the player stands on it and presses its direction.
DOOR_WARP = MB["MB_ANIMATED_DOOR"]
STEP_WARP = mbset("MB_ANIMATED_DOOR", "MB_LADDER", "MB_UP_ESCALATOR", "MB_DOWN_ESCALATOR", "MB_NON_ANIMATED_DOOR", "MB_WATER_DOOR",
                  "MB_DEEP_SOUTH_WARP", "MB_AQUA_HIDEOUT_WARP", "MB_MT_PYRE_HOLE", "MB_MOSSDEEP_GYM_WARP", "MB_BRIDGE_OVER_OCEAN",
                  "MB_LAVARIDGE_GYM_B1F_WARP", "MB_LAVARIDGE_GYM_1F_WARP")
ARROW_WARP = {N: mbset("MB_NORTH_ARROW_WARP", "MB_STAIRS_OUTSIDE_ABANDONED_SHIP"),
              S: mbset("MB_SOUTH_ARROW_WARP", "MB_WATER_SOUTH_ARROW_WARP", "MB_SHOAL_CAVE_ENTRANCE"),
              W: mbset("MB_WEST_ARROW_WARP"), E: mbset("MB_EAST_ARROW_WARP")}


def field_move_badges():
    text = (REPO / "include/constants/ditto_field_moves.h").read_text()
    return {m.group(1): m.group(2) for m in re.finditer(r"#define FIELD_MOVE_BADGE_(\w+)\s+(FLAG_\w+)", text)}


BADGE = field_move_badges()  # e.g. CUT -> FLAG_BADGE01_GET

# --------------------------------------------------------------------------------------------
# Map data
# --------------------------------------------------------------------------------------------
STATIONARY_EXCLUDE = ("WANDER", "WALK_", "PATROL", "COPY", "JOG", "RUN")


class Obj:
    __slots__ = ("idx", "local_id", "gfx", "x", "y", "elev", "move", "flag", "trainer", "script", "kind")


class MapData:
    pass


class World:
    def __init__(self):
        groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
        names = [m for k, v in groups.items() if k.startswith("gMapGroup_Kanto") for m in v]
        names += groups["gMapGroup_DittoSeaLink"]
        self.layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"]}
        self.dirs = render_map.tileset_dirs()
        self.attr_cache = {}
        self.maps = {}      # map id (MAP_X) -> MapData
        self.by_name = {}
        for n in names:
            m = self.load(n)
            self.maps[m.id] = m
            self.by_name[n] = m
        self.rock_climb = self.load_rock_climb()
        for m in self.maps.values():
            self.link(m)

    def attrs(self, lay):
        key = (lay["primary_tileset"], lay["secondary_tileset"])
        if key not in self.attr_cache:
            self.attr_cache[key] = tuple((self.dirs[t] / "metatile_attributes.bin").read_bytes() for t in key)
        return self.attr_cache[key]

    def load(self, name):
        ev = json.loads((REPO / "data/maps" / name / "map.json").read_text())
        lay = self.layouts[ev["layout"]]
        pa, sa = self.attrs(lay)
        w, h = lay["width"], lay["height"]
        data = (REPO / lay["blockdata_filepath"]).read_bytes()
        m = MapData()
        m.name, m.id, m.w, m.h, m.raw = name, ev["id"], w, h, ev
        m.beh, m.col, m.elev = [0] * (w * h), [0] * (w * h), [0] * (w * h)
        for i in range(w * h):
            v = int.from_bytes(data[i * 2:i * 2 + 2], "little")
            mt = v & 0x3FF
            a = pa if mt < 512 else sa
            j = (mt if mt < 512 else mt - 512) * 2
            m.beh[i] = int.from_bytes(a[j:j + 2], "little") & 0xFF
            m.col[i] = (v >> 10) & 3
            m.elev[i] = v >> 12
        m.objs = []
        for i, o in enumerate(ev.get("object_events", [])):
            ob = Obj()
            ob.idx, ob.local_id = i, o.get("local_id")
            ob.gfx = o.get("graphics_id", "")
            ob.x, ob.y, ob.elev = o["x"], o["y"], int(o.get("elevation", 0))
            ob.move, ob.flag = o.get("movement_type", ""), o.get("flag", "0")
            ob.trainer, ob.script = o.get("trainer_type", ""), o.get("script", "")
            ob.kind = self.classify(ob)
            m.objs.append(ob)
        m.warps = ev.get("warp_events", [])
        m.warp_at = {}
        for i, wp in enumerate(m.warps):
            m.warp_at.setdefault((wp["x"], wp["y"]), i)
        m.conns = [c for c in (ev.get("connections") or []) if c["direction"] in ("up", "down", "left", "right")]
        return m

    @staticmethod
    def classify(ob):
        g = ob.gfx
        if g == "OBJ_EVENT_GFX_CUTTABLE_TREE":
            return "cut"
        if g == "OBJ_EVENT_GFX_BREAKABLE_ROCK":
            return "smash"
        if g == "OBJ_EVENT_GFX_PUSHABLE_BOULDER":
            return "boulder"
        if g == "OBJ_EVENT_GFX_ITEM_BALL":
            return "item"
        if not g or "INVISIBLE" in ob.move:
            return "none"
        if any(t in ob.move for t in STATIONARY_EXCLUDE):
            return "wander"
        return "npc"

    def link(self, m):
        m.warp_dest = []
        for wp in m.warps:
            d = self.maps.get(wp["dest_map"])
            try:
                wid = int(wp["dest_warp_id"])
            except ValueError:
                wid = -1
            if d is not None and 0 <= wid < len(d.warps):
                m.warp_dest.append((d.id, d.warps[wid]["x"], d.warps[wid]["y"]))
            else:
                m.warp_dest.append((wp["dest_map"], None, None))  # EXIT: outside the model

    def load_rock_climb(self):
        text = (REPO / "src/data/ditto_rock_climb_spots.h").read_text()
        text = re.sub(r"//.*", "", text)
        out = []
        for mm in re.finditer(r"\{MAP_GROUP\((MAP_\w+)\),\s*MAP_NUM\(\w+\),\s*(\d+),\s*(\d+),\s*DIR_(\w+),\s*(\d+)\}", text):
            out.append((mm.group(1), int(mm.group(2)), int(mm.group(3)), {"NORTH": N, "SOUTH": S, "EAST": E, "WEST": W}[mm.group(4)],
                        int(mm.group(5))))
        return out


# --------------------------------------------------------------------------------------------
# Story state
# --------------------------------------------------------------------------------------------
def initial_hide_flags():
    text = (REPO / "data/scripts/ditto_kanto_events.inc").read_text()
    return set(re.findall(r"setflag (FLAG_\w+)", text))


class Story:
    """Flags, vars, items and HMs held, plus how badges map to field-move abilities."""

    def __init__(self, flags=(), vars_=None, items=(), hms=()):
        self.flags, self.vars, self.items, self.hms = set(flags), dict(vars_ or {}), set(items), set(hms)

    def copy(self):
        return Story(self.flags, self.vars, self.items, self.hms)

    def flag(self, f):
        return f in self.flags

    def var(self, v):
        return self.vars.get(v, 0)

    def has(self, item):
        return item in self.items

    def can(self, move):
        """Field move usable: the HM is held and so is the badge it needs (ditto_field_moves.h)."""
        if move not in self.hms:
            return False
        b = BADGE.get({"CUT": "CUT", "SURF": "SURF", "ROCK_SMASH": "ROCK_SMASH", "STRENGTH": "STRENGTH", "FLASH": "FLASH",
                       "WATERFALL": "WATERFALL", "ROCK_CLIMB": "ROCK_CLIMB", "FLY": "FLY"}[move])
        return b is None or b in self.flags


HOENN_BADGES = [f"FLAG_BADGE0{i}_GET" for i in range(1, 6)]


def apply(story, add_flags=(), add_vars=None, add_items=(), add_hms=(), del_flags=()):
    story.flags.update(add_flags)
    story.flags.difference_update(del_flags)
    story.vars.update(add_vars or {})
    story.items.update(add_items)
    story.hms.update(add_hms)


# Cumulative story states, in FireRed's order. Each step lists what it adds. `fr_hms` is the HM
# schedule FireRed itself follows (used to find what the early Cut/Surf/Rock Smash let the player skip).
STATES = [
    ("arrival", "Five Hoenn badges; Cut, Surf, Rock Smash; no Kanto badge; nothing done in Kanto.", dict(
        add_flags=HOENN_BADGES, add_hms=["CUT", "SURF", "ROCK_SMASH"])),
    ("oak_parcel", "Starter chosen, Oak's Parcel delivered (VAR_KANTO_OAKS_LAB_SCENE 6).", dict(
        add_flags=["FLAG_KANTO_STORY_GOT_STARTER", "FLAG_KANTO_STORY_HIDE_VIRIDIAN_GARDENER"],
        add_vars={"VAR_KANTO_OAKS_LAB_SCENE": 6, "VAR_KANTO_STARTER": 1})),
    ("brock", "Boulder Badge (Kanto 1); Flash from the Route 2 aide.", dict(
        add_flags=["FLAG_BADGE_KANTO_1_GET", "FLAG_KANTO_STORY_GOT_TM39_FROM_BROCK", "FLAG_KANTO_STORY_BOULDER_GUARD_OK",
                   "FLAG_KANTO_HIDE_PEWTER_CITY_GYM_GUIDE"],
        add_vars={"VAR_KANTO_PEWTER_SCENE": 2}, add_hms=["FLASH"])),
    ("mt_moon", "Mt. Moon crossed: Miguel beaten, one fossil taken, the other gone.", dict(
        add_flags=["FLAG_KANTO_GOT_FOSSIL_FROM_MT_MOON", "FLAG_KANTO_HIDE_DOME_FOSSIL", "FLAG_KANTO_HIDE_HELIX_FOSSIL"],
        add_vars={"VAR_KANTO_SCENE_MT_MOON_B2F": 1})),
    ("misty_bill", "Cascade Badge, Bill helped, S.S. Ticket in the bag; Mt. Moon, Route 24 done.", dict(
        add_flags=["FLAG_BADGE_KANTO_2_GET", "FLAG_KANTO_STORY_DEFEATED_MISTY", "FLAG_KANTO_STORY_HELPED_BILL",
                   "FLAG_KANTO_GOT_SS_TICKET", "FLAG_KANTO_HIDE_CERULEAN_ROCKET", "FLAG_KANTO_HIDE_NUGGET_BRIDGE_ROCKET"],
        add_vars={"VAR_KANTO_SCENE_CERULEAN_RIVAL": 1, "VAR_KANTO_SCENE_CERULEAN_ROCKET": 1, "VAR_KANTO_SCENE_ROUTE24": 1}, add_items=["ITEM_SS_TICKET"])),
    ("surge", "Thunder Badge (Fly's badge); S.S. Anne cleared (FireRed's Cut comes from the captain here).", dict(
        add_flags=["FLAG_BADGE_KANTO_3_GET", "FLAG_KANTO_STORY_GOT_TM34"],
        add_vars={"VAR_KANTO_STORY_SSANNE_RIVAL": 1, "VAR_KANTO_STORY_VERMILION_SCENE": 2})),
    ("erika", "Rainbow Badge.", dict(add_flags=["FLAG_BADGE_KANTO_4_GET"])),
    ("hideout_tea", "Rocket Hideout cleared (Silph Scope, Lift Key); Tea from Celadon.", dict(
        add_flags=["FLAG_KANTO_STORY_HIDEOUT_CLEARED", "FLAG_KANTO_GOT_TEA", "FLAG_KANTO_HIDE_CELADON_ROCKETS"],
        add_items=["ITEM_SILPH_SCOPE", "ITEM_TEA"])),
    ("tower_flute", "Pokemon Tower 6F ghost laid to rest, Mr. Fuji saved, Poke Flute in the bag; Fly HM.", dict(
        add_flags=["FLAG_KANTO_STORY_MAROWAK_CALMED", "FLAG_KANTO_GOT_POKE_FLUTE", "FLAG_KANTO_HIDE_TOWER_FUJI",
                   "FLAG_KANTO_HIDE_TOWER_ROCKET_1", "FLAG_KANTO_HIDE_TOWER_ROCKET_2", "FLAG_KANTO_HIDE_TOWER_ROCKET_3"],
        add_items=["ITEM_POKE_FLUTE"],
        add_hms=["FLY"])),
    ("saffron_open", "A guard has had the Tea: the four Saffron gatehouses are open.", dict(
        add_vars={"VAR_KANTO_STORY_SAFFRON_GATES": 1})),
    ("snorlax", "Both Snorlaxes woken with the Poke Flute (Routes 12 and 16 clear).", dict(
        add_flags=["FLAG_KANTO_HIDE_ROUTE_12_SNORLAX", "FLAG_KANTO_HIDE_ROUTE_16_SNORLAX"])),
    ("koga", "Soul Badge (Strength's badge); Strength HM from the Fuchsia warden.", dict(
        add_flags=["FLAG_BADGE_KANTO_5_GET", "FLAG_KANTO_STORY_GOT_TM06_FROM_KOGA"], add_hms=["STRENGTH"])),
    ("silph", "Giovanni beaten at Silph Co.: the Route 21 sea blockade lifts.", dict(
        add_flags=["FLAG_KANTO_STORY_SILPH_CLEARED", "FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE", "FLAG_KANTO_HIDE_SAFFRON_ROCKETS"],
        del_flags=["FLAG_KANTO_HIDE_SAFFRON_CIVILIANS"])),
    ("sabrina", "Marsh Badge.", dict(add_flags=["FLAG_BADGE_KANTO_6_GET"])),
    ("blaine", "Volcano Badge (Waterfall's badge); Waterfall HM (stand-in).", dict(
        add_flags=["FLAG_BADGE_KANTO_7_GET"], add_hms=["WATERFALL"])),
]
STATE_NAMES = [s[0] for s in STATES]

# FireRed's own schedule for the HMs this game hands out early. Used by the "early ability" analysis:
# the same story state, but the player only has an HM from the state FireRed gives it.
FR_HM_STATE = {"CUT": "surge", "SURF": "koga", "ROCK_SMASH": "blaine", "FLASH": "brock", "FLY": "tower_flute",
               "STRENGTH": "koga", "WATERFALL": "blaine"}


def story_at(name, fr_order=False):
    s = Story(initial_hide_flags())
    for sname, _, d in STATES:
        hms = d.get("add_hms", [])
        if fr_order:
            hms = []
        apply(s, d.get("add_flags", ()), d.get("add_vars"), d.get("add_items", ()), hms, d.get("del_flags", ()))
        if fr_order:
            for hm, st in FR_HM_STATE.items():
                if STATE_NAMES.index(sname) >= STATE_NAMES.index(st):
                    s.hms.add(hm)
        if sname == name:
            break
    return s


# --------------------------------------------------------------------------------------------
# Hand-modelled roadblocks (found by reading the scripts; `src` names the script that does it)
# --------------------------------------------------------------------------------------------
class Rule:
    def __init__(self, key, desc, src, when, block=(), moves=None, targets=(), scripted=True):
        self.key, self.desc, self.src, self.when = key, desc, src, when
        self.block = list(block)          # (MapName, x, y): tile unenterable while the rule holds
        self.moves = moves or {}          # (MapName, local_id) -> (x, y): relocated object
        self.targets = list(targets)      # MapNames "behind" the gate
        self.scripted = scripted

    def holds(self, story):
        return self.when(story)


def R(*a, **k):
    return Rule(*a, **k)


ROADBLOCKS = [
    R("viridian_old_man",
      "Viridian north road: the tutorial old man lies across it at (21,11) and a trigger at (22,11) walks the player back, "
      "until Oak's Parcel is delivered.",
      "ViridianCity scripts (OnTransition: setobjectxyperm LOCALID_TUTORIAL_MAN 21,11; RoadBlocked trigger)",
      lambda s: s.var("VAR_KANTO_OAKS_LAB_SCENE") < 6,
      block=[("ViridianCity", 22, 11)], moves={("ViridianCity", "LOCALID_TUTORIAL_MAN"): (21, 11)},
      targets=["Route2", "ViridianForest", "PewterCity"]),
    R("viridian_garden",
      "The gardener at (19,5) closes the cut-tree garden round the old man (new to this game).",
      "ViridianCity map.json object, hide flag FLAG_KANTO_STORY_HIDE_VIRIDIAN_GARDENER",
      lambda s: not s.flag("FLAG_KANTO_STORY_HIDE_VIRIDIAN_GARDENER"),
      targets=["Route2"]),
    R("route22_boulder_guard",
      "Route 22's north gatehouse: the guard's trigger at (7,2) walks the player back without the Boulder Badge.",
      "Route22_NorthEntrance scripts (BoulderBadgeGuardTrigger)",
      lambda s: not (s.flag("FLAG_BADGE_KANTO_1_GET") or s.flag("FLAG_KANTO_STORY_BOULDER_GUARD_OK")),
      block=[("Route22_NorthEntrance", 7, 2)], targets=["Route23"]),
    R("pewter_gym_guide",
      "Pewter's east exit: three triggers at x=42 (y 21-23) and one at (43,23) make the gym guide lead the player to the gym "
      "until Brock is beaten (VAR_KANTO_PEWTER_SCENE 0).",
      "PewterCity scripts (GymGuideTrigger*)",
      lambda s: s.var("VAR_KANTO_PEWTER_SCENE") == 0,
      block=[("PewterCity", 42, 21), ("PewterCity", 42, 22), ("PewterCity", 42, 23), ("PewterCity", 43, 23)],
      targets=["Route3", "MtMoon_1F"]),
    R("cerulean_south_road",
      "Cerulean's south road: the girl and her Slowbro stand at (26,31) and (27,31) and the policeman at (30,12), until "
      "Bill's S.S. Ticket.",
      "CeruleanCity scripts (OnTransition: BlockExits)",
      lambda s: not s.flag("FLAG_KANTO_GOT_SS_TICKET"),
      moves={("CeruleanCity", "LOCALID_CERULEAN_POLICEMAN"): (30, 12), ("CeruleanCity", "LOCALID_CERULEAN_SLOWBRO"): (26, 31),
             ("CeruleanCity", "LOCALID_CERULEAN_LASS"): (27, 31)},
      targets=["Route5", "UndergroundPath_NorthEntrance"]),
    R("vermilion_ss_ticket",
      "Vermilion's pier: the sailor's triggers at (22,33) and (23,33) turn the player back without the S.S. Ticket.",
      "VermilionCity scripts (CheckTicket)",
      lambda s: not (s.has("ITEM_SS_TICKET") or s.var("VAR_KANTO_STORY_VERMILION_TICKET") == 1),
      block=[("VermilionCity", 22, 33), ("VermilionCity", 23, 33)], targets=["SSAnne_Exterior", "SSAnne_Deck"]),
    R("saffron_gate_route5",
      "Route 5 south gatehouse: three triggers at (3..5,5) send the player back until a guard has had the Tea.",
      "Route5_SouthEntrance scripts (GuardTrigger*)",
      lambda s: s.var("VAR_KANTO_STORY_SAFFRON_GATES") == 0,
      block=[("Route5_SouthEntrance", 3, 5), ("Route5_SouthEntrance", 4, 5), ("Route5_SouthEntrance", 5, 5)],
      targets=["SaffronCity"]),
    R("saffron_gate_route6",
      "Route 6 north gatehouse: the same, triggers at (3..5,5).",
      "Route6_NorthEntrance scripts", lambda s: s.var("VAR_KANTO_STORY_SAFFRON_GATES") == 0,
      block=[("Route6_NorthEntrance", 3, 5), ("Route6_NorthEntrance", 4, 5), ("Route6_NorthEntrance", 5, 5)],
      targets=["SaffronCity"]),
    R("saffron_gate_route7",
      "Route 7 east gatehouse: the same, triggers at (6,4..6).",
      "Route7_EastEntrance scripts", lambda s: s.var("VAR_KANTO_STORY_SAFFRON_GATES") == 0,
      block=[("Route7_EastEntrance", 6, 4), ("Route7_EastEntrance", 6, 5), ("Route7_EastEntrance", 6, 6)],
      targets=["SaffronCity"]),
    R("saffron_gate_route8",
      "Route 8 west gatehouse: the same, triggers at (6,4..6).",
      "Route8_WestEntrance scripts", lambda s: s.var("VAR_KANTO_STORY_SAFFRON_GATES") == 0,
      block=[("Route8_WestEntrance", 6, 4), ("Route8_WestEntrance", 6, 5), ("Route8_WestEntrance", 6, 6)],
      targets=["SaffronCity"]),
    R("tower_ghost",
      "Pokemon Tower 6F: the Marowak ghost's triggers at (11,15) and (12,16) push the player back from the stairs to 7F "
      "until it is laid to rest (needs the Silph Scope).",
      "PokemonTower_6F scripts (MarowakGhost)",
      lambda s: not s.flag("FLAG_KANTO_STORY_MAROWAK_CALMED"),
      block=[("PokemonTower_6F", 11, 15), ("PokemonTower_6F", 12, 16)], targets=["PokemonTower_7F"]),
    R("mt_moon_fossils",
      "Mt. Moon B2F: the two fossils fill the two-tile gap at (13,7)-(14,7) that leads to the way out, until Miguel is beaten "
      "and a fossil is taken (both objects are then hidden).",
      "MtMoon_B2F map.json objects, hide flags FLAG_KANTO_HIDE_DOME_FOSSIL / FLAG_KANTO_HIDE_HELIX_FOSSIL",
      lambda s: not s.flag("FLAG_KANTO_GOT_FOSSIL_FROM_MT_MOON"), targets=["CeruleanCity"]),
    R("snorlax_route12",
      "Route 12: Snorlax sleeps at (14,70) until the Poke Flute wakes it (object, hidden by FLAG_KANTO_HIDE_ROUTE_12_SNORLAX).",
      "Route12 scripts (Snorlax)",
      lambda s: not s.flag("FLAG_KANTO_HIDE_ROUTE_12_SNORLAX"), targets=["Route13"]),
    R("snorlax_route16",
      "Route 16: Snorlax sleeps at (31,13) until the Poke Flute wakes it.",
      "Route16 scripts (Snorlax)",
      lambda s: not s.flag("FLAG_KANTO_HIDE_ROUTE_16_SNORLAX"), targets=["Route17"]),
    R("route2_cave_guards",
      "Route 2's pocket round Diglett's Cave north door: a hiker stands behind each of the two cut trees that lead in, at (18,25) "
      "and (11,14), until the Thunder Badge (added 2026-12-20; hide flag FLAG_BADGE_KANTO_3_GET).",
      "Route2 map.json objects, scripts Route2_EventScript_CaveGuardEast / _West",
      lambda s: not s.flag("FLAG_BADGE_KANTO_3_GET"), targets=[]),
    R("route9_tunnel_guard",
      "Route 9's cut tree at (2,8), the only way east from Cerulean: a camper stands behind it at (3,8) until the Thunder Badge "
      "(added 2026-12-20; hide flag FLAG_BADGE_KANTO_3_GET).",
      "Route9 map.json object, script Route9_EventScript_TunnelGuard",
      lambda s: not s.flag("FLAG_BADGE_KANTO_3_GET"), targets=["Route10", "RockTunnel_1F", "LavenderTown"]),
    R("route12_pier_nets",
      "Route 12, row y = 88 (four open tiles): fishermen on the pier at (8,88), (9,88) and boats with nets on the water at "
      "(20,88), (21,88), until the Snorlax is gone (added 2026-12-20; hide flag FLAG_KANTO_HIDE_ROUTE_12_SNORLAX).",
      "Route12 map.json objects, scripts Route12_EventScript_PierGuard / _NetBoat",
      lambda s: not s.flag("FLAG_KANTO_HIDE_ROUTE_12_SNORLAX"), targets=["Route13", "FuchsiaCity"]),
    R("route10_channel_boats",
      "Route 10's water channel (x = 19-21) to the Power Plant: three boats at (19..21,30) until the Soul Badge (added 2026-12-20; "
      "hide flag FLAG_BADGE_KANTO_5_GET).",
      "Route10 map.json objects, script Route10_EventScript_ChannelBoat",
      lambda s: not s.flag("FLAG_BADGE_KANTO_5_GET"), targets=["PowerPlant"]),
    R("sea_blockade",
      "Route 21 South, row y=45: boats and Rocket grunts close the channel until Giovanni is beaten at Silph Co.",
      "Route21_South map.json objects, hide flag FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE",
      lambda s: not s.flag("FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE"), targets=["CinnabarIsland"]),
]
RULE = {r.key: r for r in ROADBLOCKS}

# Gates FireRed has that this tree does not script yet (placeholders or not placed at all), listed as
# gates so that a bypass of them is reported as "unscripted" and not as a bug of the model.
# (key, description, target maps, state at which FireRed opens it)
UNSCRIPTED = [
    ("route23_badge_guards", "Route 23's seven badge guards (FireRed's coordinate triggers are not placed; the guard objects "
                             "stand at the side of the road).", ["Route23"], "blaine"),
    ("cerulean_cave_guard", "Cerulean Cave: the guard at (1,13) until the Elite Four are beaten.", ["CeruleanCave_1F"], None),
    ("silph_card_keys", "Silph Co. floors and doors (area 6, not in this tree).", ["SilphCo_11F"], "silph"),
    ("indigo_league_guard", "Indigo Plateau: the League guard.", ["IndigoPlateau_PokemonCenter_1F"], None),
]


# --------------------------------------------------------------------------------------------
# Reachability
# --------------------------------------------------------------------------------------------
class Search:
    def __init__(self, world, story, disabled=(), start=None):
        self.w, self.story, self.disabled = world, story, set(disabled)
        self.rules = [r for r in ROADBLOCKS if r.key not in self.disabled and r.holds(story)]
        self.blocked_tiles = set()
        self.moved = {}
        for r in self.rules:
            for (mn, x, y) in r.block:
                self.blocked_tiles.add((world.by_name[mn].id, x, y))
            for (mn, lid), xy in r.moves.items():
                self.moved[(world.by_name[mn].id, lid)] = xy
        self.objects = {}      # map id -> {(x,y): [Obj kind]} of present blocking objects
        for m in world.maps.values():
            occ = {}
            for ob in m.objs:
                if ob.flag != "0" and ob.flag in story.flags:
                    continue
                if ob.kind in ("item", "wander", "none"):
                    continue
                xy = self.moved.get((m.id, ob.local_id), (ob.x, ob.y))
                occ.setdefault(xy, []).append(ob)
            self.objects[m.id] = occ
        self.climb = {}
        for (mid, x, y, d, hgt) in world.rock_climb:
            self.climb[(mid, x, y + 1 if d == N else y - 1, d)] = (x, y - hgt if d == N else y + hgt)
        self.parent = {}
        self.exits = {}        # exit map id -> first state that reached it
        self.start = start

    # -- tiles ------------------------------------------------------------------------------
    def locate(self, m, x, y):
        if 0 <= x < m.w and 0 <= y < m.h:
            return m, x, y
        for c in m.conns:
            o = self.w.maps.get(c["map"])
            off = c["offset"]
            if o is None:
                # connection to a map outside the model: leaving over the edge is an EXIT
                d = c["direction"]
                if (d == "up" and y < 0) or (d == "down" and y >= m.h) or (d == "left" and x < 0) or (d == "right" and x >= m.w):
                    return c["map"], None, None
                continue
            d = c["direction"]
            if d == "up" and y < 0:
                x2, y2 = x - off, y + o.h
            elif d == "down" and y >= m.h:
                x2, y2 = x - off, y - m.h
            elif d == "left" and x < 0:
                x2, y2 = x + o.w, y - off
            elif d == "right" and x >= m.w:
                x2, y2 = x - m.w, y - off
            else:
                continue
            if 0 <= x2 < o.w and 0 <= y2 < o.h:
                return o, x2, y2
        return None

    def object_at(self, m, x, y):
        return self.objects[m.id].get((x, y))

    def obj_blocks(self, m, x, y, e):
        """Return None if free, else the kind of blocker ('npc', 'cut', 'smash', 'boulder')."""
        for ob in self.objects[m.id].get((x, y), ()):
            if not (e == ELEV_ANY or ob.elev == ELEV_ANY or ob.elev == e):
                continue
            return ob.kind
        return None

    def enter_check(self, m, x, y, m2, x2, y2, d, e, p, allow_surf_start=True, forced=False):
        """Can the player step from (m,x,y) to (m2,x2,y2)? Returns (new e, new p, note) or None."""
        i, j = y * m.w + x, y2 * m2.w + x2
        if (m2.id, x2, y2) in self.blocked_tiles:
            return None
        cb, db = m.beh[i], m2.beh[j]
        if cb in BLOCKS[d] or db in BLOCKS[OPP[d]]:
            return None
        note = ""
        if m2.col[j]:
            return None
        te = m2.elev[j]
        mismatch = not (e == ELEV_ANY or te in (ELEV_ANY, ELEV_MULTI) or te == e)
        if mismatch:
            if e == ELEV_SURF and te == ELEV_LAND and self.obj_blocks(m2, x2, y2, ELEV_LAND) is None:
                note = "dismount"
            elif (allow_surf_start and p == ELEV_LAND and db in FISHABLE and "SURF" in self.abil):
                note = "surf"
            else:
                return None
        # starting Surf puts the player on the water tile, so an object there (a boat) is judged at water level
        kind = self.obj_blocks(m2, x2, y2, ELEV_SURF if note == "surf" else e)
        if kind in ("npc",):
            return None
        if kind == "cut":
            if "CUT" not in self.abil:
                return None
            note = note or "cut tree"
        elif kind == "smash":
            if "ROCK_SMASH" not in self.abil:
                return None
            note = note or "rock smash"
        elif kind == "boulder":
            if "STRENGTH" not in self.abil:
                return None
            bx, by = x2 + DIRS[d][0], y2 + DIRS[d][1]
            loc = self.locate(m2, bx, by)
            if loc is None or loc[1] is None or loc[0].col[loc[2] * loc[0].w + loc[1]] or self.obj_blocks(loc[0], loc[1], loc[2], e):
                return None
            note = note or "boulder"
        # elevation update (ObjectEventUpdateElevation)
        ne, np_ = e, p
        if not (te == ELEV_MULTI or m.elev[i] == ELEV_MULTI):
            ne = te
            if te not in (ELEV_ANY, ELEV_MULTI):
                np_ = te
        return ne, np_, note

    # -- one move (a key press), with the forced movement it causes ------------------------------
    def moves_from(self, st):
        mid, x, y, e, p = st
        m = self.w.maps[mid]
        for d in (N, S, W, E):
            res = self.press(m, x, y, e, p, d)
            for r in res:
                yield r

    def warp_result(self, m, x, y, note):
        wd = m.warp_at.get((x, y))
        dm, wx, wy = m.warp_dest[wd]
        if wx is None:
            return ("EXIT", dm), (note + " warp").strip()
        dmap = self.w.maps[dm]
        te = dmap.elev[wy * dmap.w + wx]
        ne = te if te != ELEV_MULTI else ELEV_LAND
        return (dm, wx, wy, ne, ne if ne != ELEV_ANY else ELEV_LAND), (note + " warp").strip()

    def press(self, m, x, y, e, p, d):
        dx, dy = DIRS[d]
        out = []
        # arrow warp: standing on it and pressing its direction
        if (x, y) in m.warp_at and m.beh[y * m.w + x] in ARROW_WARP[d]:
            out.append(self.warp_result(m, x, y, "arrow"))
        loc = self.locate(m, x + dx, y + dy)
        if loc is None:
            return out
        m2, x2, y2 = loc
        if x2 is None:
            return out + [(("EXIT", m2), "edge")]
        # animated door: walking north into it warps, whatever its collision
        if d == N and m2.beh[y2 * m2.w + x2] == DOOR_WARP and (x2, y2) in m2.warp_at and (m2.id, x2, y2) not in self.blocked_tiles:
            out.append(self.warp_result(m2, x2, y2, "door"))
        # ledge: the tile in front is a ledge in this direction: jump two tiles
        jb = m2.beh[y2 * m2.w + x2]
        if jb == LEDGE[d]:
            loc2 = self.locate(m2, x2 + dx, y2 + dy)
            if loc2 is not None and loc2[1] is not None:
                m3, x3, y3 = loc2
                if m3.col[y3 * m3.w + x3] == 0 and self.obj_blocks(m3, x3, y3, e) is None and (m3.id, x3, y3) not in self.blocked_tiles:
                    ne = m3.elev[y3 * m3.w + x3]
                    out.append(self.finish(m3, x3, y3, ne if ne not in (ELEV_MULTI,) else e, p, "ledge jump"))
            return [r for r in out if r]
        # waterfall: surfing north into a waterfall tile
        if jb == WATERFALL and d == N and e == ELEV_SURF and "WATERFALL" in self.abil:
            yy = y2
            while yy >= 0 and m2.beh[yy * m2.w + x2] == WATERFALL:
                yy -= 1
            if yy >= 0 and m2.col[yy * m2.w + x2] == 0 and self.obj_blocks(m2, x2, yy, ELEV_SURF) is None:
                r = self.finish(m2, x2, yy, ELEV_SURF, ELEV_SURF, "waterfall")
                return [r] if r else []
            return []
        # rock climb
        k = (m.id, x, y, d)
        if k in self.climb and "ROCK_CLIMB" in self.abil:
            tx, ty = self.climb[k]
            r = self.finish(m, tx, ty, m.elev[ty * m.w + tx] or ELEV_LAND, ELEV_LAND, "rock climb")
            if r:
                out.append(r)
        chk = self.enter_check(m, x, y, m2, x2, y2, d, e, p)
        if chk is None:
            return out
        ne, np_, note = chk
        if note == "surf":
            ne, np_ = ELEV_SURF, ELEV_SURF
        r = self.finish(m2, x2, y2, ne, np_, note, came_from=(m, x, y), d=d)
        if r:
            out.append(r)
        return out

    def finish(self, m, x, y, e, p, note, came_from=None, d=None):
        """After arriving on (x,y): warps, then spinner arrows and currents. Returns (state, note) or None."""
        seen = set()
        slide = None            # ("spin"|"current", direction)
        steps_note = note
        while True:
            b = m.beh[y * m.w + x]
            if (x, y) in m.warp_at and b in STEP_WARP:
                return self.warp_result(m, x, y, steps_note)
            if b in SPIN:
                slide = ("spin", SPIN[b])
            elif b == SPIN_STOP:
                slide = None
            elif b in CURRENT and e == ELEV_SURF:
                slide = ("current", CURRENT[b])
            elif slide is not None and slide[0] == "current":
                slide = None
            if slide is None:
                break
            key = (m.id, x, y, slide[1])
            if key in seen:
                break
            seen.add(key)
            dx, dy = DIRS[slide[1]]
            loc = self.locate(m, x + dx, y + dy)
            if loc is None or loc[1] is None:
                break
            m2, x2, y2 = loc
            chk = self.enter_check(m, x, y, m2, x2, y2, slide[1], e, p, allow_surf_start=False)
            if chk is None or chk[2] in ("cut tree", "rock smash", "boulder"):
                break
            e, p, _ = chk
            m, x, y = m2, x2, y2
            steps_note = steps_note or "slide"
        return (m.id, x, y, e, p), steps_note

    # -- the search -----------------------------------------------------------------------
    def run(self, abilities, start):
        self.abil = set(abilities)
        mid, x, y = start
        m = self.w.maps[mid]
        te = m.elev[y * m.w + x]
        e = te if te != ELEV_MULTI else ELEV_LAND
        p = e if e not in (ELEV_ANY,) else ELEV_LAND
        s0 = (mid, x, y, e, p)
        self.parent = {s0: (None, "start")}
        dq = deque([s0])
        while dq:
            st = dq.popleft()
            for ns, note in self.moves_from(st):
                if ns[0] == "EXIT":
                    self.exits.setdefault(ns[1], (st, note))
                    continue
                if ns not in self.parent:
                    self.parent[ns] = (st, note)
                    dq.append(ns)
        return self

    def maps_reached(self):
        r = {}
        for st in self.parent:
            r.setdefault(st[0], st)
        return r

    def path(self, st):
        out = []
        while st is not None:
            par, note = self.parent[st]
            out.append((st, note))
            st = par
        out.reverse()
        return out


START_SEA = ("Route21_TidalIsle", 9, 12)   # where the sea link from Hoenn lands the player (warp 0)
START = ("PalletTown", 9, 16)               # the shore tile where the player first steps ashore at Pallet Town


def abilities_of(story):
    return {m for m in ("CUT", "SURF", "ROCK_SMASH", "STRENGTH", "FLASH", "WATERFALL", "ROCK_CLIMB", "FLY") if story.can(m)}


def run_state(world, name, fr_order=False, disabled=(), start=START, closed_maps=(), closed_tiles=(), drop=()):
    story = story_at(name, fr_order)
    s = Search(world, story, disabled)
    for mn in closed_maps:
        mm = world.by_name[mn]
        for y in range(mm.h):
            for x in range(mm.w):
                s.blocked_tiles.add((mm.id, x, y))
    for (mn, x, y) in closed_tiles:
        s.blocked_tiles.add((world.by_name[mn].id, x, y))
    s.story = story
    s.run(abilities_of(story) - set(drop), (world.by_name[start[0]].id, start[1], start[2]))
    return s


# --------------------------------------------------------------------------------------------
# Reports
# --------------------------------------------------------------------------------------------
def idx(name):
    return STATE_NAMES.index(name) if name else len(STATE_NAMES)


def gate_opening_state(rule):
    for name in STATE_NAMES:
        if not rule.holds(story_at(name)):
            return name
    return None


class Analysis:
    """Game-ability run and FireRed-HM-schedule run for every story state."""

    def __init__(self, world, closed_maps=(), closed_tiles=(), disabled=()):
        self.w = world
        self.game = {n: run_state(world, n, False, disabled, closed_maps=closed_maps, closed_tiles=closed_tiles) for n in STATE_NAMES}
        self.fr = {n: run_state(world, n, True, disabled, closed_maps=closed_maps, closed_tiles=closed_tiles) for n in STATE_NAMES}
        self.first_game, self.first_fr = {}, {}
        for n in STATE_NAMES:
            for mid in self.game[n].maps_reached():
                self.first_game.setdefault(mid, n)
            for mid in self.fr[n].maps_reached():
                self.first_fr.setdefault(mid, n)

    def target_first(self, name, which):
        m = self.w.by_name.get(name)
        if m is None:
            return None
        return (self.first_game if which == "game" else self.first_fr).get(m.id)


NOTE_OF = {"CUT": "cut tree", "SURF": "surf", "ROCK_SMASH": "rock smash", "STRENGTH": "boulder", "WATERFALL": "waterfall",
           "ROCK_CLIMB": "rock climb"}


def ablation(world, an, state, ability, **kw):
    """Maps that need `ability` in this story state, and the steps that use it to cross into them.

    Runs the state again without the ability. A step that uses it from a tile still reachable without it to
    one that is not, and from which a map that is lost without the ability can be reached, is a breach."""
    g = an.game[state]
    if ability not in abilities_of(g.story):
        return None
    m = run_state(world, state, False, kw.get("disabled", ()), closed_maps=kw.get("closed_maps", ()),
                  closed_tiles=kw.get("closed_tiles", ()), drop=[ability])
    gmaps, mmaps = set(g.maps_reached()), set(m.maps_reached())
    lost = (gmaps - mmaps) - set(an.fr[state].maps_reached())   # only maps FireRed's own HM schedule does not reach yet
    if not lost:
        return None
    mtiles = {(s[0], s[1], s[2]) for s in m.parent}
    dstates = {s for s in g.parent if (s[0], s[1], s[2]) not in mtiles}
    g.abil = abilities_of(g.story)
    leads, seen = {}, set()
    edges = {}
    kind = NOTE_OF[ability]
    for s in m.parent:
        for ns, note in g.moves_from(s):
            if ns[0] == "EXIT" or (ns[0], ns[1], ns[2]) in mtiles:
                continue
            if note.startswith(kind) or (ability == "SURF" and note.startswith("surf")):
                edges.setdefault(ns, []).append((s, note))
    def comp(start):
        stack, c, hit = [start], {start}, False
        while stack:
            u = stack.pop()
            if u[0] in lost:
                hit = True
            for ns, _ in g.moves_from(u):
                if ns[0] == "EXIT" or ns in c or ns not in dstates:
                    continue
                c.add(ns)
                stack.append(ns)
        return c, hit
    found = {}
    for ns, srcs in edges.items():
        if ns in seen:
            if leads.get(ns):
                for s, note in srcs:
                    found.setdefault((world.maps[s[0]].name, note), []).append((s[1], s[2], ns[1], ns[2]))
            continue
        c, hit = comp(ns)
        for u in c:
            seen.add(u)
            leads[u] = hit
        if hit:
            for s, note in srcs:
                found.setdefault((world.maps[s[0]].name, note), []).append((s[1], s[2], ns[1], ns[2]))
    return lost, found


def fmt_tiles(lst, n=4):
    pts = sorted({(a, b) for a, b, *_ in lst})
    s = ", ".join(f"({x},{y})" for x, y in pts[:n])
    return s + (f" +{len(pts) - n} more" if len(pts) > n else "")


def load_bearing(world, rule):
    """With the FireRed HM schedule, in the state just before the gate opens: does switching the rule off open its targets?"""
    opens = gate_opening_state(rule)
    if opens is None or idx(opens) == 0:
        return None
    before = STATE_NAMES[idx(opens) - 1]
    on = run_state(world, before, True)
    off = run_state(world, before, True, disabled=[rule.key])
    res = []
    for t in rule.targets:
        m = world.by_name.get(t)
        if m is None:
            continue
        res.append((t, m.id in on.maps_reached(), m.id in off.maps_reached()))
    return before, res


def cmd_report(world, args):
    an = Analysis(world, args.close_map, args.close_tile, [args.without] if args.without else [])
    md = args.markdown
    out = []
    p = out.append
    if args.close_map or args.close_tile:
        p(f"(hypothetical: closed maps {args.close_map}, closed tiles {args.close_tile})")
    p("## Reachable Kanto maps per story state" if md else "== Reachable Kanto maps per story state ==")
    if md:
        p("| State | Maps with this game's HMs | Maps with FireRed's HM schedule | Extra from early HMs |")
        p("|---|---|---|---|")
    prev = set()
    for name in STATE_NAMES:
        if args.state and name != args.state:
            continue
        gset, fset = set(an.game[name].maps_reached()), set(an.fr[name].maps_reached())
        if md:
            p(f"| {name} | {len(gset)} | {len(fset)} | {len(gset - fset)} |")
        else:
            p(f"{name:13s} game {len(gset):3d}  FireRed-HMs {len(fset):3d}  extra {len(gset - fset):3d}")
        if args.maps:
            p("    new this state: " + ", ".join(sorted(world.maps[m].name for m in gset - prev)))
            p("    early (not in the FireRed-HM run): " + ", ".join(sorted(world.maps[m].name for m in gset - fset)))
        prev = gset
    p("")
    p("## Gates" if md else "== Gates ==")
    if md:
        p("| Gate | Opens at | First reached (FireRed HMs) | First reached (this game) | Verdict |")
        p("|---|---|---|---|---|")
    bypass_list = []
    for r in ROADBLOCKS:
        opens = gate_opening_state(r)
        rows = []
        verdicts = set()
        for t in r.targets:
            ff, fg = an.target_first(t, "fr"), an.target_first(t, "game")
            rows.append(f"{t}: {ff or 'never'} / {fg or 'never'}")
            if fg is not None and idx(fg) < idx(opens):
                v = "BYPASS (needs an early HM)" if (ff is None or idx(ff) >= idx(opens)) else "BYPASS (with FireRed's HMs too)"
                verdicts.add(v)
                bypass_list.append((r, t, fg, ff, opens))
        v = ", ".join(sorted(verdicts)) or "holds"
        if md:
            p(f"| {r.key} | {opens or 'never'} | " + "<br>".join(x.split(': ')[0] + ' ' + x.split(': ')[1].split(' / ')[0] for x in rows) + " | " +
              "<br>".join(x.split(': ')[0] + ' ' + x.split(': ')[1].split(' / ')[1] for x in rows) + f" | {v} |")
        else:
            p(f"{r.key:24s} opens at {opens or 'never':12s} {v}")
            for x in rows:
                p(f"    {x}   (FireRed HMs / this game)")
    p("")
    if bypass_list:
        p("## Early bypasses of scripted gates" if md else "== Early bypasses of scripted gates ==")
        for r, t, fg, ff, opens in bypass_list:
            st = an.game[fg].maps_reached()[world.by_name[t].id]
            p(f"{r.key}: {t} reachable at '{fg}' (gate opens '{opens}'; FireRed HMs: {ff or 'never'})")
            for seg in describe_path(world, an.game[fg], st):
                p("    " + seg)
    p("")
    p("## Where early HMs get past FireRed's order" if md else "== Early-HM breaches (maps that need an HM this game hands out early) ==")
    shown = set()
    for name in STATE_NAMES:
        if args.state and name != args.state:
            continue
        for ab in ("CUT", "SURF", "ROCK_SMASH", "STRENGTH", "WATERFALL"):
            res = ablation(world, an, name, ab, closed_maps=args.close_map, closed_tiles=args.close_tile,
                           disabled=[args.without] if args.without else [])
            if res is None:
                continue
            lost, found = res
            lost = {m for m in lost if (m, ab) not in shown}
            if not lost:
                continue
            for m in lost:
                shown.add((m, ab))
            hm = ab.replace("_", " ").title()
            p(f"### {name}: {hm} opens {len(lost)} map(s)" if md else f"[{name}] {hm} opens {len(lost)} map(s)")
            p("    " + ", ".join(sorted(world.maps[m].name for m in lost)))
            for (mname, note), lst in sorted(found.items()):
                p(f"    - {mname}: {note} at {fmt_tiles([(c, d) for a, b, c, d in lst], 6)}")
    p("")
    p("## Gates FireRed has that are not scripted in this tree" if md else "== Unscripted gates ==")
    for key, desc, targets, opens in UNSCRIPTED:
        for t in targets:
            fg = an.target_first(t, "game")
            p(f"- {key}: {t} first reachable at '{fg or 'never'}' (FireRed opens it at '{opens or 'after the League'}'). {desc}")
    if args.load_bearing:
        p("")
        p("== Is each rule what holds its gate? (FireRed HMs, state before it opens; rule on / off) ==")
        for r in ROADBLOCKS:
            lb = load_bearing(world, r)
            if lb is None:
                continue
            before, res = lb
            p(f"{r.key:24s} {before:13s} " + "; ".join(f"{t}: {'open' if a else 'shut'}->{'open' if b else 'shut'}" for t, a, b in res))
    return out, an


def describe_path(world, search, st):
    """Compress a path into per-map segments: 'Map (x,y)->(x,y) [notes]'."""
    path = search.path(st)
    segs = []
    cur = None
    for s, note in path:
        mname = world.maps[s[0]].name
        if cur is None or cur["map"] != mname:
            cur = {"map": mname, "from": (s[1], s[2]), "to": (s[1], s[2]), "notes": []}
            segs.append(cur)
        cur["to"] = (s[1], s[2])
        if note and note != "start" and not note.endswith("warp"):
            cur["notes"].append(f"{note} at ({s[1]},{s[2]})")
    parts = []
    for sg in segs:
        txt = f"{sg['map']} ({sg['from'][0]},{sg['from'][1]})->({sg['to'][0]},{sg['to'][1]})"
        if sg["notes"]:
            nn = [n for n in sg["notes"] if not n.startswith("ledge")]
            if nn:
                txt += " [" + "; ".join(nn[:5]) + ("; ..." if len(nn) > 5 else "") + "]"
        parts.append(txt)
    return parts


def cmd_reach(world, args):
    name = args.state or "arrival"
    s = run_state(world, name, False, [args.without] if args.without else [], closed_maps=args.close_map, closed_tiles=args.close_tile)
    m = world.by_name[args.reach]
    st = s.maps_reached().get(m.id)
    if st is None:
        print(f"{args.reach} is not reachable in state {name}")
        return 1
    for seg in describe_path(world, s, st):
        print(seg)
    return 0


def cmd_list():
    print("Story states (cumulative):")
    for n, d, _ in STATES:
        print(f"  {n:13s} {d}")
    print("\nRoadblock rules:")
    for r in ROADBLOCKS:
        print(f"  {r.key:24s} opens at {gate_opening_state(r) or 'never':12s} {r.desc}")


# --------------------------------------------------------------------------------------------
# Self-check against results the in-game tests prove
# --------------------------------------------------------------------------------------------
def self_check(world):
    ok = True

    def check(name, cond, detail=""):
        nonlocal ok
        print(f"[{'PASS' if cond else 'FAIL'}] {name}" + (f"  {detail}" if detail else ""))
        ok &= bool(cond)

    # 1. ka1_sea_blockade: row y=45 of Route 21 South closes the channel until the hide flag is set
    def tiles_reached(s, mapname):
        mid = world.by_name[mapname].id
        return {(st[1], st[2]) for st in s.parent if st[0] == mid}
    arr = run_state(world, "arrival", start=START_SEA)
    t = tiles_reached(arr, "Route21_South")
    south = [pt for pt in t if pt[1] >= 46]
    north_surf = [pt for pt in t if pt[1] <= 44]
    check("ka1_sea_blockade: before Silph, Route 21 South is reached only north of the line", bool(north_surf) and not south,
          f"{len(north_surf)} tiles y<=44, {len(south)} tiles y>=46")
    check("ka1_sea_blockade: (8,44)-(15,44) reachable (the test surfs up to each blocked tile)",
          all((x, 44) in t for x in (5, 8, 9, 10, 11, 12, 13, 14, 15)))
    after = run_state(world, "silph", start=START_SEA)
    t2 = tiles_reached(after, "Route21_South")
    check("ka1_sea_blockade: after the flag, (15,49) is reachable and Cinnabar's waters follow",
          (15, 49) in t2 and world.by_name["CinnabarIsland"].id in after.maps_reached())
    # 2. ka1_route2_forest: with the parcel delivered, Viridian -> Route 2 -> forest gatehouses -> Pewter
    par = run_state(world, "oak_parcel", start=START_SEA)
    r2 = tiles_reached(par, "Route2")
    check("ka1_route2_forest: Route 2's south gatehouse door (6,52) is reachable once the parcel is delivered",
          (6, 52) in r2)
    vf = tiles_reached(par, "ViridianForest")
    check("ka1_route2_forest: Viridian Forest (5,10) and the forest's north end are reachable", (5, 10) in vf)
    check("ka1_route2_forest: Pewter City reached", world.by_name["PewterCity"].id in par.maps_reached())
    check("ka1_oaks_lab: before the parcel, Route 2 is unreachable from Viridian (old man at (21,11))",
          world.by_name["Route2"].id not in arr.maps_reached(), "")
    # 3. ka2_cerulean_grunt: policeman at (30,12), girl and Slowbro at (26,31)/(27,31) until the ticket
    s = Search(world, story_at("brock"))
    cer = world.by_name["CeruleanCity"].id
    occ = s.objects[cer]
    check("ka2_cerulean_grunt: policeman at (30,12), not (31,12)", (30, 12) in occ and (31, 12) not in occ)
    check("ka2_cerulean_grunt: girl and Slowbro at (26,31) and (27,31)", (26, 31) in occ and (27, 31) in occ)
    s2 = Search(world, story_at("misty_bill"))
    check("ka2_cerulean_grunt: with the ticket they are not there", (26, 31) not in s2.objects[cer] and (30, 12) not in s2.objects[cer])
    # 4. kspin_hideout: key presses and stops through the Rocket Hideout's spinner tiles
    s = Search(world, story_at("arrival"))
    s.abil = set()
    for label, mapname, start, keys, trace in SPIN_ROUTES:
        m = world.by_name[mapname]
        te = m.elev[start[1] * m.w + start[0]]
        st = (m.id, start[0], start[1], te, te)
        got = []
        good = True
        for k in keys:
            nxt = [r for r in s.moves_from(st) if r[0][0] != "EXIT"]
            d = {"U": N, "D": S, "L": W, "R": E}[k]
            res = s.press(world.maps[st[0]], st[1], st[2], st[3], st[4], d)
            res = [r for r in res if r[0][0] != "EXIT"]
            if not res:
                good = False
                break
            st = res[0][0]
            got.append(f"{k}:{st[1]},{st[2]}")
        check(f"kspin_hideout {label}: the recorded key presses end on the recorded tiles", good and got == trace.split(),
              "" if good and got == trace.split() else f"got {' '.join(got)}")
    # 5. the early bypasses closed on 2026-12-20 (kbypass_* tests): the guards hold, and open at their story state
    dig = world.by_name["DiglettsCave_NorthEntrance"].id
    check("closed bypass: Diglett's Cave is not reached from Viridian at oak_parcel (Route 2 cut trees are guarded)",
          dig not in run_state(world, "oak_parcel").maps_reached())
    check("closed bypass: Diglett's Cave north entrance is reached at surge (the Thunder Badge lifts the Route 2 guards)",
          dig in run_state(world, "surge").maps_reached())
    check("closed bypass: Cerulean is not reached at oak_parcel or brock (no Underground Path from Vermilion)",
          all(world.by_name["CeruleanCity"].id not in run_state(world, n).maps_reached() for n in ("oak_parcel", "brock")))
    rt = world.by_name["RockTunnel_1F"].id
    check("closed bypass: Rock Tunnel is not reached before surge, but is at surge",
          rt not in run_state(world, "misty_bill").maps_reached() and rt in run_state(world, "surge").maps_reached())
    g2 = run_state(world, "tower_flute")
    check("closed bypass: Route 13 is not reached by Surf round the Route 12 Snorlax before it is woken",
          world.by_name["Route13"].id not in g2.maps_reached())
    r12 = world.by_name["Route12"].id
    south = [st for st in g2.parent if st[0] == r12 and st[2] >= 89]
    check("closed bypass: no tile of Route 12 south of the net line (y = 88) is reached before the Snorlax is gone",
          not south, f"{len(south)} tiles")
    g3 = run_state(world, "snorlax")
    check("Route 12 pier: with the Snorlax gone, Route 13 and Route 17 open",
          world.by_name["Route13"].id in g3.maps_reached() and world.by_name["Route17"].id in g3.maps_reached())
    pp = world.by_name["PowerPlant"].id
    check("closed bypass: the Power Plant is not reached by Surf before the Soul Badge, but is at koga",
          pp not in g3.maps_reached() and pp in run_state(world, "koga").maps_reached())
    print("self-check", "passed" if ok else "FAILED")
    return 0 if ok else 1


SPIN_ROUTES = [
    ("B2F", "RocketHideout_B2F", (27, 2), "DDDDLLULLULLULU",
     "D:27,3 D:27,4 D:27,5 D:27,6 L:26,6 L:25,6 U:25,5 L:24,5 L:23,5 U:23,4 L:22,4 L:21,4 U:21,3 L:20,3 U:20,2"),
    ("B3F", "RocketHideout_B3F", (18, 3),
     "DLLLLLLDDDLLLLLLDLDLDDLLDDDLLLDDRRLLDDDDDRRRRRUUUUURRRRRURU",
     "D:18,4 L:17,4 L:16,4 L:15,4 L:14,4 L:13,4 L:12,4 D:12,5 D:12,6 D:12,7 L:11,7 L:10,7 L:9,7 L:8,7 L:7,7 L:6,7 D:6,8 L:5,8 D:5,9 L:2,9 D:2,10 D:6,11 L:5,11 L:4,11 D:4,12 D:4,13 D:4,14 L:3,14 L:2,14 L:1,14 D:1,15 D:1,16 R:2,16 R:7,20 L:6,20 L:5,20 D:5,21 D:5,22 D:5,23 D:5,24 D:5,25 R:6,25 R:7,25 R:8,25 R:9,25 R:10,25 U:10,24 U:10,23 U:10,22 U:10,21 U:10,20 R:11,20 R:12,20 R:13,20 R:14,20 R:15,20 U:15,19 R:16,19 U:16,18"),
]


def tile_arg(s):
    mn, xy = s.split(":")
    x, y = xy.split(",")
    return (mn, int(x), int(y))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--state", help="one story state (see --list)")
    ap.add_argument("--paths", action="store_true", help="a path to some of the early-reached maps")
    ap.add_argument("--maps", action="store_true", help="list the maps reached in each state")
    ap.add_argument("--markdown", action="store_true", help="tables in the form docs/ditto/kanto_gates.md uses")
    ap.add_argument("--self-check", action="store_true", help="reproduce results the in-game tests prove")
    ap.add_argument("--reach", metavar="MAP", help="print a path to this map (with --state)")
    ap.add_argument("--list", action="store_true", help="list the story states and roadblock rules")
    ap.add_argument("--load-bearing", action="store_true", help="check each rule is what holds its gate")
    ap.add_argument("--without", metavar="RULE", help="switch one roadblock rule off")
    ap.add_argument("--close-map", action="append", default=[], metavar="MAP", help="hypothetical: make a map unenterable")
    ap.add_argument("--close-tile", action="append", default=[], type=tile_arg, metavar="MAP:x,y",
                    help="hypothetical: make a tile unenterable")
    args = ap.parse_args()
    if args.list:
        cmd_list()
        return 0
    world = World()
    if args.self_check:
        return self_check(world)
    if args.reach:
        return cmd_reach(world, args)
    out, an = cmd_report(world, args)
    print("\n".join(out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
