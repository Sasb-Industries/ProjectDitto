#!/usr/bin/env python3
"""Whole-Kanto reachability checker: which maps can the player reach in a given story state?

Usage:
  python3 tools/ditto/check_kanto_gates.py                 # every story state: reachable maps, gate table, bypasses
  python3 tools/ditto/check_kanto_gates.py --state brock   # one story state only
  python3 tools/ditto/check_kanto_gates.py --paths         # print the full path for every bypass found
  python3 tools/ditto/check_kanto_gates.py --markdown      # tables in the form docs/ditto/kanto_gates.md uses
  python3 tools/ditto/check_kanto_gates.py --self-check    # reproduce results the in-game tests prove
  python3 tools/ditto/check_kanto_gates.py --reach MAP [--state S]   # path to a map in a state
  python3 tools/ditto/check_kanto_gates.py --trapped [--state S] [--strict]   # tiles the player can reach but never leave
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
import copy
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
           MB["MB_SOUTHWARD_CURRENT"]: S,
           MB["MB_WATERFALL"]: S}      # a waterfall tile is a forced move south, like a current (sForcedMovementFuncs)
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
    suffix = ""         # "" for the map as the file gives it; "#on" / "#stopped" for a run-time variant (see VARIANTS)
    toggle = None       # (kind, other map id, statue tiles) for a map that has a variant
    base = None
    entry = None        # a keyed lift's copy: the floor it was entered from


def bid(mid):
    """The id of the real map behind a (possibly variant) map id."""
    return mid.split("#")[0] if isinstance(mid, str) else mid


# Run-time layout changes the player can flip, modelled as a second copy of the map joined to the first.
#   mansion: the Pokemon Mansion's statue switch (one flag; every floor changes collision; each statue toggles it)
#   dam:     Seafoam B3F/B4F's "current stopped" layouts, once the boulders have been pushed through the holes
#            (needs Strength; one way, and taken as flippable from any tile of those two floors, which over-approximates)
MANSION_FLOORS = ["PokemonMansion_1F", "PokemonMansion_2F", "PokemonMansion_3F", "PokemonMansion_B1F"]
DAM_FLOORS = {"SeafoamIslands_B3F": "LAYOUT_SEAFOAM_ISLANDS_B3F_CURRENT_STOPPED",
              "SeafoamIslands_B4F": "LAYOUT_SEAFOAM_ISLANDS_B4F_CURRENT_STOPPED"}
# Seafoam B3F: falling in from B2F's holes at these tiles carries the player down the current to B4F (27,21)
# unless the dam is in (SeafoamIslands_B3F scripts, EnterByFalling).
FALL_TILES = {("SeafoamIslands_B3F", 23, 9), ("SeafoamIslands_B3F", 24, 9)}
FALL_LANDING = ("SeafoamIslands_B4F", 27, 21)
# Seafoam B3F (a departure from FireRed, decided 2026-12-20): FireRed's fast current ends in a pocket the player can
# never leave. Here, with the current running, landing on its last tiles (25..26,18) carries the player on down to B4F,
# to the same place as the fall-in above (SeafoamIslands_B3F's CurrentCarriesDown coord events; tests ksea_b3f_current_*).
CURRENT_END_TILES = {("SeafoamIslands_B3F", 25, 18), ("SeafoamIslands_B3F", 26, 18)}


class World:
    def __init__(self):
        groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
        names = [m for k, v in groups.items() if k.startswith(("gMapGroup_Kanto", "gMapGroup_Sevii")) for m in v]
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
        self.dig_pairs = self.load_dig_spots()
        self.groups = {}    # suffix -> base ids that have that variant
        self.make_variants()
        for m in list(self.maps.values()):
            self.link(m)

    def make_variants(self):
        from check_kanto_mansion import press_changes
        ch = press_changes()
        self.groups["#on"], self.groups["#stopped"] = set(), set()
        for name in MANSION_FLOORS:
            b = self.by_name[name]
            fl = name.split("_")[1]
            v = copy.copy(b)
            v.suffix, v.id = "#on", b.id + "#on"
            v.col = list(b.col)
            for (x, y, c) in ch["PressSwitch", fl]:
                v.col[y * v.w + x] = c
            statues = [(o["x"], o["y"]) for o in b.raw.get("bg_events", []) if "Statue" in (o.get("script") or "")]
            b.toggle, v.toggle = ("statue", v.id, statues), ("statue", b.id, statues)
            self.maps[v.id] = v
            self.groups["#on"].add(b.id)
        for name, lay in DAM_FLOORS.items():
            b = self.by_name[name]
            v = self.load(name, lay)
            v.suffix, v.id = "#stopped", b.id + "#stopped"
            b.toggle = ("dam", v.id, ())
            self.maps[v.id] = v
            self.groups["#stopped"].add(b.id)
        # a lift that needs a key returns the player to the floor they came from without it, so it has one copy
        # per floor it is entered from (their warps into it are linked to the right copy)
        self.lift_entry = {}
        for name, need in ELEVATORS.items():
            if not need:
                continue
            b = self.by_name[name]
            for fid, _, _ in ELEVATOR_FLOORS[name]:
                v = copy.copy(b)
                v.id, v.entry = f"{b.id}#from:{fid}", fid
                v.toggle = None
                self.maps[v.id] = v
                self.lift_entry[(b.id, fid)] = v.id

    def attrs(self, lay):
        key = (lay["primary_tileset"], lay["secondary_tileset"])
        if key not in self.attr_cache:
            self.attr_cache[key] = tuple((self.dirs[t] / "metatile_attributes.bin").read_bytes() for t in key)
        return self.attr_cache[key]

    def load(self, name, layout_id=None):
        ev = json.loads((REPO / "data/maps" / name / "map.json").read_text())
        lay = self.layouts[layout_id or ev["layout"]]
        pa, sa = self.attrs(lay)
        w, h = lay["width"], lay["height"]
        data = (REPO / lay["blockdata_filepath"]).read_bytes()
        m = MapData()
        m.name, m.id, m.w, m.h, m.raw = name, ev["id"], w, h, ev
        m.base = m.id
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
                did = d.id
                if m.suffix in self.groups and did in self.groups[m.suffix]:
                    did += m.suffix            # a variant's warps lead to the same variant of the next floor
                did = self.lift_entry.get((did, m.base), did)
                m.warp_dest.append((did, d.warps[wid]["x"], d.warps[wid]["y"]))
            else:
                m.warp_dest.append((wp["dest_map"], None, None))  # EXIT: outside the model (or MAP_DYNAMIC: an elevator)

    def load_dig_spots(self):
        """[((map id, x, y), (map id, x, y))] from the Dig spot table; pairs outside the model are ignored."""
        text = re.sub(r"//.*", "", (REPO / "src/data/ditto_dig_spots.h").read_text())
        spot = r"\{MAP_GROUP\((MAP_\w+)\),\s*MAP_NUM\(\w+\),\s*(\d+),\s*(\d+)\}"
        return [((a, int(b), int(c)), (d, int(e), int(f)))
                for a, b, c, d, e, f in re.findall(r"\{\s*" + spot + r"\s*,\s*" + spot, text)]

    def load_rock_climb(self):
        text = (REPO / "src/data/ditto_rock_climb_spots.h").read_text()
        text = re.sub(r"//.*", "", text)
        out = []
        for mm in re.finditer(r"\{MAP_GROUP\((MAP_\w+)\),\s*MAP_NUM\(\w+\),\s*(\d+),\s*(\d+),\s*DIR_(\w+),\s*(\d+)(?:,\s*TRUE)?\}", text):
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
                       "WATERFALL": "WATERFALL", "ROCK_CLIMB": "ROCK_CLIMB", "FLY": "FLY", "WHIRLPOOL": "WHIRLPOOL",
                       "DIG_SPOT": "DIG_SPOT"}[move])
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
        add_flags=["FLAG_BADGE_KANTO_3_GET", "FLAG_KANTO_STORY_GOT_TM34", "FLAG_KANTO_GOT_HM01"],
        add_vars={"VAR_KANTO_STORY_SSANNE_RIVAL": 1, "VAR_KANTO_STORY_VERMILION_SCENE": 2})),
    ("erika", "Rainbow Badge.", dict(add_flags=["FLAG_BADGE_KANTO_4_GET"])),
    ("hideout_tea", "Rocket Hideout cleared (Silph Scope, Lift Key); Tea from Celadon.", dict(
        add_flags=["FLAG_KANTO_STORY_HIDEOUT_CLEARED", "FLAG_KANTO_GOT_TEA", "FLAG_KANTO_HIDE_CELADON_ROCKETS",
                   "FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT", "FLAG_KANTO_OPENED_ROCKET_HIDEOUT"],
        add_items=["ITEM_SILPH_SCOPE", "ITEM_TEA", "ITEM_LIFT_KEY"])),
    ("tower_flute", "Pokemon Tower 6F ghost laid to rest, Mr. Fuji saved, Poke Flute in the bag; Fly HM.", dict(
        add_flags=["FLAG_KANTO_STORY_MAROWAK_CALMED", "FLAG_KANTO_GOT_POKE_FLUTE", "FLAG_KANTO_HIDE_TOWER_FUJI",
                   "FLAG_KANTO_HIDE_TOWER_ROCKET_1", "FLAG_KANTO_HIDE_TOWER_ROCKET_2", "FLAG_KANTO_HIDE_TOWER_ROCKET_3",
                   "FLAG_KANTO_RESCUED_MR_FUJI"],
        add_items=["ITEM_POKE_FLUTE"],
        add_hms=["FLY"])),
    ("saffron_open", "A guard has had the Tea: the four Saffron gatehouses are open.", dict(
        add_vars={"VAR_KANTO_STORY_SAFFRON_GATES": 1})),
    ("snorlax", "Both Snorlaxes woken with the Poke Flute (Routes 12 and 16 clear).", dict(
        add_flags=["FLAG_KANTO_HIDE_ROUTE_12_SNORLAX", "FLAG_KANTO_HIDE_ROUTE_16_SNORLAX"])),
    ("koga", "Soul Badge (Strength's badge); Strength HM from the Fuchsia warden.", dict(
        add_flags=["FLAG_BADGE_KANTO_5_GET", "FLAG_KANTO_STORY_GOT_TM06_FROM_KOGA"], add_hms=["STRENGTH"])),
    ("card_key", "The CARD KEY taken from 5F of Silph Co. (its card-key doors open).", dict(
        add_flags=["FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY"], add_items=["ITEM_CARD_KEY"])),
    ("silph", "Giovanni beaten at Silph Co.: the Route 21 and Route 19 sea blockades lift.", dict(
        add_flags=["FLAG_KANTO_STORY_SILPH_CLEARED", "FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE", "FLAG_KANTO_HIDE_SAFFRON_ROCKETS"],
        del_flags=["FLAG_KANTO_HIDE_SAFFRON_CIVILIANS"])),
    ("sabrina", "Marsh Badge.", dict(add_flags=["FLAG_BADGE_KANTO_6_GET"])),
    ("secret_key", "The SECRET KEY taken from the Pokemon Mansion's B1F (Cinnabar Gym's door opens).", dict(
        add_flags=["FLAG_KANTO_ITEM_POKEMON_MANSION_B1F_SECRET_KEY"], add_items=["ITEM_SECRET_KEY"])),
    ("blaine", "Volcano Badge (Waterfall's badge). Waterfall itself now comes from the Sevii 1-3 quest.", dict(
        add_flags=["FLAG_BADGE_KANTO_7_GET"])),
    ("sevii_trip", "Bill takes the player to One Island: Tri-Pass and Meteorite (VAR_KANTO_SEVII 4), so the Seagallop runs.", dict(
        add_vars={"VAR_KANTO_SEVII": 4}, add_items=["ITEM_TRI_PASS", "ITEM_METEORITE"])),
    ("sevii_quest", "Sevii 1-3 quest done: the biker gang beaten, Lostelle found, the Meteorite delivered; HM07 Waterfall.", dict(
        add_flags=["FLAG_KANTO_HIDE_THREE_ISLAND_BIKERS", "FLAG_KANTO_HIDE_THREE_ISLAND_LONE_BIKER",
                   "FLAG_KANTO_HIDE_THREE_ISLAND_ANTIBIKERS", "FLAG_KANTO_STORY_SEVII_QUEST_DONE",
                   "FLAG_KANTO_HIDE_LOSTELLE_IN_BERRY_FOREST"],
        add_vars={"VAR_KANTO_SEVII": 10, "VAR_KANTO_SEVII_BIKERS": 4}, add_hms=["WATERFALL"])),
    ("johto", "Johto finished: eight Johto badges, Whirlpool, Rock Climb (Dragon's Den). Back in Kanto.", dict(
        add_flags=[f"FLAG_BADGE_JOHTO_{i}_GET" for i in range(1, 9)] + ["FLAG_JOHTO_STORY_FOUGHT_SUICUNE"], add_hms=["WHIRLPOOL", "ROCK_CLIMB"])),
    ("viridian", "Earth Badge (Viridian Gym, Kanto badge 8).", dict(add_flags=["FLAG_BADGE_KANTO_8_GET"])),
    ("indigo", "The Indigo league beaten (FLAG_DITTO_INDIGO_CLEARED); Dig HM.", dict(
        add_flags=["FLAG_DITTO_INDIGO_CLEARED", "FLAG_DITTO_HEARD_NAVEL_RUMOUR"], add_hms=["DIG_SPOT"])),
    ("ruby", "CELIO's errand: asked (the Ruby Path opens), Mt. Ember's Rockets gone, the RUBY handed over: Islands 4-7.", dict(
        add_flags=["FLAG_DITTO_RUBY_ASKED", "FLAG_KANTO_HIDE_MT_EMBER_EXTERIOR_ROCKETS", "FLAG_DITTO_SEVII_4567_OPEN"],
        add_items=["ITEM_RAINBOW_PASS"])),
    ("sevii_late", "Islands 4-7 played: Lorelei helped (the Ruin Valley scientist leaves), Articuno met.", dict(
        add_flags=["FLAG_KANTO_HIDE_ICEFALL_CAVE_ROCKETS", "FLAG_KANTO_HIDE_RUIN_VALLEY_SCIENTIST",
                   "FLAG_KANTO_STORY_FOUGHT_ARTICUNO"])),
    ("cerulean_cave", "Cerulean Cave's conditions met (INDIGO, CELIO has the SAPPHIRE): the guard on (1,13) has gone.", dict(
        add_flags=["FLAG_KANTO_HIDE_CERULEAN_CAVE_GUARD"])),
]
STATE_NAMES = [s[0] for s in STATES]

# FireRed's own schedule for the HMs this game hands out early. Used by the "early ability" analysis:
# the same story state, but the player only has an HM from the state FireRed gives it.
FR_HM_STATE = {"CUT": "surge", "SURF": "koga", "ROCK_SMASH": "blaine", "FLASH": "brock", "FLY": "tower_flute",
               "STRENGTH": "koga", "WATERFALL": "sevii_quest", "WHIRLPOOL": "johto", "ROCK_CLIMB": "johto", "DIG_SPOT": "indigo"}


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
# The Seagallop ferry (data/scripts/ditto_seagallop.inc)
# --------------------------------------------------------------------------------------------
ISLANDS = ["One", "Two", "Three", "Four", "Five", "Six", "Seven"]


def sailor_xy(mapname, script_part):
    ev = json.loads((REPO / "data/maps" / mapname / "map.json").read_text())
    (o,) = [o for o in ev["object_events"] if o["script"].endswith(script_part)]
    return o["x"], o["y"]


def ferry_dests(story):
    """{map name: (sailor x, sailor y, [(destination map, x, y)])} for this story state."""
    harbor = {n: (f"{n}Island_Harbor", 8, 5) for n in ISLANDS}
    harbor["Vermilion"] = ("VermilionCity", 23, 32)
    all_open = story.flag("FLAG_DITTO_SEVII_4567_OPEN")
    offered = (lambda here: ["Vermilion"] + ISLANDS) if all_open else (lambda here: ["Vermilion"] + ISLANDS[:3])
    out = {}
    for n in ISLANDS:
        m = f"{n}Island_Harbor"
        out[m] = sailor_xy(m, "_EventScript_Sailor") + ([harbor[d] for d in offered(n) if d != n],)
    if story.var("VAR_KANTO_SEVII") >= 4:       # the Tri-Pass
        out["VermilionCity"] = sailor_xy("VermilionCity", "_EventScript_FerrySailor") + (
            [harbor[d] for d in offered("Vermilion") if d != "Vermilion"],)
    # NAVEL ROCK (RAIKOU, ENTEI): offered from every port above once INDIGO, SUICUNE and the rumour are
    # done; its sailor only goes back to VERMILION.
    navel = "Kanto_NavelRock_Harbor"
    if all(story.flag(f) for f in ("FLAG_DITTO_INDIGO_CLEARED", "FLAG_JOHTO_STORY_FOUGHT_SUICUNE",
                                   "FLAG_DITTO_HEARD_NAVEL_RUMOUR")):
        for x, y, dests in out.values():
            dests.append((navel, 8, 5))
    out[navel] = sailor_xy(navel, "_EventScript_Sailor") + ([harbor["Vermilion"]],)
    return out


# The Fast Ship S.S. AQUA (data/maps/VermilionCity/scripts.inc, VermilionCity_EventScript_FastShip): once
# the HOENN LEAGUE is beaten, Vermilion's ferry man also lets the player sail to Johto's Olivine Port,
# which is outside this search, so it is only ever a way out. The ship lands back at (23,32).
SHIP_FLAG = "FLAG_SYS_GAME_CLEAR"
SHIP_LANDING = ("VermilionCity", 23, 32)


def ship_sailor(story):
    return sailor_xy("VermilionCity", "_EventScript_FerrySailor") if story.flag(SHIP_FLAG) else None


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
    # --- the Kanto return ---
    *[R(f"route23_{badge.lower()}_guard",
        f"Route 23: the {badge.title()} Badge guard's trigger tiles walk the player back without that badge.",
        f"Route23 scripts ({badge.title()}BadgeGuardTrigger)",
        (lambda n: lambda s: not s.flag(f"FLAG_BADGE_KANTO_{n}_GET"))(n),
        block=[("Route23", c["x"], c["y"]) for c in json.loads((REPO / "data/maps/Route23/map.json").read_text())["coord_events"]
               if c.get("script") == f"Route23_EventScript_{badge.title()}BadgeGuardTrigger"],
        targets=["Kanto_VictoryRoad_1F", "IndigoPlateau_Exterior"])
      for n, badge in enumerate(["CASCADE", "THUNDER", "RAINBOW", "SOUL", "MARSH", "VOLCANO", "EARTH"], 2)],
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
    R("vermilion_gym_guard",
      "Vermilion City: a guard stands at (14,26), the only tile in front of the gym door, until the S.S. Anne's captain has been "
      "helped (added 2026-12-20; hide flag FLAG_KANTO_GOT_HM01). Closes the cut tree and the Surf inlet alike.",
      "VermilionCity map.json object, script VermilionCity_EventScript_GymGuard",
      lambda s: not s.flag("FLAG_KANTO_GOT_HM01"), targets=["VermilionCity_Gym"]),
    R("sea_blockade",
      "Route 21 South, row y=45: boats and Rocket grunts close the channel until Giovanni is beaten at Silph Co.",
      "Route21_South map.json objects, hide flag FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE",
      lambda s: not s.flag("FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE"), targets=["CinnabarIsland"]),
    R("route19_blockade",
      "Route 19, row y=12 (the beach south of the ledges): boats at x=7, 8, 16 and Rocket grunts at x=9-12, 14, 15 close the "
      "way to Route 20 and Seafoam until Giovanni is beaten (the map also sets the hide flag on entry once Silph Co. is cleared).",
      "Route19 map.json objects, hide flag FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE; Route19_OnTransition",
      lambda s: not s.flag("FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE"), targets=["Route20", "SeafoamIslands_1F"]),
    R("silph_door_guard",
      "Saffron City: a Rocket guard stands at (33,31) in front of Silph Co.'s door until Mr. Fuji is rescued "
      "(FLAG_KANTO_RESCUED_MR_FUJI); then he is at (34,31), asleep. He is also hidden once Silph Co. is cleared.",
      "SaffronCity scripts (OnTransition: SetObjectXYPerm LOCALID_SAFFRON_DOOR_GUARD_GRUNT 33,31)",
      lambda s: not s.flag("FLAG_KANTO_RESCUED_MR_FUJI"),
      moves={("SaffronCity", "LOCALID_SAFFRON_DOOR_GUARD_GRUNT"): (33, 31)}, targets=["SilphCo_1F"]),
    R("viridian_gym_guard",
      "Viridian Gym's door: a man stands at (36,11) until the eighth Johto badge (object hide flag FLAG_BADGE_JOHTO_8_GET).",
      "ViridianCity map.json object", lambda s: not s.flag("FLAG_BADGE_JOHTO_8_GET"), targets=["ViridianCity_Gym"]),
    R("indigo_league_guard",
      "Indigo Plateau Center: the guard stands on (4,2) before the Elite Four's door and steps aside (to (5,2)) only with all "
      "eight Kanto badges and the eighth Johto badge, until the league is beaten.",
      "IndigoPlateau_PokemonCenter_1F scripts (CheckGuard)",
      lambda s: not (s.flag("FLAG_BADGE_JOHTO_8_GET") and all(s.flag(f"FLAG_BADGE_KANTO_{i}_GET") for i in range(1, 9))),
      targets=["PokemonLeague_LoreleisRoom"]),
    R("cerulean_cave_guard",
      "Cerulean Cave: the guard at (1,13) until the Indigo league and Celio's Ruby and Sapphire.",
      "CeruleanCity scripts (CheckCaveGuard)", lambda s: not s.flag("FLAG_KANTO_HIDE_CERULEAN_CAVE_GUARD"),
      targets=["CeruleanCave_1F"]),
    R("three_island_bikers",
      "Three Island: the biker gang stands across the road north of the port until beaten (part of the Sevii 1-3 quest).",
      "ThreeIsland map.json objects, hide flag FLAG_KANTO_HIDE_THREE_ISLAND_BIKERS",
      lambda s: not s.flag("FLAG_KANTO_HIDE_THREE_ISLAND_BIKERS"),
      targets=["ThreeIsland_BondBridge", "ThreeIsland_BerryForest"]),
    R("seagallop_islands_4567",
      "Seagallop: Islands 4-7 are offered only once CELIO has the RUBY (no walking or surfing link from Islands 1-3).",
      "data/scripts/ditto_seagallop.inc (FLAG_DITTO_SEVII_4567_OPEN)", lambda s: not s.flag("FLAG_DITTO_SEVII_4567_OPEN"),
      targets=["FourIsland", "FiveIsland", "SixIsland", "SevenIsland"]),
]
RULE = {r.key: r for r in ROADBLOCKS}


# --------------------------------------------------------------------------------------------
# Doors: tiles a script changes at run time (setmetatile), and what opens them
# --------------------------------------------------------------------------------------------
class Door:
    """A run-time collision change. `closed` is applied while the door is shut, `opened` once it opens; a door opens
    from the start in a story state where `story_open` holds, or during the search once the player can stand on or
    beside a tile of EVERY group in `trig` (a quiz machine, the item that is the key, the trainer to beat). The
    tiles of the shut door are the map file's, unless `closed` overrides them. `grants` names a capability (the
    elevator rules read it). `opens_at` is the story state FireRed (or the script) intends it to open."""

    def __init__(self, key, desc, src, closed=None, opened=None, trig=(), story_open=None, targets=(), opens_at=None, touches=(),
                 behs=None, needs=None):
        self.key, self.desc, self.src = key, desc, src
        self.behs = behs or {}             # (MapName, x, y): metatile behaviour once open
        self.needs = needs                 # ability the player must have to open it (e.g. "CUT")
        self.touches = list(touches)       # maps whose moves change without a tile changing (a lift)
        self.closed, self.opened = closed or {}, opened or {}
        self.trig = [list(g) for g in trig]
        self.story_open = story_open
        self.targets, self.opens_at = list(targets), opens_at
        self.block, self.moves, self.scripted = [], {}, True

    def holds(self, story):
        return not (self.story_open and self.story_open(story))


def read(path):
    return (REPO / path).read_text()


def setmetatiles(block):
    return [(int(a), int(b), int(c)) for a, b, c in re.findall(r"setmetatile\s+(\d+),\s*(\d+),\s*\w+,\s*(\d)", block)]


def script_block(text, label):
    m = re.search(rf"^{label}::\n(.*?)\n\treturn", text, re.S | re.M)
    return m.group(1) if m else ""


def object_xy(mapname, script_part):
    ev = json.loads(read(f"data/maps/{mapname}/map.json"))
    hits = [(o["x"], o["y"]) for o in ev["object_events"] if script_part in o["script"]]
    assert len(hits) == 1, (mapname, script_part, hits)
    return (mapname,) + hits[0]


def build_doors():
    out = []
    # Silph Co.: every floor's card-key doors are closed when the floor loads (ditto_silph.inc Close*), open once
    # the CARD KEY (the item ball on 5F) is in the bag and the player has pressed the door.
    text = read("data/scripts/ditto_silph.inc")
    closed = {}
    for label in re.findall(r"^SilphCo_EventScript_Close(\w+)::", text, re.M):
        floor = re.match(r"\d+F", label).group(0)
        for (x, y, c) in setmetatiles(script_block(text, "SilphCo_EventScript_Close" + label)):
            if c:
                closed[(f"SilphCo_{floor}", x, y)] = 1
    key = "FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY"
    out.append(Door("silph_card_doors",
                    f"Silph Co.: {len(closed)} barrier tiles in the card-key doors of floors 2F-11F are closed when each floor loads, until "
                    "the CARD KEY (5F, (22,21)) is in the bag and the door has been pressed.",
                    "data/scripts/ditto_silph.inc (Close*/Open*), SilphCo_*_EventScript_Door*",
                    closed=closed, trig=[[object_xy("SilphCo_5F", "ItemCardKey")]],
                    story_open=lambda s: s.flag(key), targets=["SilphCo_11F", "SilphCo_10F"], opens_at="saffron_open"))
    # Rocket Hideout: B1F's barrier, B4F's barrier and the lift key / lift (all shut until the grunts beside them are beaten)
    def barrier(mapname, tiles):
        return {(mapname, x, y): c for (x, y, c) in tiles}
    b1 = setmetatiles(script_block(read("data/maps/RocketHideout_B1F/scripts.inc"), "RocketHideout_B1F_EventScript_SetBarrier"))
    b4 = setmetatiles(script_block(read("data/maps/RocketHideout_B4F/scripts.inc"), "RocketHideout_B4F_EventScript_SetBarrier"))
    cleared = lambda s: s.flag("FLAG_KANTO_STORY_HIDEOUT_CLEARED")
    out.append(Door("hideout_b1f_barrier",
                    "Rocket Hideout B1F: a barrier at (20..21,19..20) cuts the lift side off from the stairs until the grunt at (21,27) is beaten.",
                    "RocketHideout_B1F scripts (OnLoad SetBarrier, DefeatedGrunt5)",
                    closed=barrier("RocketHideout_B1F", b1), trig=[[("RocketHideout_B1F", 21, 27)]], story_open=cleared,
                    targets=[], opens_at="hideout_tea"))
    out.append(Door("hideout_b4f_barrier",
                    "Rocket Hideout B4F: a barrier at (17..18,12..13) shuts Giovanni's end until both door grunts, at (16,14) and (19,14), are beaten.",
                    "RocketHideout_B4F scripts (OnLoad SetBarrier, DefeatedGrunt2/3)",
                    closed=barrier("RocketHideout_B4F", b4), trig=[[("RocketHideout_B4F", 16, 14)], [("RocketHideout_B4F", 19, 14)]],
                    story_open=cleared, targets=[], opens_at="hideout_tea"))
    out.append(Door("hideout_lift",
                    "The Rocket Hideout lift works only with the LIFT KEY: a grunt at (4,2) on B4F drops it at (3,2).",
                    "RocketHideout_Elevator scripts (FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT)",
                    trig=[[("RocketHideout_B4F", 4, 2)], [("RocketHideout_B4F", 3, 2)]],
                    story_open=lambda s: s.flag("FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT"), targets=[], opens_at="hideout_tea",
                    touches=["RocketHideout_Elevator"]))
    # Celadon Game Corner: the stairs to the hideout are hidden until the poster's switch is pressed. The map file holds
    # the stairs open ((15,2) an east arrow warp); closed, (15,2) is plain floor. Pressing the poster needs the
    # Rocket who stands in front of it at (11,2) beaten (he is then hidden).
    out.append(Door("celadon_poster",
                    "Celadon Game Corner: the hideout's stairs ((15,2), an arrow warp east) are hidden until the poster's switch is pressed "
                    "(FLAG_KANTO_OPENED_ROCKET_HIDEOUT); the Rocket at (11,2) stands in front of the poster until he is beaten.",
                    "CeladonCity_GameCorner scripts (OnLoad HideRocketHideout, Poster)",
                    closed={("CeladonCity_GameCorner", 15, 2): 1}, trig=[[("CeladonCity_GameCorner", 11, 2)]],
                    story_open=lambda s: s.flag("FLAG_KANTO_OPENED_ROCKET_HIDEOUT"),
                    targets=["RocketHideout_B1F"], opens_at="surge"))
    # Cinnabar: the gym door is locked until the SECRET KEY; the gym's six doors open with the quiz machines (right answer)
    out.append(Door("cinnabar_gym_lock",
                    "Cinnabar Island: the gym door pushes the player back from (20,5) until the SECRET KEY (Mansion B1F, (5,7)) is taken.",
                    "CinnabarIsland map.json trigger (20,5) VAR_TEMP_1 == 0; OnTransition",
                    closed={("CinnabarIsland", 20, 5): 1}, trig=[[object_xy("PokemonMansion_B1F", "ItemSecretKey")]],
                    story_open=lambda s: s.flag("FLAG_KANTO_ITEM_POKEMON_MANSION_B1F_SECRET_KEY"),
                    targets=["CinnabarIsland_Gym"], opens_at="silph"))
    gtext = read("data/maps/CinnabarIsland_Gym/scripts.inc")
    gym = json.loads(read("data/maps/CinnabarIsland_Gym/map.json"))
    for n in range(1, 7):
        opened = {("CinnabarIsland_Gym", x, y): c for (x, y, c) in
                  setmetatiles(script_block(gtext, f"CinnabarIsland_Gym_EventScript_OpenDoor{n}"))}
        # the six open scripts end in "return" like the rest; the one before the label is the last statement
        machines = [("CinnabarIsland_Gym", b["x"], b["y"]) for b in gym["bg_events"] if f"Quiz{n}" in b.get("script", "")]
        out.append(Door(f"cinnabar_gym_quiz{n}",
                        f"Cinnabar Gym: door {n} (the closed barrier in the map file) opens when quiz {n}'s machine at "
                        f"{machines[0][1]}..{machines[1][1]},{machines[0][2]} is answered right (or its trainer beaten); every door opens with the Volcano Badge.",
                        "CinnabarIsland_Gym scripts (OpenDoor%d, Quiz%dComplete)" % (n, n),
                        opened=opened, trig=[machines], story_open=lambda s: s.flag("FLAG_BADGE_KANTO_7_GET"),
                        targets=[], opens_at="silph"))
    # Victory Road: rock barriers opened by a Strength boulder on a floor switch
    for key, mapname, x, y, sx, sy in [("vr_1f", "Kanto_VictoryRoad_1F", 12, 14, 20, 16), ("vr_2f_a", "VictoryRoad_2F", 13, 10, 2, 19),
                                       ("vr_2f_b", "VictoryRoad_2F", 33, 16, 14, 19), ("vr_3f", "VictoryRoad_3F", 12, 12, 7, 7)]:
        out.append(Door(f"{key}_barrier",
                        f"Victory Road: the barrier at ({x},{y}..{y + 1}) on {mapname} stays until a boulder is on the switch at ({sx},{sy}).",
                        f"{mapname} scripts (OnLoad SetBarrier, FloorSwitch)",
                        closed={(mapname, x, y): 1, (mapname, x, y + 1): 1}, trig=[[(mapname, sx, sy)]],
                        targets=[], opens_at=None, needs="STRENGTH"))
    # Sevii: the Rocket Warehouse's door and the Dotted Hole's
    out.append(Door("sevii_dotted_hole",
                    "Six Island, Ruin Valley: the Dotted Hole's door at (24,24) is shut until a Pokemon Cuts it (the scientist in "
                    "front leaves once Lorelei is helped).",
                    "SixIsland_RuinValley scripts (DottedHoleDoor), ditto_sevii_late.inc EventScript_DittoCutDottedDoor",
                    closed={("SixIsland_RuinValley", 24, 24): 1}, opened={("SixIsland_RuinValley", 24, 24): 0},
                    behs={("SixIsland_RuinValley", 24, 24): MB["MB_NON_ANIMATED_DOOR"]}, needs="CUT",
                    trig=[[("SixIsland_RuinValley", 24, 24)]],
                    story_open=lambda s: s.flag("FLAG_KANTO_STORY_CUT_RUIN_VALLEY_DOOR"),
                    targets=["SixIsland_DottedHole_1F", "SixIsland_DottedHole_SapphireRoom"], opens_at="sevii_late"))
    sapphire = object_xy("SixIsland_DottedHole_SapphireRoom", "Sapphire")
    out.append(Door("ruby_path",
                    "Mt. Ember: the Ruby Path's mouth at (42,39) is rock until CELIO asks for the gemstone.",
                    "MtEmber_Exterior scripts (OnLoad OpenCave)",
                    closed={("MtEmber_Exterior", 42, 39): 1}, opened={("MtEmber_Exterior", 42, 39): 0},
                    behs={("MtEmber_Exterior", 42, 39): DOOR_WARP}, trig=[[]],
                    story_open=lambda s: s.flag("FLAG_DITTO_RUBY_ASKED"), targets=["MtEmber_RubyPath_1F"], opens_at="ruby"))
    out.append(Door("sevii_warehouse",
                    "Five Island Meadow: the Rocket Warehouse's door at (12,21) needs the second password, which the thief in the "
                    "Dotted Hole's Sapphire room gives away.",
                    "FiveIsland_Meadow scripts (WarehouseDoor), SixIsland_DottedHole_SapphireRoom",
                    opened={("FiveIsland_Meadow", 12, 21): 1}, behs={("FiveIsland_Meadow", 12, 21): DOOR_WARP},
                    closed={("FiveIsland_Meadow", 12, 21): 1}, trig=[[sapphire], [("FiveIsland_Meadow", 12, 21)]],
                    story_open=lambda s: s.flag("FLAG_KANTO_UNLOCKED_ROCKET_WAREHOUSE"),
                    targets=["FiveIsland_RocketWarehouse"], opens_at="sevii_late"))
    return out


DOORS = build_doors()
DOOR = {d.key: d for d in DOORS}
GATES = ROADBLOCKS + DOORS

# Elevators (MAP_DYNAMIC warps): the floors the panel offers, from each elevator's scripts.inc (setdynamicwarp);
# the lift also needs a door key to be open (a capability).
ELEVATORS = {"GoldenrodDeptStoreElevator": None, "SilphCo_Elevator": None, "CeladonCity_DepartmentStore_Elevator": None, "RocketHideout_Elevator": "hideout_lift",
             "TrainerTower_Elevator": None}


def elevator_floors():
    out = {}
    for name in ELEVATORS:
        text = read(f"data/maps/{name}/scripts.inc")
        out[name] = [(mid, int(x), int(y)) for mid, x, y in re.findall(r"setdynamicwarp (MAP_\w+), (\d+), (\d+)", text)]
    # Trainer Tower's lift has no floor to pick but the lobby: it returns the rider to the warp they came in by
    for mapname in ("TrainerTower_Roof",):   # (8F's elevator warp is walled in, so no one gets on there)
        ev = json.loads((REPO / "data/maps" / mapname / "map.json").read_text())
        out["TrainerTower_Elevator"] += [(ev["id"], w["x"], w["y"]) for w in ev["warp_events"]
                                         if w["dest_map"] == "MAP_TRAINER_TOWER_ELEVATOR"]
    return out


ELEVATOR_FLOORS = elevator_floors()

# Gates FireRed has that this tree does not script yet (placeholders or not placed at all), listed as
# gates so that a bypass of them is reported as "unscripted" and not as a bug of the model.
# (key, description, target maps, state at which FireRed opens it)
UNSCRIPTED = [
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
        # doors: collision the map file does not have until a script has run
        if story.flag("FLAG_BADGE_JOHTO_8_GET") and all(story.flag(f"FLAG_BADGE_KANTO_{i}_GET") for i in range(1, 9)) \
                and not story.flag("FLAG_DITTO_INDIGO_CLEARED"):
            self.moved[(world.by_name["IndigoPlateau_PokemonCenter_1F"].id, "LOCALID_INDIGO_LEAGUE_GUARD")] = (5, 2)
        self.static_boulders = False    # True: Victory Road's boulders never give way (an under-approximation, for the checks)
        self.col_over = {}
        self.beh_over = {}
        self.ferry = ferry_dests(story)
        self.ship = ship_sailor(story)
        self.shut = []
        self.open_doors = set()
        for d in DOORS:
            if d.key in self.disabled or (d.story_open and d.story_open(story)):
                self.open_door(d)
            else:
                self.shut.append(d)
                self.set_cols(d.closed)
        self.objects = {}      # map id -> {(x,y): [Obj kind]} of present blocking objects
        for m in world.maps.values():
            occ = {}
            for ob in m.objs:
                if ob.flag != "0" and ob.flag in story.flags:
                    continue
                if ob.kind in ("item", "wander", "none"):
                    continue
                xy = self.moved.get((m.base, ob.local_id), (ob.x, ob.y))
                occ.setdefault(xy, []).append(ob)
            self.objects[m.id] = occ
        self.climb = {}
        for (mid, x, y, d, hgt) in world.rock_climb:
            dx, dy = {N: (0, -1), S: (0, 1), E: (1, 0), W: (-1, 0)}[d]
            near, far = (x - dx, y - dy), (x + dx * hgt, y + dy * hgt)
            self.climb[(mid, *near, d)] = far
            self.climb[(mid, *far, {N: S, S: N, E: W, W: E}[d])] = near
        self.parent = {}
        self.exits = {}        # exit map id -> first state that reached it
        self.start = start
        self.confine = None    # a map id: moves that leave it are dropped (the self-checks use this)
        self.freeze = False    # no run-time variant switching (mansion statues, Seafoam dam)
        self.changed = set()
        self.pin = set()       # door keys held shut whatever the player reaches (the self-checks use this)

    # -- run-time doors ----------------------------------------------------------------------
    def set_cols(self, cols):
        for (mn, x, y), c in cols.items():
            for sfx in ("", "#on", "#stopped"):
                mid = self.w.by_name[mn].id + sfx
                if mid in self.w.maps:
                    self.col_over[(mid, x, y)] = c

    def open_door(self, d):
        self.open_doors.add(d.key)
        for (mn, x, y), b in d.behs.items():
            self.beh_over[(self.w.by_name[mn].id, x, y)] = b
        for (mn, x, y) in d.closed:
            for sfx in ("", "#on", "#stopped"):
                self.col_over.pop((self.w.by_name[mn].id + sfx, x, y), None)
        self.set_cols(d.opened)

    def open_ready(self):
        """Open every shut door whose triggers the player can now reach; True if any opened."""
        if not self.shut:
            return False
        near = {}
        for st in self.parent:
            near.setdefault(bid(st[0]), set()).add((st[1], st[2]))
        opened = []
        for d in self.shut:
            ok = True
            for group in d.trig:
                hit = False
                for (mn, x, y) in group:
                    pos = near.get(self.w.by_name[mn].id, ())
                    if any(q in pos for q in ((x, y), (x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))):
                        hit = True
                        break
                ok &= hit
            if d.needs and d.needs not in self.abil:
                ok = False
            if ok and d.trig:
                opened.append(d)
        opened = [d for d in opened if d.key not in self.pin]
        self.changed = set()
        for d in opened:
            self.shut.remove(d)
            self.open_door(d)
            self.changed.update(self.w.by_name[mn].id for (mn, _, _) in list(d.closed) + list(d.opened))
            self.changed.update(self.w.by_name[mn].id for mn in d.touches)
        return bool(opened)

    def beh_at(self, m, x, y):
        v = self.beh_over.get((m.id, x, y))
        return m.beh[y * m.w + x] if v is None else v

    def col_at(self, m, x, y):
        v = self.col_over.get((m.id, x, y))
        return m.col[y * m.w + x] if v is None else v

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
            if ob.kind == "boulder" and self.static_boulders and "VictoryRoad" in m.name:
                return "npc"
            return ob.kind
        return None

    def enter_check(self, m, x, y, m2, x2, y2, d, e, p, allow_surf_start=True, forced=False):
        """Can the player step from (m,x,y) to (m2,x2,y2)? Returns (new e, new p, note) or None."""
        i, j = y * m.w + x, y2 * m2.w + x2
        if (m2.id, x2, y2) in self.blocked_tiles:
            return None
        cb, db = self.beh_at(m, x, y), self.beh_at(m2, x2, y2)
        if cb in BLOCKS[d] or db in BLOCKS[OPP[d]]:
            return None
        note = ""
        if self.col_at(m2, x2, y2):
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
            if loc is None or loc[1] is None or self.col_at(loc[0], loc[1], loc[2]) or self.obj_blocks(loc[0], loc[1], loc[2], e):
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
                if self.confine is None or r[0][0] == self.confine or (r[0][0] != "EXIT" and bid(r[0][0]) == bid(self.confine)):
                    yield r
        # the Seagallop: beside a harbor's sailor (or Vermilion's ferry man)
        sailor = self.ferry.get(m.name)
        if sailor is not None and abs(x - sailor[0]) + abs(y - sailor[1]) == 1 and self.confine is None:
            for mn, fx, fy in sailor[2]:
                yield self.landing(self.w.by_name[mn], fx, fy), "ferry"
        if (self.ship is not None and m.name == "VermilionCity" and self.confine is None
                and abs(x - self.ship[0]) + abs(y - self.ship[1]) == 1):
            yield ("EXIT", "MAP_OLIVINE_PORT"), "fast ship"
        # HM11 Dig between linked soft-ground spots
        if "DIG_SPOT" in self.abil and self.confine is None:
            for a, b in self.w.dig_pairs:
                for src, dst in ((a, b), (b, a)):
                    if src == (m.base, x, y) and dst[0] in self.w.maps:
                        yield self.landing(self.w.maps[dst[0]], dst[1], dst[2]), "dig"
        # a run-time variant of this floor (Pokemon Mansion statue switch; Seafoam dam)
        if m.toggle is not None and not self.freeze:
            kind, other, statues = m.toggle
            ok = False
            if kind == "statue":
                ok = any(abs(x - sx) + abs(y - sy) == 1 for sx, sy in statues)
            elif kind == "dam":
                ok = "STRENGTH" in self.abil
            if ok:
                om = self.w.maps[other]
                if not self.col_at(om, x, y) and self.obj_blocks(om, x, y, e) is None:
                    yield (other, x, y, e, p), "switch"

    def landing(self, dmap, wx, wy):
        te = dmap.elev[wy * dmap.w + wx]
        ne = te if te != ELEV_MULTI else ELEV_LAND
        return (dmap.id, wx, wy, ne, ne if ne != ELEV_ANY else ELEV_LAND)

    def warp_result(self, m, x, y, note):
        """The states a warp tile leads to (a list: an elevator leads to several floors, a Seafoam hole to two layouts)."""
        wd = m.warp_at.get((x, y))
        dm, wx, wy = m.warp_dest[wd]
        if dm == "MAP_DYNAMIC":
            need = ELEVATORS.get(m.name)
            if need and need not in self.open_doors:
                # without the key, leaving the lift returns the player to the floor they came from
                return [(self.landing(self.w.maps[mid], fx, fy), (note + " elevator").strip())
                        for mid, fx, fy in ELEVATOR_FLOORS[m.name] if mid == m.entry]
            return [(self.landing(self.w.maps[mid], fx, fy), (note + " elevator").strip())
                    for mid, fx, fy in ELEVATOR_FLOORS[m.name]]
        if wx is None:
            return [(("EXIT", dm), (note + " warp").strip())]
        dmap = self.w.maps[dm]
        if not dmap.suffix and (dmap.name, wx, wy) in FALL_TILES:
            # B2F's holes drop onto B3F's current: carried down to B4F, unless the dam is in (taken as buildable with Strength)
            res = [(self.landing(self.w.by_name[FALL_LANDING[0]], *FALL_LANDING[1:]), (note + " current ride").strip())]
            if "STRENGTH" in self.abil and not self.freeze:
                res.append((self.landing(self.w.maps[dmap.id + "#stopped"], wx, wy), (note + " warp").strip()))
            return res
        return [(self.landing(dmap, wx, wy), (note + " warp").strip())]

    def press(self, m, x, y, e, p, d):
        dx, dy = DIRS[d]
        out = []
        # arrow warp: standing on it and pressing its direction
        if (x, y) in m.warp_at and m.beh[y * m.w + x] in ARROW_WARP[d]:
            out.extend(self.warp_result(m, x, y, "arrow"))
        loc = self.locate(m, x + dx, y + dy)
        if loc is None:
            return out
        m2, x2, y2 = loc
        if x2 is None:
            return out + [(("EXIT", m2), "edge")]
        # animated door: walking north into it warps, whatever its collision
        if d == N and self.beh_at(m2, x2, y2) == DOOR_WARP and (x2, y2) in m2.warp_at and (m2.id, x2, y2) not in self.blocked_tiles:
            out.extend(self.warp_result(m2, x2, y2, "door"))
        # ledge: the tile in front is a ledge in this direction: jump two tiles
        jb = m2.beh[y2 * m2.w + x2]
        if jb == LEDGE[d]:
            loc2 = self.locate(m2, x2 + dx, y2 + dy)
            if loc2 is not None and loc2[1] is not None:
                m3, x3, y3 = loc2
                if self.col_at(m3, x3, y3) == 0 and self.obj_blocks(m3, x3, y3, e) is None and (m3.id, x3, y3) not in self.blocked_tiles:
                    ne = m3.elev[y3 * m3.w + x3]
                    out.extend(self.finish(m3, x3, y3, ne if ne not in (ELEV_MULTI,) else e, p, "ledge jump"))
            return out
        # waterfall: surfing north into a waterfall tile
        if jb == WATERFALL and d == N and e == ELEV_SURF and "WATERFALL" in self.abil:
            yy = y2
            while yy >= 0 and m2.beh[yy * m2.w + x2] == WATERFALL:
                yy -= 1
            if yy >= 0 and self.col_at(m2, x2, yy) == 0 and self.obj_blocks(m2, x2, yy, ELEV_SURF) is None:
                return self.finish(m2, x2, yy, ELEV_SURF, ELEV_SURF, "waterfall")
            return []
        # rock climb
        k = (m.id, x, y, d)
        if k in self.climb and "ROCK_CLIMB" in self.abil:
            tx, ty = self.climb[k]
            out.extend(self.finish(m, tx, ty, m.elev[ty * m.w + tx] or ELEV_LAND, ELEV_LAND, "rock climb"))
        chk = self.enter_check(m, x, y, m2, x2, y2, d, e, p)
        if chk is None:
            return out
        ne, np_, note = chk
        if note == "surf":
            ne, np_ = ELEV_SURF, ELEV_SURF
        out.extend(self.finish(m2, x2, y2, ne, np_, note, came_from=(m, x, y), d=d))
        return out

    def finish(self, m, x, y, e, p, note, came_from=None, d=None):
        """After arriving on (x,y): warps, then spinner arrows and currents. Returns a list of (state, note)."""
        seen = set()
        slide = None            # ("spin"|"current", direction)
        steps_note = note
        while True:
            b = self.beh_at(m, x, y)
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
        if not m.suffix and (m.name, x, y) in CURRENT_END_TILES:
            return [(self.landing(self.w.by_name[FALL_LANDING[0]], *FALL_LANDING[1:]), (steps_note + " current ride").strip())]
        return [((m.id, x, y, e, p), steps_note)]

    # -- the search -----------------------------------------------------------------------
    def run(self, abilities, start, freeze=False, confine=None):
        self.abil = set(abilities)
        self.freeze, self.confine = freeze, confine
        mid, x, y = start
        m = self.w.maps[mid]
        te = m.elev[y * m.w + x]
        e = te if te != ELEV_MULTI else ELEV_LAND
        p = e if e not in (ELEV_ANY,) else ELEV_LAND
        s0 = (mid, x, y, e, p)
        self.parent = {s0: (None, "start")}
        dq = deque([s0])
        while True:
            while dq:
                st = dq.popleft()
                for ns, note in self.moves_from(st):
                    if ns[0] == "EXIT":
                        self.exits.setdefault(ns[1], (st, note))
                        continue
                    if ns not in self.parent:
                        self.parent[ns] = (st, note)
                        dq.append(ns)
            if not self.open_ready():
                break
            # a door opened: positions on the maps it changed may have new moves
            dq.extend(st for st in self.parent if bid(st[0]) in self.changed)
        return self

    def maps_reached(self):
        r = {}
        for st in self.parent:
            r.setdefault(bid(st[0]), st)
        return r

    def tiles(self, mapname):
        """Tiles of a map reached, in any variant of its layout."""
        base = self.w.by_name[mapname].id
        return {(st[1], st[2]) for st in self.parent if bid(st[0]) == base}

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
    return {m for m in ("CUT", "SURF", "ROCK_SMASH", "STRENGTH", "FLASH", "WATERFALL", "ROCK_CLIMB", "FLY", "DIG_SPOT") if story.can(m)}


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
    if isinstance(rule, Door):
        return rule.opens_at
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
            if bid(u[0]) in lost:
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
    for r in GATES:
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
        for r in GATES:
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
    print("\nRoadblock rules and doors:")
    for r in GATES:
        print(f"  {r.key:24s} opens at {gate_opening_state(r) or 'never':12s} {r.desc}")


# --------------------------------------------------------------------------------------------
# Self-check against results the in-game tests prove
# --------------------------------------------------------------------------------------------
def self_check_ship(world, check):
    """kship_*: the S.S. AQUA opens nothing in Kanto and nobody is stranded by it."""
    ok = True

    def chk(name, cond, detail=""):
        nonlocal ok
        check(name, cond, detail)
        ok &= bool(cond)
    chk("kship_shut: no story state before the Hoenn league sails the Fast Ship",
        not any(run_state(world, n).ship or "MAP_OLIVINE_PORT" in run_state(world, n).exits for n in STATE_NAMES))
    base = run_state(world, "sevii_late")
    story = Story(base.story.flags | {SHIP_FLAG}, base.story.vars, base.story.items, base.story.hms)
    after = search(world, story)
    chk("kship_voyage: after the league the ship is a way out of Vermilion to Olivine", "MAP_OLIVINE_PORT" in after.exits)
    chk("kship_voyage: and it adds no Kanto or Sevii map", set(after.maps_reached()) == set(base.maps_reached()))
    landed = search(world, story, start=SHIP_LANDING)
    chk("kship_voyage: from the ship's landing place the player can walk on to Vermilion's Pokemon Center",
        world.by_name["VermilionCity_PokemonCenter_1F"].id in landed.maps_reached())
    return ok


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
    vg = world.by_name["VermilionCity_Gym"].id
    check("closed bypass: Vermilion Gym is not reached at misty_bill (the guard at (14,26)), but is at surge (the captain helped)",
          vg not in run_state(world, "misty_bill").maps_reached() and vg in run_state(world, "surge").maps_reached())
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
    ok &= self_check_ship(world, check)
    ok &= self_check_sevii(world, check)
    ok &= self_check_scripted(world, check)
    ok &= self_check_trapped(world, check)
    print("self-check", "passed" if ok else "FAILED")
    return 0 if ok else 1


def search(world, story, pin=(), start=START, **kw):
    """A full search from `start` in a given story (a Story, not a state name), with some doors held shut."""
    s = Search(world, story)
    s.pin = set(pin)
    s.run(abilities_of(story), (world.by_name[start[0]].id,) + tuple(start[1:]), **kw)
    return s


def local(world, story, mapname, xy, suffix="", pin=()):
    """Tiles reached without leaving one floor, from a tile of it, with the run-time variants frozen."""
    m = world.by_name[mapname]
    s = Search(world, story)
    s.pin = set(pin)
    s.run(abilities_of(story), (m.id + suffix,) + tuple(xy), freeze=True, confine=m.id)
    return {(st[1], st[2]) for st in s.parent}


def flood(m, start, extra_blocked=()):
    """Plain 4-neighbour flood over a map's collision (no objects, no warps): what walking alone joins."""
    seen, dq = {start}, deque([start])
    while dq:
        x, y = dq.popleft()
        for dx, dy in DIRS.values():
            q = (x + dx, y + dy)
            if 0 <= q[0] < m.w and 0 <= q[1] < m.h and q not in seen and m.col[q[1] * m.w + q[0]] == 0 and q not in extra_blocked:
                seen.add(q)
                dq.append(q)
    return seen


def self_check_sevii(world, check):
    """What the Sevii (ksst_*, kslt_*) and Kanto return (kret_*) tests prove."""
    ok = True

    def chk(name, cond, detail=""):
        nonlocal ok
        check(name, cond, detail)
        ok &= bool(cond)

    def has(s, mapname):
        return world.by_name[mapname].id in s.maps_reached()

    before, trip = run_state(world, "blaine"), run_state(world, "sevii_trip")
    chk("ksst_ferry: without the Tri-Pass no island is reached; with it Islands 1-3 are, and not 4-7",
        not has(before, "OneIsland") and all(has(trip, f"{n}Island") for n in ("One", "Two", "Three"))
        and not any(has(trip, f"{n}Island") for n in ("Four", "Five", "Six", "Seven")))
    late = run_state(world, "ruby")
    chk("ksst_ferry: with the RUBY handed over all seven are", all(has(late, f"{n}Island") for n in ISLANDS))
    chk("ksst_quest: the bikers bar the road north on Three Island until beaten (nothing north of y = 23 before)",
        min(y for _, y in trip.tiles("ThreeIsland")) > 23 and min(y for _, y in run_state(world, "sevii_quest").tiles("ThreeIsland")) < 23)
    sl = story_at("sevii_late")
    chk("kslt_dotted: the Dotted Hole needs Cut (and is reached with it)",
        not has(run_state(world, "sevii_late", drop=["CUT"]), "SixIsland_DottedHole_1F")
        and has(run_state(world, "sevii_late"), "SixIsland_DottedHole_1F"))
    chk("kslt_warehouse: the warehouse is shut without the Dotted Hole's password (door held shut), open with it",
        not has(search(world, sl, pin=["sevii_warehouse"]), "FiveIsland_RocketWarehouse")
        and has(search(world, sl), "FiveIsland_RocketWarehouse"))
    w = search(world, sl)
    chk("kslt_paths: Lost Cave's tenth room and the Sapphire room are reached", has(w, "FiveIsland_LostCave_Room10")
        and has(w, "SixIsland_DottedHole_SapphireRoom"))
    chk("ksrb_ruby: the Ruby Path is shut until CELIO asks, then reaches the RUBY's room",
        not has(run_state(world, "indigo"), "MtEmber_RubyPath_1F") and has(run_state(world, "ruby"), "MtEmber_RubyPath_B5F"))
    chk("ksrb_ferry: Islands 4-7 are not reached on INDIGO alone, and are once the RUBY is handed over",
        not has(run_state(world, "indigo"), "FourIsland") and has(run_state(world, "ruby"), "FourIsland"))
    chk("kret_route23: the Rock Climb face is the only way to Victory Road: not reached without Rock Climb",
        not has(run_state(world, "viridian", drop=["ROCK_CLIMB"]), "Kanto_VictoryRoad_1F")
        and has(run_state(world, "viridian"), "IndigoPlateau_Exterior"))
    chk("kret_route23: ... nor without the Earth Badge", not has(run_state(world, "johto"), "Kanto_VictoryRoad_1F"))

    def static(pin):
        story = story_at("viridian")
        x = Search(world, story)
        x.static_boulders, x.pin = True, set(pin)
        x.run(abilities_of(story), (world.by_name[START[0]].id,) + START[1:])
        return x
    chk("kret_victory: with boulders never giving way, Indigo is still reached once each barrier's switch is reachable",
        has(static([]), "IndigoPlateau_Exterior"))
    for d in ("vr_1f_barrier", "vr_2f_a_barrier", "vr_2f_b_barrier"):
        chk(f"kret_victory: ... and not with {d} held shut", not has(static([d]), "IndigoPlateau_Exterior"))
    chk("kret_league: Lorelei's room is reached with all the badges, and not before the eighth Johto badge",
        has(run_state(world, "viridian"), "PokemonLeague_LoreleisRoom")
        and not has(run_state(world, "blaine"), "PokemonLeague_LoreleisRoom"))
    chk("kret_mewtwo: Cerulean Cave is shut until the guard goes",
        not has(run_state(world, "sevii_late"), "CeruleanCave_1F") and has(run_state(world, "cerulean_cave"), "CeruleanCave_1F"))
    return ok


def self_check_scripted(world, check):
    """What the in-game tests of areas 4, 6 and 7 and the end-to-end playthrough prove about the scripted doors."""
    ok = True
    W = world
    def chk(name, cond, detail=""):
        nonlocal ok
        check(name, cond, detail)
        ok &= bool(cond)

    # --- Silph Co. (ka6_saffron_city, ka6_silph_doors, ka6_silph_elevator, ke2e_7) ---------------------------------
    fuji = story_at("saffron_open")
    chk("ka6_saffron_city: with Mr. Fuji rescued the guard sleeps beside the door and Silph Co. is reached",
        W.by_name["SilphCo_1F"].id in search(W, fuji).maps_reached())
    no_fuji = story_at("saffron_open")
    no_fuji.flags.discard("FLAG_KANTO_RESCUED_MR_FUJI")
    r = search(W, no_fuji)
    chk("ka6_saffron_city: ... and Silph Co. is not reached at all without the rescue", W.by_name["SilphCo_1F"].id not in r.maps_reached())
    chk("ka6_saffron_city: the guard stands at (33,31) before the rescue and at (34,31) after",
        (33, 31) in r.objects[W.by_name["SaffronCity"].id] and (33, 31) not in search(W, fuji).objects[W.by_name["SaffronCity"].id]
        and (34, 31) in search(W, fuji).objects[W.by_name["SaffronCity"].id])
    closed = search(W, fuji, pin=["silph_card_doors"])
    opened = search(W, fuji)
    t2 = closed.col_over
    chk("ka6_silph_doors: 2F door 1 is the barrier at (5..6,8..9), 3F door 1 the vertical one at (9..10,11..13), solid while shut",
        all(t2.get((W.by_name["SilphCo_2F"].id, x, y)) == 1 for x, y in ((5, 8), (6, 8), (5, 9), (6, 9)))
        and all(t2.get((W.by_name["SilphCo_3F"].id, x, y)) == 1 for x in (9, 10) for y in (11, 12, 13)))
    chk("ka6_silph_doors: open once the key is in the bag (no barrier tile left)",
        not any(k[0] == W.by_name["SilphCo_2F"].id for k in opened.col_over) and "silph_card_doors" in opened.open_doors)
    chk("ke2e_7: the CARD KEY on 5F (22,21) is reached with every card-key door still shut",
        {(21, 21), (23, 21)} & closed.tiles("SilphCo_5F") != set())
    chk("ke2e_7: with the doors shut the boardroom door on 11F (9,10) and the 7F west room (1,7) are not reached",
        (9, 10) not in closed.tiles("SilphCo_11F") and (1, 7) not in closed.tiles("SilphCo_7F"))
    chk("ke2e_7: with the key they are", (9, 10) in opened.tiles("SilphCo_11F") and (1, 7) in opened.tiles("SilphCo_7F"))
    el = {(W.maps[st[0]].name, st[1], st[2]) for st, (_, note) in opened.parent.items() if "elevator" in note}
    chk("ka6_silph_elevator: the panel offers 11 floors (11F..1F) and lands on 11F's doors at (13,3)",
        len(ELEVATOR_FLOORS["SilphCo_Elevator"]) == 11 and ("SilphCo_11F", 13, 3) in el)
    chk("ka4_celadon_elevator: the Celadon Dept. Store panel offers 5 floors", len(ELEVATOR_FLOORS["CeladonCity_DepartmentStore_Elevator"]) == 5)

    # --- Saffron Gym (ka6_sabrina, ke2e_7): nine rooms joined by pads ------------------------------------------------
    gym = W.by_name["SaffronCity_Gym"]
    chk("ke2e_7: walking alone does not join the entrance room to Sabrina's room (the pads do)",
        (14, 12) not in flood(gym, (14, 22)))
    chk("ke2e_7: the pad at (18,20) sets the player down on (28,23), then (20,20)->(28,4), (20,7)->(0,4), (0,7)->(18,15)",
        all(gym.warp_dest[gym.warp_at[(a, b)]][1:] == (c, d) for a, b, c, d in ((18, 20, 28, 23), (20, 20, 28, 4), (20, 7, 0, 4), (0, 7, 18, 15))))
    chk("ka6_sabrina: the square below Sabrina, (14,12), is reached through the pads",
        (14, 12) in search(W, story_at("silph")).tiles("SaffronCity_Gym"))

    # --- Rocket Hideout (ka4_hideout, ka4_hideout_walk, ke2e_5) -------------------------------------------------
    st = story_at("surge")                                  # the hideout is open (poster) but not cleared
    full = search(W, st)
    chk("ke2e_5: B1F's lift side (24,26) is cut off from the stairs side by the barrier until the grunt at (21,27) is beaten",
        (24, 26) not in local(W, st, "RocketHideout_B1F", (12, 3)) and (24, 26) in local(W, story_at("hideout_tea"), "RocketHideout_B1F", (12, 3)))
    chk("ke2e_5: B4F's Giovanni side (19,5) is not reached without the LIFT KEY (the lift only returns to the floor it was entered from)",
        (19, 5) not in search(W, st, pin=["hideout_lift"]).tiles("RocketHideout_B4F") and (19, 5) in full.tiles("RocketHideout_B4F"))
    chk("ke2e_5: ... and not past the door grunts' barrier (17..18,12..13) either",
        (19, 5) not in search(W, st, pin=["hideout_b4f_barrier"]).tiles("RocketHideout_B4F"))
    chk("ke2e_5: the grunt carrying the LIFT KEY (4,2) and the key (3,2) are on the stairs side of B4F",
        {(4, 3), (3, 3)} & full.tiles("RocketHideout_B4F") != set() and {"hideout_lift"} <= full.open_doors)
    chk("ka4_game_corner: the hideout is not reached before the poster is pressed, and is after",
        W.by_name["RocketHideout_B1F"].id not in search(W, st, pin=["celadon_poster"]).maps_reached()
        and W.by_name["RocketHideout_B1F"].id in full.maps_reached())

    # --- Cinnabar Island and Gym (ka7_gym_lock, ka7_gym_quiz, ke2e_8) --------------------------------------------------
    sk = story_at("secret_key")
    g_all = search(W, sk)
    chk("ka7_gym_lock: the gym door (20,5) is a wall until the SECRET KEY is taken",
        W.by_name["CinnabarIsland_Gym"].id not in search(W, story_at("sabrina"), pin=["cinnabar_gym_lock"]).maps_reached()
        and W.by_name["CinnabarIsland_Gym"].id in g_all.maps_reached())
    chk("ka7_gym_quiz: door 1 is closed in the map file and opens to walkable floor (door 4's barrier stays solid)",
        W.by_name["CinnabarIsland_Gym"].col[9 * 30 + 26] != 0 and DOOR["cinnabar_gym_quiz1"].opened[("CinnabarIsland_Gym", 27, 10)] == 0
        and DOOR["cinnabar_gym_quiz4"].opened[("CinnabarIsland_Gym", 11, 21)] == 1)
    chk("ka7_gym_quiz: Blaine's square (5,5) is reached once every door has opened ...", (5, 5) in g_all.tiles("CinnabarIsland_Gym"))
    chk("ka7_gym_quiz: ... but not with door 6 shut, and with door 1 shut only the entrance room is reached",
        (5, 5) not in search(W, sk, pin=["cinnabar_gym_quiz6"]).tiles("CinnabarIsland_Gym")
        and len(search(W, sk, pin=["cinnabar_gym_quiz1"]).tiles("CinnabarIsland_Gym")) < 100)

    # --- Pokemon Mansion (ka7_mansion, ke2e_8) -------------------------------------------------------------------
    f1, f1on = W.by_name["PokemonMansion_1F"], W.maps[W.by_name["PokemonMansion_1F"].id + "#on"]
    chk("ka7_mansion: 1F's barrier at (22,10) is shut and (31,18) open with the switch off; the other way round with it on",
        f1.col[10 * f1.w + 22] != 0 and f1.col[18 * f1.w + 31] == 0 and f1on.col[10 * f1.w + 22] == 0 and f1on.col[18 * f1.w + 31] != 0)
    b1 = W.by_name["PokemonMansion_B1F"]
    off = local(W, sk, "PokemonMansion_B1F", (34, 28))
    on = local(W, sk, "PokemonMansion_B1F", (34, 28), "#on")
    key_nbrs = {(5, 8), (4, 7), (6, 7), (5, 6)}
    chk("ke2e_8: from B1F's stairs with the switch off both statues, (24,28) and (27,6), are reached but not the key room",
        {(24, 28), (24, 30)} & off != set() and {(27, 6), (26, 5)} & off != set() and not key_nbrs & off)
    chk("ke2e_8: with it on the north statue's square is cut off (the east passage north is shut)",
        not {(27, 6), (27, 4), (26, 5), (28, 5)} & on)
    chk("ke2e_8: from the north statue with the switch on, the SECRET KEY (5,7) is reached",
        key_nbrs & local(W, sk, "PokemonMansion_B1F", (27, 6), "#on") != set())
    froz = search(W, story_at("silph"), freeze=True)
    chk("ke2e_8: with the switch frozen off, the key room is never reached; with the statues working it is",
        not key_nbrs & froz.tiles("PokemonMansion_B1F") and key_nbrs & search(W, story_at("silph")).tiles("PokemonMansion_B1F") != set())

    # --- Seafoam Islands (ka7_seafoam, ka7_sea_blockade, ksea_*) -------------------------------------------------
    sf = story_at("koga")                                     # Strength and its badge
    b3 = lambda sfx, xy=(12, 10): local(W, sf, "SeafoamIslands_B3F", xy, sfx)
    chk("ksea_crossing: B3F's south-east chamber (29,15) and its ladder (31,16) are cut off from the west side while the current runs ...",
        (29, 15) not in b3("") and (30, 16) not in b3(""))
    chk("ksea_crossing: ... and joined to it by still water once the boulders dam it (the stopped layout)", (29, 15) in b3("#stopped"))
    b4 = lambda sfx: local(W, sf, "SeafoamIslands_B4F", (15, 10), sfx)
    chk("ksea_crossing: B4F's landing pocket (8,17) is cut off from the stairs (15,9) while the current runs, joined once it is stopped",
        (8, 17) not in b4("") and (8, 17) in b4("#stopped"))
    b2 = W.by_name["SeafoamIslands_B2F"]
    holes = [(wp["x"], wp["y"]) for wp, d in zip(b2.warps, b2.warp_dest) if d[0] == W.by_name["SeafoamIslands_B3F"].id and d[1:] in ((23, 9), (24, 9))]
    sfs = Search(W, sf)
    sfs.abil = abilities_of(sf)
    res = sfs.warp_result(b2, holes[0][0], holes[0][1], "") if holes else []
    chk("ksea_b3f: B2F's holes at (23,9)/(24,9) drop onto the current: carried to B4F (27,21), or with the dam in (Strength) left on B3F",
        len(holes) == 2 and {(W.maps[r[0][0]].name, r[0][1], r[0][2]) for r in res} == {("SeafoamIslands_B4F", 27, 21), ("SeafoamIslands_B3F", 23, 9)},
        f"{holes} {res}")
    weak = Search(W, story_at("snorlax"))
    weak.abil = abilities_of(weak.story)
    chk("ksea_b3f: ... and without Strength only the ride",
        [(W.maps[r[0][0]].name, r[0][1], r[0][2]) for r in weak.warp_result(b2, holes[0][0], holes[0][1], "")] == [("SeafoamIslands_B4F", 27, 21)])
    chk("ka7_seafoam: Route 20's two doors lead into 1F and the cave joins them (east door (32,20) to west door (6,20))",
        (6, 20) in search(W, story_at("silph"), start=("SeafoamIslands_1F", 32, 20)).tiles("SeafoamIslands_1F"))
    chk("ka7_sea_blockade: Route 19's line y=12 is closed: nothing reaches Route 20, or Route 19 below the line, before Giovanni; both after",
        W.by_name["Route20"].id not in search(W, story_at("koga")).maps_reached()
        and not {t for t in search(W, story_at("koga")).tiles("Route19") if t[1] >= 13}
        and W.by_name["Route20"].id in search(W, story_at("silph")).maps_reached())
    occ = search(W, story_at("koga")).objects[W.by_name["Route19"].id]
    chk("ka7_sea_blockade: objects at (7,12), (8,12), (9..12,12), (14,12), (15,12), (16,12)",
        all((x, 12) in occ for x in (7, 8, 9, 10, 11, 12, 14, 15, 16)))

    # --- spinner floors (kspin_hideout, ke2e_5): item balls stop slides until taken ------------------------------------
    from check_kanto_spinners import SpinMap
    sm = SpinMap("RocketHideout_B2F", W.dirs, list(W.layouts.values()), {})
    smt = SpinMap("RocketHideout_B2F", W.dirs, list(W.layouts.values()), {}, balls_taken=True)
    chk("ke2e_5: the Moon Stone ball at (2,5) blocks the step down from (2,4) until it is taken, then the slide runs on to (2,8)",
        sm.move((2, 4), "D") is None and smt.move((2, 4), "D") == ((2, 5), "free") and smt.move((2, 7), "D") == ((2, 8), "free"))

    # --- Rock Tunnel: Flash is not a gate ------------------------------------------------------------------------------
    nof = story_at("surge")
    nof.hms.discard("FLASH")
    chk("Rock Tunnel needs no Flash (the cave flag only darkens the map: src/fldeff_flash.c): reached at surge without it",
        W.by_name["RockTunnel_B1F"].id in search(W, nof).maps_reached())
    return ok


SPIN_ROUTES = [
    ("B2F", "RocketHideout_B2F", (27, 2), "DDDDLLULLULLULU",
     "D:27,3 D:27,4 D:27,5 D:27,6 L:26,6 L:25,6 U:25,5 L:24,5 L:23,5 U:23,4 L:22,4 L:21,4 U:21,3 L:20,3 U:20,2"),
    ("B3F", "RocketHideout_B3F", (18, 3),
     "DLLLLLLDDDLLLLLLDLDLDDLLDDDLLLDDRRLLDDDDDRRRRRUUUUURRRRRURU",
     "D:18,4 L:17,4 L:16,4 L:15,4 L:14,4 L:13,4 L:12,4 D:12,5 D:12,6 D:12,7 L:11,7 L:10,7 L:9,7 L:8,7 L:7,7 L:6,7 D:6,8 L:5,8 D:5,9 L:2,9 D:2,10 D:6,11 L:5,11 L:4,11 D:4,12 D:4,13 D:4,14 L:3,14 L:2,14 L:1,14 D:1,15 D:1,16 R:2,16 R:7,20 L:6,20 L:5,20 D:5,21 D:5,22 D:5,23 D:5,24 D:5,25 R:6,25 R:7,25 R:8,25 R:9,25 R:10,25 U:10,24 U:10,23 U:10,22 U:10,21 U:10,20 R:11,20 R:12,20 R:13,20 R:14,20 R:15,20 U:15,19 R:16,19 U:16,18"),
]


# --------------------------------------------------------------------------------------------
# Trapped tiles: reachable, but with no way back to a safe tile
# --------------------------------------------------------------------------------------------
def find_trapped(world, s, safe_tiles, safe_maps=()):
    """Enter-but-never-leave sets in a finished search `s`.

    A state (map, x, y, elevation) is SAFE when the player can get from it to a safe tile (any state on a tile in
    `safe_tiles`, a set of (map id, x, y), or any tile of a map in `safe_maps`, a set of map ids: the Pokemon Centers) or off the edge of the model (an EXIT: another region, taken as safe because
    the way out is the way back). It is the reverse reachability of those over every move the search knows, using the
    doors and tile changes the search ended with (a door once open stays open). Taken out of the move graph:
    the Seafoam dam flip, which is made by pushing boulders somewhere else and so is not available from inside a pocket
    (the search offers it from any tile of the floor, an over-approximation that would hide every Seafoam trap).
    Run-time variants of a floor (the Mansion's statue switch, the dam's stopped layout) are separate states.
    Not modelled as ways out (they free the player in game): Fly, Teleport, Dig, Escape Rope, whiting out.
    Returns [{states, tiles: {map name: set((x,y))}, entries: [(from state, to state, note)]}] sorted by size.
    """
    fwd, rev, safe = {}, {}, set()
    safe_back = []
    for st in s.parent:
        m = world.maps[st[0]]
        fwd[st] = []
        if (st[0], st[1], st[2]) in safe_tiles or (bid(st[0]), st[1], st[2]) in safe_tiles or bid(st[0]) in safe_maps:
            safe.add(st)
        for ns, note in s.moves_from(st):
            if ns[0] == "EXIT":
                safe.add(st)
                continue
            if note == "switch" and m.toggle and m.toggle[0] == "dam":
                continue
            fwd[st].append((ns, note))
            rev.setdefault(ns, []).append(st)
            # A boulder is not moved in the model, so passing one would look one-way; in game it can be pushed back or
            # reset by leaving the map. Count the way back too (hides real boulder traps: FireRed's own, if any).
            if ns in s.parent and any(o.kind == "boulder" for q in (st, ns) for o in s.objects[q[0]].get((q[1], q[2]), ())):
                safe_back.append((ns, st))
    for a, b in safe_back:
        rev.setdefault(b, []).append(a)
    seen, dq = set(safe), deque(safe)
    while dq:
        st = dq.popleft()
        for p in rev.get(st, ()):
            if p not in seen:
                seen.add(p)
                dq.append(p)
    trapped = [st for st in s.parent if st not in seen]
    tset = set(trapped)
    comps, done = [], set()
    for st in trapped:
        if st in done:
            continue
        comp, dq = {st}, deque([st])
        done.add(st)
        while dq:
            c = dq.popleft()
            for n in [x for x, _ in fwd[c]] + rev.get(c, []):
                if n in tset and n not in done:
                    done.add(n)
                    comp.add(n)
                    dq.append(n)
        tiles = {}
        for c in comp:
            tiles.setdefault(world.maps[c[0]].name + world.maps[c[0]].suffix, set()).add((c[1], c[2]))
        entries = [(p, c, note) for c in comp for p in rev.get(c, ()) if p not in comp for (n2, note) in fwd[p] if n2 == c]
        comps.append({"states": comp, "tiles": tiles, "entries": entries})
    comps.sort(key=lambda c: -len(c["states"]))
    return comps


def fmt_tileset(tiles, n=40):
    """Compact rows: 'y=18: x 25-26'."""
    rows = {}
    for x, y in tiles:
        rows.setdefault(y, []).append(x)
    out = []
    for y in sorted(rows):
        xs, runs = sorted(rows[y]), []
        for x in xs:
            if runs and x == runs[-1][1] + 1:
                runs[-1][1] = x
            else:
                runs.append([x, x])
        out.append(f"y={y}: " + ",".join(f"{a}" if a == b else f"{a}-{b}" for a, b in runs))
    return "; ".join(out[:n]) + (f"; +{len(out) - n} rows" if len(out) > n else "")


def report_trapped(world, s, comps, label, out):
    if not comps:
        out.append(f"  {label}: none")
        return
    for c in comps:
        out.append(f"  {label}: {len(c['states'])} states")
        for mn, ts in sorted(c["tiles"].items()):
            out.append(f"    {mn}: {len(ts)} tiles  {fmt_tileset(ts)}")
        seen_e = set()
        for p, q, note in sorted(c["entries"], key=lambda e: (e[1][0], e[1][1], e[1][2])):
            key = (p[0], q[0], note)
            if key in seen_e:
                continue
            seen_e.add(key)
            out.append(f"    way in: {world.maps[p[0]].name}{world.maps[p[0]].suffix} ({p[1]},{p[2]}) -> "
                       f"{world.maps[q[0]].name}{world.maps[q[0]].suffix} ({q[1]},{q[2]}) [{note or 'step'}]")
            if len(seen_e) >= 4:
                break
        p, q, note = min(c["entries"], key=lambda e: len(s.path(e[1])), default=(None, None, None)) if c["entries"] else (None,) * 3
        if q is not None:
            out.append("    path: " + " | ".join(describe_path(world, s, q)))


def cmd_trapped(world, args):
    """For each story state and both HM modes, every reachable tile with no way back to a safe tile (see find_trapped).
    Safe, by default: the Pallet shore tile or the sea link's landing tile (where the player arrives), any tile of a
    Pokemon Center's 1F (whiting out sends the player to one, and it is somewhere to heal and plan), or leaving Kanto.
    --strict drops the Centers: then only a way back to where the player arrived counts."""
    names = [args.state] if args.state else STATE_NAMES
    safe = {(world.by_name[START[0]].id, START[1], START[2]), (world.by_name[START_SEA[0]].id, START_SEA[1], START_SEA[2])}
    centers = set() if args.strict else {m.id for m in world.maps.values() if m.name.endswith("PokemonCenter_1F")}
    out, summary = [], {}
    for name in names:
        for fr in (False, True):
            s = run_state(world, name, fr)
            comps = find_trapped(world, s, safe, centers)
            mode = "FireRed HMs" if fr else "this game's HMs"
            out.append(f"{name} ({mode}): {len(s.parent)} states reached, {len(comps)} trapped set(s)")
            report_trapped(world, s, comps, "set", out)
            for c in comps:
                for mn, ts in c["tiles"].items():
                    summary.setdefault(mn, {}).setdefault(name, set()).add(fr)
    out.append("")
    out.append("Summary (first state each trapped map appears in, and which HM modes):")
    for mn, d in sorted(summary.items()):
        first = min(d, key=idx)
        modes = {fr for v in d.values() for fr in v}
        out.append(f"  {mn}: from {first} ({'both modes' if len(modes) == 2 else 'FireRed HMs only' if modes == {True} else 'this-game HMs only'})")
    print("\n".join(out))
    return 0


KNOWN_TRAPS = set()


def self_check_trapped(world, check):
    """--trapped: nothing is trapped anywhere in Kanto, from the point the player has Cut, Surf and Rock Smash (the HMs
    this game hands over on arrival). FireRed's Seafoam B3F current pocket (25..26,18..22), proved by the in-game tests
    that are now ksea_b3f_current_east/west, is gone: the current carries the player down to B4F (CURRENT_END_TILES)."""
    safe = {(world.by_name[START[0]].id, START[1], START[2]), (world.by_name[START_SEA[0]].id, START_SEA[1], START_SEA[2])}
    centers = {m.id for m in world.maps.values() if m.name.endswith("PokemonCenter_1F")}
    ok = True

    def chk(name, cond, detail=""):
        nonlocal ok
        check(name, cond, detail)
        ok &= bool(cond)
    for fr in (False, True):
        mode = "FireRed HMs" if fr else "this game's HMs"
        for name in ("brock", "surge", "koga", "card_key", "silph", "blaine", "sevii_trip", "indigo", "ruby", "sevii_late"):
            s = run_state(world, name, fr)
            got = find_trapped(world, s, safe, centers)
            bad = [c for c in got if not set(c["tiles"]) <= KNOWN_TRAPS]
            chk(f"trapped ({mode}, {name}): no enter-but-never-leave tiles but the known ones", not bad,
                f"{sum(len(c['states']) for c in bad)} states {sorted(m for c in bad for m in c['tiles'])}")
    return ok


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
    ap.add_argument("--trapped", action="store_true", help="list enter-but-never-leave tile sets (with --state for one)")
    ap.add_argument("--strict", action="store_true", help="with --trapped: safe is only the start tiles and leaving Kanto, not a Pokemon Center")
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
    if args.trapped:
        return cmd_trapped(world, args)
    if args.reach:
        return cmd_reach(world, args)
    out, an = cmd_report(world, args)
    print("\n".join(out))
    return 0


if __name__ == "__main__":
    sys.exit(main())

