#!/usr/bin/env python3
"""Which Johto maps can the player reach with a given set of field moves? (terrain and objects only)

A cut-down use of check_kanto_gates.py's search over Johto's maps. It reads every Johto map's
collision, elevation, ledges (Crystal's one-sided walls are MB_IMPASSABLE_*, its hops are real
MB_JUMP_* ledges), water, warps, connections and objects (an object stands in its tile unless its
hide flag is set; the only flags set are the new-game ones in data/scripts/ditto_johto_events.inc,
plus any --flag), and nothing else. Two Johto engine rules are added to the shared search
(JohtoSearch): a warp that ends on a door tile walks the player one step south (the game never
leaves them on the door), and a whirlpool is a wall unless the WHIRLPOOL ability is given.

It does NOT model: any Crystal roadblock that is a coordinate trigger or a script (none are
modelled by default; --states adds the ones that gate progress); Fly, Teleport, Dig; Ice Path's sliding (ice is walked on, which over-approximates
the reach); NPC movement (wandering objects are ignored) or trainer sight; the Ice Path rocks'
and boulders' pushing beyond Kanto's rules; cut trees growing back (a tree is passable in both
directions once the player has Cut); Headbutt trees (walls); warps that Crystal's Kanto links turn
back onto themselves (modelled as a warp to the same tile). So "reachable" means "no wall, water,
tree, rock or standing NPC stops the player"; a gate Crystal builds from a trigger looks open to
it, a gate built from a standing object shows as closed, and the one-way things (ledges, cliff
edges, the arrival rule) are the ones that have fooled it, so every "does not hold" needs a walk
(tools/ditto/test/tests/jbypass_*.lua).

Usage:
  python3 tools/ditto/check_johto_reach.py --self-check                     # reproduces what the in-game tests prove (all must pass)
  python3 tools/ditto/check_johto_reach.py --states                         # story states with the scripted gates: gates, traps, the way back to Kanto
  python3 tools/ditto/check_johto_reach.py --table                          # maps reached per set of field moves, from New Bark and Route 26
  python3 tools/ditto/check_johto_reach.py                                  # from New Bark, no field moves
  python3 tools/ditto/check_johto_reach.py --with CUT,SURF,ROCK_SMASH,STRENGTH,FLASH,WATERFALL
  python3 tools/ditto/check_johto_reach.py --with ... --unreached           # maps NOT reached, with the object or hole in the way
  python3 tools/ditto/check_johto_reach.py --with ... --reach AzaleaTown    # a path to one map
  python3 tools/ditto/check_johto_reach.py --minimal EcruteakCity BlackthornCity   # smallest field-move sets that reach them
  --start MAP,x,y   where the player starts (default NewBarkTown,12,10)
  --arrive          the start tile is a warp's destination (e.g. --start Route26,7,5 --arrive, the League gate's south
                    door): apply the arrival rule, so a door tile puts the player one step south of it
  --flag FLAG       an extra flag treated as set (repeatable). Nothing is assumed: only the new-game hide flags are set.
                    E.g. FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO shows what lies beyond Sudowoodo, FLAG_DITTO_JOHTO_GATE_OPEN
                    the League gate guard gone, FLAG_SYS_GAME_CLEAR the Mt. Silver guard gone
  --old-arrival     the Kanto rule (the player stays ON a door tile): reproduces the error this tool used to make
  --trapped         enter-but-never-leave sets (see check_kanto_gates.find_trapped), for the start and field moves given;
                    safe = the start tile, any Pokemon Center 1F, or leaving Johto (--strict: the start tile and leaving only).
                    Terrain and objects only, so every finding needs a model-gap check (a script or trigger the model lacks)

Field moves are the names check_kanto_gates.py uses (CUT, SURF, ROCK_SMASH, STRENGTH, FLASH,
WATERFALL, ROCK_CLIMB) plus WHIRLPOOL (HM09, Johto badge 7). Badges are not modelled, only the move.
"""
import argparse
import itertools
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_kanto_gates as C  # noqa: E402

REPO = C.REPO
HMS = ["CUT", "SURF", "ROCK_SMASH", "STRENGTH", "FLASH", "WATERFALL"]
# Arrival field moves (what the player holds at the League gate; Fly and Dig are not modelled).
ARRIVAL = ["CUT", "SURF", "ROCK_SMASH", "STRENGTH", "FLASH", "WATERFALL"]
# Moves a Johto badge adds, in the order the story hands them out (include/constants/ditto_field_moves.h).
ADDED = [("WHIRLPOOL", "Johto badge 7 + HM09"), ("ROCK_CLIMB", "Johto badge 8 + HM10")]
WALKS_OUT = None   # filled in by build(): the behaviours a warp arrival walks the player off (see JohtoSearch.landing)


class JohtoWorld(C.World):
    def __init__(self):
        groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
        names = [m for k, v in groups.items() if k.startswith("gMapGroup_Johto") for m in v]
        self.layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"]}
        self.dirs = C.render_map.tileset_dirs()
        self.attr_cache = {}
        self.maps, self.by_name = {}, {}
        for n in names:
            m = self.load(n)
            self.maps[m.id] = m
            self.by_name[n] = m
        self.rock_climb = self.load_rock_climb()
        self.groups, self.lift_entry = {}, {}   # Kanto's run-time floor variants and keyed lifts: none in Johto
        for m in self.maps.values():
            self.link(m)


class JohtoSearch(C.Search):
    """check_kanto_gates.Search with the two Johto engine rules it lacks.

    1. Arrival. The game does not leave the player on a door tile: SetUpWarpExitTask
       (src/field_screen_effect.c) sees MB_ANIMATED_DOOR or MB_NON_ANIMATED_DOOR under the player
       and walks them one step south (the adjusted arrival direction is DIR_SOUTH, overworld.c
       GetAdjustedInitialDirection). Johto's cave mouths, building doors and gate doors are all
       MB_NON_ANIMATED_DOOR (211 warp tiles), so a player leaving a cave stands one tile south of the
       door, and the door tile itself (a step warp) is behind them. The Kanto search puts the player
       ON the tile, which lets them walk away from a door in any direction, including through
       whatever is north, east or west of it. Every other arrival (arrow warps, ladders, holes,
       warp panels) leaves the player on the tile, as modelled. (Kanto keeps the old rule: its
       results are tied to tests by check_kanto_gates --self-check and must not move.)
    2. Whirlpools. A whirlpool tile is a wall (MB_WHIRLPOOL, collision 1) until HM09 Whirlpool
       clears it to plain water, so with the WHIRLPOOL ability it is ordinary water.
    """
    walkout = True

    def landing_at(self, mapname, x, y):
        dm = self.w.by_name[mapname]
        e = dm.elev[y * dm.w + x]
        return (dm.id, x, y, e, e)

    def moves_from(self, st):
        yield from super().moves_from(st)
        if self.confine is None:
            yield from ship_moves(self, self.w.maps[st[0]], st[1], st[2])
            yield from tower_moves(self, self.w.maps[st[0]], st[1], st[2])

    def col_at(self, m, x, y):
        if "WHIRLPOOL" in getattr(self, "abil", ()) and m.beh[y * m.w + x] == C.MB["MB_WHIRLPOOL"]:
            return 0
        return super().col_at(m, x, y)

    def landing(self, dmap, wx, wy):
        st = super().landing(dmap, wx, wy)
        if not self.walkout or dmap.beh[wy * dmap.w + wx] not in WALKS_OUT or wy + 1 >= dmap.h:
            return st
        # the walk is a held movement (ObjectEventSetHeldMovement), which does no collision check: the
        # player ends on the tile south of the door even if a wall or an object is there
        mid, x, y, e, p = st
        i, j = y * dmap.w + x, (y + 1) * dmap.w + x
        te = dmap.elev[j]
        if not (te == C.ELEV_MULTI or dmap.elev[i] == C.ELEV_MULTI):
            e = te
            if te not in (C.ELEV_ANY, C.ELEV_MULTI):
                p = te
        return (mid, x, y + 1, e, p)


# The Fast Ship (data/maps/OlivinePort, FastShip1F, VermilionCity scripts): sails once the HOENN LEAGUE
# is beaten. Script edges: beside Olivine Port's quay sailor -> aboard; beside the ship's door sailor ->
# Olivine Port's quay, or Vermilion (an exit to Kanto). Days and the voyage's own story are not modelled.
SHIP_FLAG = "FLAG_SYS_GAME_CLEAR"
SHIP_ABOARD = ("FastShip1F", 25, 3)
SHIP_QUAY = ("OlivinePort", 7, 22)
# OlivinePort_OnTransition swaps the port's people once the league is beaten
PORT_BEFORE = "FLAG_JOHTO_HIDE_OLIVINE_PORT_SPRITES_BEFORE_HALL_OF_FAME"
PORT_AFTER = "FLAG_JOHTO_HIDE_OLIVINE_PORT_SPRITES_AFTER_HALL_OF_FAME"


# Johto's Battle Tower (data/maps/BattleTower1F, BattleTowerOutside): closed until the HOENN LEAGUE is
# beaten; then the receptionist rides the player to the BATTLE FRONTIER's tower (an exit to Hoenn).
def tower_moves(s, m, x, y):
    if m.name != "BattleTower1F" or not s.story.flag(SHIP_FLAG):
        return
    sx, sy = C.sailor_xy("BattleTower1F", "BattleTower1F_ReceptionistScript")
    if (x, y) == (sx, sy + 1):
        yield ("EXIT", "MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY"), "battle tower elevator"


def story_flags(flags):
    out = hide_flags() | set(flags)
    if SHIP_FLAG in out:
        out = (out | {PORT_BEFORE}) - {PORT_AFTER}
    return out


def ship_moves(s, m, x, y):
    if not s.story.flag(SHIP_FLAG):
        return
    for mapname, script, dests in (("OlivinePort", "_SailorAfterHOFScript", [SHIP_ABOARD]),
                                   ("FastShip1F", "_Sailor1Script", [SHIP_QUAY, "MAP_VERMILION_CITY"])):
        if m.name != mapname:
            continue
        sx, sy = C.sailor_xy(mapname, script)
        if abs(x - sx) + abs(y - sy) != 1:
            continue
        for d in dests:
            if isinstance(d, str):
                yield ("EXIT", d), "fast ship"
            else:
                yield s.landing_at(*d), "fast ship"


# --------------------------------------------------------------------------------------------
# The hand-scripted gates (--states): coordinate triggers and map scripts that turn the player back,
# and the story states in the order docs/ditto/johto_scripting.md gives them. Gates made of standing
# objects need no rule: a state sets their hide flags.
# --------------------------------------------------------------------------------------------
def coord_tiles(mapname, script):
    ev = json.loads((REPO / "data/maps" / mapname / "map.json").read_text())
    return [(mapname, c["x"], c["y"]) for c in ev["coord_events"] if c.get("script", "").endswith(script)]


def johto_rules():
    def unless(flag):
        return lambda s: not s.flag(flag)
    return [
        C.R("route32_egg", "Route 32 (18,8): the cooltrainer walks the player back until the Togepi Egg is fetched.",
            "Route32 scripts (CooltrainerMStopsYouScene)", unless("FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG"),
            block=coord_tiles("Route32", "CooltrainerMStopsYouScene"), targets=["UnionCave1F", "AzaleaTown"]),
        C.R("ecruteak_gym", "Ecruteak Gym: the old man throws the player out until the beasts are released.",
            "EcruteakGym scripts (ForcedToLeave)", unless("FLAG_JOHTO_STORY_BEASTS_RELEASED"),
            block=[("EcruteakCity", 6, 27)], targets=["EcruteakGym"]),
        C.R("mahogany_candy", "Mahogany Town (19,9): the candy seller stops the way east until the Radio Tower is cleared.",
            "MahoganyTown scripts (TryARageCandyBarScript)", unless("FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED"),
            block=coord_tiles("MahoganyTown", "TryARageCandyBarScript"), targets=["Route44", "IcePath1F", "BlackthornCity"]),
        # object gates, named so the table reports them
        C.R("route30_battle", "Route 30: Joey's battle and the hiker at (9,6) until Elm has the Egg.",
            "Route30 map.json objects", unless("FLAG_JOHTO_HIDE_ROUTE_30_BATTLE"), targets=["Route31", "VioletCity"]),
        C.R("ilex_woodcutter", "Ilex Forest (8,26): the woodcutter until the Farfetch'd is herded home.",
            "IlexForest map.json object", unless("FLAG_JOHTO_A2_HERDED_FARFETCHD"), targets=["Route34"]),
        C.R("sudowoodo", "Route 36 (35,9): Sudowoodo until watered.", "Route36 map.json object",
            unless("FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO"), targets=["Route37", "EcruteakCity"]),
        C.R("mahogany_gym", "Mahogany Town (6,14): a man blocks the gym until the Rocket base is cleared.",
            "MahoganyTown map.json object", unless("FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM"),
            targets=["MahoganyGym"]),
        C.R("blackthorn_gym", "Blackthorn City (18,12): a man blocks the gym until the Radio Tower is cleared.",
            "BlackthornCity map.json object", unless("FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED"), targets=["BlackthornGym1F"]),
        C.R("dragons_den", "Blackthorn City (20,2): a man blocks the Dragon's Den until Clair is beaten.",
            "BlackthornCity map.json object", unless("FLAG_JOHTO_A8_BEAT_CLAIR"), targets=["DragonsDen1F"]),
        C.R("mt_silver", "Victory Road Gate (3,5): the guard to Route 28 until the Hoenn league is beaten.",
            "VictoryRoadGate map.json object", unless("FLAG_SYS_GAME_CLEAR"), targets=["Route28"]),
        C.R("battle_tower_doors", "Battle Tower (8,10) and (9,10): the doors are closed until the Hoenn league is beaten.",
            "BattleTowerOutside scripts (DoorsClosed)", unless("FLAG_SYS_GAME_CLEAR"),
            block=coord_tiles("BattleTowerOutside", "DoorsClosed"), targets=["BattleTower1F"]),
        C.R("league_gate", "Victory Road Gate (10,11): the guard to Route 26 needs seven Kanto badges and HM07 Waterfall in the bag.",
            "VictoryRoadGate map.json object", unless("FLAG_DITTO_JOHTO_GATE_OPEN"), targets=["Route26"]),
    ]


# (name, abilities added, flags set (cumulative))
JOHTO_STATES = [
    ("arrival", [], ["FLAG_DITTO_JOHTO_GATE_OPEN"]),
    ("falkner", [], ["FLAG_JOHTO_HIDE_ROUTE_30_BATTLE", "FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG"]),
    ("bugsy", [], ["FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS", "FLAG_JOHTO_HIDE_SLOWPOKE_WELL_SLOWPOKES",
                   "FLAG_JOHTO_A2_HERDED_FARFETCHD"]),
    ("whitney", [], ["FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO"]),
    ("morty", [], ["FLAG_JOHTO_STORY_BEASTS_RELEASED", "FLAG_JOHTO_HIDE_ECRUTEAK_GYM_GRAMPS"]),
    ("chuck_jasmine", [], ["FLAG_JOHTO_STORY_AMPHY_CURED"]),
    ("pryce", ["WHIRLPOOL"], ["FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM", "FLAG_JOHTO_HIDE_ROUTE_43_GATE_ROCKETS"]),
    ("radio_tower", [], ["FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED", "FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_EAST",
                         "FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SUPER_NERD_BLOCKS_GYM"]),
    ("clair", ["ROCK_CLIMB"], ["FLAG_JOHTO_A8_BEAT_CLAIR", "FLAG_JOHTO_HIDE_BLACKTHORN_CITY_GRAMPS_BLOCKS_DRAGONS_DEN"]),
    ("hoenn_league", [], ["FLAG_SYS_GAME_CLEAR"]),
]
STATE_EXPECT = {"route32_egg": "falkner", "route30_battle": "falkner", "ilex_woodcutter": "bugsy", "sudowoodo": "whitney",
                "ecruteak_gym": "morty", "mahogany_candy": "radio_tower", "mahogany_gym": "pryce", "blackthorn_gym": "radio_tower",
                "dragons_den": "clair", "mt_silver": "hoenn_league", "league_gate": "arrival"}
NAMES = [n for n, _, _ in JOHTO_STATES]


def state_at(name, waterfall=True):
    abil = [a for a in ARRIVAL if waterfall or a != "WATERFALL"]
    flags = []
    for n, ab, fl in JOHTO_STATES:
        abil += ab
        flags += fl
        if n == name:
            return abil, flags
    raise KeyError(name)


def run_johto(w, name, waterfall=True, start=("VictoryRoadGate", 17, 7), arrive=True):
    abil, flags = state_at(name, waterfall)
    C.ROADBLOCKS[:] = johto_rules()
    try:
        return search(w, start, abil, flags, arrive=arrive)
    finally:
        C.ROADBLOCKS[:] = []


def kanto_exits(s):
    """The Kanto maps the search walks out to (none: no way back)."""
    return sorted(e for e in s.exits if isinstance(e, str) and e.startswith("MAP_"))


def stuck_states(w, s):
    """States of a search from which no key presses reach an exit to Kanto."""
    rev, safe = {}, set()
    for st in s.parent:
        for ns, note in s.moves_from(st):
            if ns[0] == "EXIT":
                if str(ns[1]).startswith("MAP_"):
                    safe.add(st)
            else:
                rev.setdefault(ns, []).append(st)
    dq = list(safe)
    while dq:
        for p in rev.get(dq.pop(), ()):
            if p not in safe:
                safe.add(p)
                dq.append(p)
    return set(s.parent) - safe


def one_ways(w, s, stuck):
    """The moves from a tile that can still get back into one that cannot, as (from, to, note)."""
    out = []
    for st in s.parent:
        if st in stuck:
            continue
        for ns, note in s.moves_from(st):
            if ns[0] != "EXIT" and ns in stuck:
                out.append((st, ns, note))
    return sorted(out, key=lambda e: len(s.path(e[0])))


def cmd_states(w):
    """Per story state: maps reached, the scripted gates, and whether Kanto can be walked back to."""
    first = {}
    for wf in (True, False):
        print(f"== arriving from the League gate, {'with' if wf else 'WITHOUT'} Waterfall ==")
        for n in NAMES:
            s = run_johto(w, n, wf)
            got = reached_names(w, s)
            print(f"  {n:14} {len(got):3} maps; walk back to Kanto: {', '.join(kanto_exits(s)) or 'NONE'}")
            if wf:
                for g in got:
                    first.setdefault(g, n)
    print("== stuck: tiles with no walking way back to Kanto, WITHOUT Waterfall ==")
    for n in ("arrival", "clair", "hoenn_league"):
        s = run_johto(w, n, False)
        stuck = stuck_states(w, s)
        maps = sorted({w.maps[t[0]].name for t in stuck})
        print(f"  {n}: {len(stuck)} of {len(s.parent)} states, on {len(maps)} maps; one-way steps into them:")
        for p, q, note in one_ways(w, s, stuck)[:6]:
            print(f"    {w.maps[p[0]].name} ({p[1]},{p[2]}) -> {w.maps[q[0]].name} ({q[1]},{q[2]}) [{note or 'step'}]")
    print("== gates (first state each target is reached, with Waterfall) ==")
    for r in johto_rules():
        want = STATE_EXPECT[r.key]
        for t in r.targets:
            f = first.get(t)
            verdict = "never" if f is None else ("BYPASS" if NAMES.index(f) < NAMES.index(want) else "holds")
            print(f"  {r.key:16} {t:16} opens {want:14} first {f or '-':14} {verdict}")
    print("== trapped sets (safe: the start, a Pokemon Center, or leaving Johto) ==")
    for wf in (True, False):
        for n in NAMES:
            s = run_johto(w, n, wf)
            root = next(t for t, (par, note) in s.parent.items() if par is None)
            centers = {m.id for m in w.maps.values() if "Pokecenter1F" in m.name}
            comps = C.find_trapped(w, s, {root[:3]}, centers)
            if comps:
                out = []
                C.report_trapped(w, s, comps, f"{n} {'with' if wf else 'no'} Waterfall", out)
                print("\n".join(out[:12]))
            else:
                print(f"  {n} {'with' if wf else 'no'} Waterfall: none")


def build():
    global WALKS_OUT
    WALKS_OUT = frozenset((C.MB["MB_ANIMATED_DOOR"], C.MB["MB_NON_ANIMATED_DOOR"]))
    C.ROADBLOCKS[:] = []   # Kanto's scripted roadblocks, doors and lifts do not apply here
    C.DOORS[:] = []
    C.FALL_TILES.clear()
    return JohtoWorld()


def hide_flags():
    text = (REPO / "data/scripts/ditto_johto_events.inc").read_text()
    return set(re.findall(r"setflag (FLAG_\w+)", text))


def search(w, start, abilities, flags=(), arrive=False, confine=None, walkout=True):
    """Reach search from `start` = (map name, x, y). arrive=True: the player has just come through a warp
    that ends on that tile, so the arrival rule applies (they may be walked off a door tile).
    Hide flags are the real new-game state only (hide_flags()); anything else comes from `flags`."""
    story = C.Story(story_flags(flags), {}, set(), set())
    s = JohtoSearch(w, story, ())
    s.walkout = walkout
    s.abil = set(abilities)
    m = w.by_name[start[0]]
    x, y = start[1], start[2]
    if arrive:
        _, x, y, _, _ = s.landing(m, x, y)
    s.run(set(abilities), (m.id, x, y), confine=(m.id if confine else None))
    return s


def reached_names(w, s):
    return {w.maps[i].name for i in s.maps_reached()}


def blockers(w, s, name):
    """Why a map is not reached: for each warp into it from a reached map, what stands there."""
    tiles = {}
    for st in s.parent:
        tiles.setdefault(st[0], set()).add((st[1], st[2]))
    out = []
    u = w.by_name[name]
    for m in w.maps.values():
        if m.id not in tiles:
            continue
        for wp in m.warps:
            if wp["dest_map"] != u.id:
                continue
            near = [(wp["x"] + dx, wp["y"] + dy) for dx, dy in ((0, 0), (0, 1), (0, -1), (1, 0), (-1, 0))]
            if any(n in tiles[m.id] for n in near):
                continue
            objs = [f"{o.gfx.replace('OBJ_EVENT_GFX_', '')} at ({o.x},{o.y}) hide flag {o.flag}" for o in m.objs
                    if abs(o.x - wp["x"]) <= 1 and abs(o.y - wp["y"]) <= 1 and o.kind != "item"]
            if not objs:
                objs = [f"{o.gfx.replace('OBJ_EVENT_GFX_', '')} at ({o.x},{o.y}) hide flag {o.flag} (2-3 tiles away)" for o in m.objs
                        if abs(o.x - wp["x"]) <= 3 and abs(o.y - wp["y"]) <= 3 and o.kind != "item" and o.flag != "0"
                        and o.flag not in hide_flags()]
            out.append(f"{m.name} warp ({wp['x']},{wp['y']}): " + ("; ".join(objs) if objs else "no object; terrain or whirlpool"))
    return out


def arrival(w, mapname, x, y):
    """Where a warp at (x, y) on `mapname` puts the player: (map name, x, y) of the destination warp tile
    (the arrival rule, JohtoSearch.landing, is applied by search(..., arrive=True))."""
    m = w.by_name[mapname]
    dm, dx, dy = m.warp_dest[m.warp_at[(x, y)]]
    return (w.maps[dm].name, dx, dy)


def stepper(w, abilities, flags=()):
    """A search object to ask single-key questions of (press); no search has been run."""
    story = C.Story(story_flags(flags), {}, set(), set())
    s = JohtoSearch(w, story, ())
    s.abil = set(abilities)
    return s


def press_from(s, mapname, x, y, d, surfing=False):
    """States one key press in direction d leads to from (x, y) on foot (or surfing)."""
    m = s.w.maps[s.w.by_name[mapname].id]
    e = C.ELEV_SURF if surfing else (m.elev[y * m.w + x] if m.elev[y * m.w + x] not in (C.ELEV_MULTI,) else C.ELEV_LAND)
    return [(w_[0], w_[1], w_[2]) for (w_, _) in s.press(m, x, y, e, e if e != C.ELEV_ANY else C.ELEV_LAND, d)]


# --------------------------------------------------------------------------------------------
# --self-check: reproduce what the in-game tests prove
# --------------------------------------------------------------------------------------------
def self_check(w):
    ok = [0, 0]

    def check(name, cond, detail=""):
        ok[0 if cond else 1] += 1
        print(("ok   " if cond else "FAIL ") + name + ("" if cond else "  " + detail))

    A = ARRIVAL

    def reach(start, abil, flags=(), arrive=False, confine=False):
        return search(w, start, abil, flags, arrive=arrive, confine=confine)

    def has(s, mapname, x, y):
        return (x, y) in s.tiles(mapname)

    def maps(s):
        return reached_names(w, s)

    # -- the arrival rule (johto_doors, jbypass_1) -------------------------------------------------
    door_trips = [("New Bark lab", "NewBarkTown", 6, 3, "ElmsLab"), ("New Bark house", "NewBarkTown", 13, 5, "PlayersHouse1F"),
                  ("Violet Gym", "VioletCity", 18, 17, "VioletGym"), ("Violet Center", "VioletCity", 31, 25, "VioletPokecenter1F"),
                  ("Azalea Gym", "AzaleaTown", 10, 15, "AzaleaGym"), ("Azalea Center", "AzaleaTown", 15, 9, "AzaleaPokecenter1F"),
                  ("Goldenrod Gym", "GoldenrodCity", 24, 7, "GoldenrodGym"), ("Goldenrod Center", "GoldenrodCity", 15, 27, "GoldenrodPokecenter1F"),
                  ("Ecruteak Gym", "EcruteakCity", 6, 27, "EcruteakGym"), ("Ecruteak Center", "EcruteakCity", 23, 27, "EcruteakPokecenter1F"),
                  ("Olivine Gym", "OlivineCity", 10, 11, "OlivineGym"), ("Olivine Center", "OlivineCity", 13, 21, "OlivinePokecenter1F"),
                  ("Cianwood Gym", "CianwoodCity", 8, 43, "CianwoodGym"), ("Cianwood Center", "CianwoodCity", 23, 43, "CianwoodPokecenter1F"),
                  ("Mahogany Gym", "MahoganyTown", 6, 13, "MahoganyGym"), ("Mahogany Center", "MahoganyTown", 15, 13, "MahoganyPokecenter1F"),
                  ("Blackthorn Gym", "BlackthornCity", 18, 11, "BlackthornGym1F"), ("Blackthorn Center", "BlackthornCity", 21, 29, "BlackthornPokecenter1F")]
    s0 = stepper(w, A)
    bad = []
    for name, town, dx, dy, inner in door_trips:
        inn = w.by_name[inner]
        back = [i for i, wp in enumerate(inn.warps) if wp["dest_map"] == w.by_name[town].id]   # (the interior leads back out)
        land = s0.landing(w.by_name[town], dx, dy)[1:3]
        if land != (dx, dy + 1) or not back:
            bad.append(f"{name}: {land}")
    check("johto_doors: leaving each of the 18 gym/Center/lab doors puts the player one tile south of the door", not bad, "; ".join(bad))
    s1 = reach(("Route46", 14, 5), A, arrive=True, confine=True)
    check("jbypass_1: arriving on Route 46's cave door (14,5) stands the player on (14,6), not on the door",
          has(s1, "Route46", 14, 6) and not has(s1, "Route46", 14, 5), str(sorted(s1.tiles("Route46"))[:3]))
    k = reach(("Route46", 14, 5), A, arrive=True)
    check("jbypass_1: stepping onto the door tile (14,5) goes back into the cave", "DarkCaveVioletEntrance" in maps(k))

    # -- jbypass_1: Route 31 -> Dark Cave (Violet side) ------------------------------------------------
    c = reach(("DarkCaveVioletEntrance", 3, 15), A, confine=True)
    n = reach(("DarkCaveVioletEntrance", 3, 15), [a for a in A if a != "ROCK_SMASH"], confine=True)
    rock = [o for o in w.by_name["DarkCaveVioletEntrance"].objs if (o.x, o.y) == (16, 14)]
    check("jbypass_1: the rock at (16,14) is a Rock Smash rock", bool(rock) and rock[0].kind == "smash")
    check("jbypass_1: without Rock Smash the cave's west half ends at the rock ((15,14) yes, (22,14) and (25,10) no)",
          has(n, "DarkCaveVioletEntrance", 15, 14) and not has(n, "DarkCaveVioletEntrance", 22, 14) and not has(n, "DarkCaveVioletEntrance", 25, 10))
    check("jbypass_1: with Rock Smash the cave reaches (22,14), (35,32) and the stairs (35,33)",
          all(has(c, "DarkCaveVioletEntrance", x, y) for x, y in ((22, 14), (35, 32), (35, 33))))
    r46 = reach(("Route46", 13, 12), A, confine=True)
    check("jbypass_1: from Route 46 (13,12) the ledge row (12..15,11) cannot be climbed: (13,11) and (13,10) not reached",
          has(r46, "Route46", 13, 12) and not has(r46, "Route46", 13, 11) and not has(r46, "Route46", 13, 10))
    pk = reach(arrival(w, "DarkCaveVioletEntrance", 17, 1), A, arrive=True, confine=True)
    pt = pk.tiles("DarkCaveBlackthornEntrance")
    check("jbypass_1: the stairs (17,1) land in a pocket of the Blackthorn-side cave: every tile x <= 5, the Route 45 stairs side (23,4) not reached",
          pt and max(x for x, _ in pt) <= 5 and (23, 4) not in pt, f"max x {max(x for x, _ in pt) if pt else None}")
    pg = reach(arrival(w, "DarkCaveVioletEntrance", 17, 1), A, arrive=True)
    check("jbypass_1: and from that pocket no map past the cave is reached except back through Violet's cave (Blackthorn City, Route 45's north not reached)",
          "BlackthornCity" not in maps(pg) and not any(y < 70 for _, y in pg.tiles("Route45")))

    # -- jbypass_6: Route 46's strip leads to a pocket of Route 45 ----------------------------------------
    p45 = reach(("Route46", 14, 5), A, arrive=True, confine=False)
    t45 = p45.tiles("Route45")
    check("jbypass_6: from the cave door's arrival (14,6) Route 46's strip reaches Route 45 at (0,78), (4,78), (0,76) and (10,86), but nothing north of row 76 and not (16,82)",
          {(0, 78), (4, 78), (0, 76), (10, 86)} <= t45 and min(y for _, y in t45) >= 76 and (16, 82) not in t45 and "BlackthornCity" not in maps(p45))

    # -- jbypass_2: Route 38 onward (Surf only) ------------------------------------------------------
    sw = reach(("Route38", 34, 9), ["SURF"])
    sn = reach(("Route38", 34, 9), [])
    check("jbypass_2: from the Route 38 gate, Surf alone reaches Route 39, Olivine, Route 40, Route 41 and Cianwood (and (10,20), (1,5))",
          {"Route39", "OlivineCity", "Route40", "Route41", "CianwoodCity"} <= maps(sw) and has(sw, "CianwoodCity", 10, 20) and has(sw, "Route41", 1, 5))
    check("jbypass_2: without Surf the walk reaches Olivine but not Route 41 or Cianwood",
          "OlivineCity" in maps(sn) and not ({"Route41", "CianwoodCity"} & maps(sn)))

    # -- jbypass_3: Azalea -> Ilex Forest -> Goldenrod --------------------------------------------------
    af = reach(("AzaleaTown", 5, 10), A)
    an = reach(("AzaleaTown", 5, 10), [a for a in A if a != "CUT"])
    forest = w.by_name["IlexForest"]
    tree = [o for o in forest.objs if (o.x, o.y) == (8, 25)]
    check("jbypass_3: the forest's cut tree at (8,25) is an object (Cut)", bool(tree) and tree[0].kind == "cut")
    check("jbypass_3: the quest NPCs at (14,31), (7,28), (5,28), (8,29), (3,24) are hidden by the new-game flags",
          all((x, y) not in af.objects[forest.id] for x, y in ((14, 31), (7, 28), (5, 28), (8, 29), (3, 24))))
    hf = reach(("AzaleaTown", 5, 10), A, ["FLAG_JOHTO_A2_HERDED_FARFETCHD"])
    blk = [o for o in forest.objs if (o.x, o.y) == (8, 26)]
    check("jbypass_3 (area 2): a woodcutter stands at (8,26) below the cut tree until the Farfetch'd is herded home", bool(blk))
    check("jbypass_3 (area 2): with Cut Azalea no longer reaches (8,24), Route 34 or Goldenrod City while the woodcutter stands",
          not has(af, "IlexForest", 8, 24) and not has(af, "Route34", 9, 1) and "GoldenrodCity" not in maps(af))
    check("jbypass_3 (area 2): with the quest flag set and Cut, Azalea reaches (8,24), Route 34 (9,1) and Goldenrod City",
          has(hf, "IlexForest", 8, 24) and has(hf, "Route34", 9, 1) and "GoldenrodCity" in maps(hf))
    check("jbypass_3: without Cut it reaches neither Goldenrod nor the forest's north half, quest or not",
          "GoldenrodCity" not in maps(an) and not has(an, "IlexForest", 8, 24))

    # -- jbypass_4: Sudowoodo --------------------------------------------------------------------------
    sudo = [o for o in w.by_name["Route36"].objs if (o.x, o.y) == (35, 9)]
    v = reach(("VioletCity", 38, 24), A)
    check("jbypass_4: Sudowoodo is a standing object at (35,9) with its hide flag clear",
          bool(sudo) and sudo[0].kind == "npc" and sudo[0].flag not in hide_flags())
    v36 = reach(("Route36", 36, 9), A, confine=True)
    check("jbypass_4: on Route 36 the Violet half reaches (36,9) and (59,8) but not (32,9) or the Route 37 exit (28,1)",
          has(v36, "Route36", 36, 9) and has(v36, "Route36", 59, 8) and not has(v36, "Route36", 32, 9) and not has(v36, "Route36", 28, 1))
    g36 = reach(("Route36", 17, 15), A, confine=True)
    check("jbypass_4: the Goldenrod half (17,15) reaches neither (28,1) nor (59,8)",
          has(g36, "Route36", 17, 15) and not has(g36, "Route36", 28, 1) and not has(g36, "Route36", 59, 8))
    check("jbypass_4: from Violet with every arrival move Ecruteak, Olivine, Mahogany and Blackthorn are not reached",
          not ({"EcruteakCity", "OlivineCity", "MahoganyTown", "BlackthornCity", "Route37"} & maps(v)))

    # -- jbypass_5: Route 30 ----------------------------------------------------------------------------
    r30 = w.by_name["Route30"]
    cg = reach(("CherrygroveCity", 30, 8), A)
    cn = reach(("CherrygroveCity", 30, 8), [a for a in A if a != "CUT"])
    cs = reach(("CherrygroveCity", 30, 8), [])
    check("jbypass_5: FLAG_JOHTO_HIDE_ROUTE_30_BATTLE is clear at new game and Joey and the Zigzagoons stand at (5,26), (5,25), (5,24)",
          "FLAG_JOHTO_HIDE_ROUTE_30_BATTLE" not in hide_flags() and all((5, y) in cg.objects[r30.id] for y in (24, 25, 26)))
    check("jbypass_5: the cut tree at (8,6) closes the eastern road's north end",
          [o.kind for o in r30.objs if (o.x, o.y) == (8, 6)] == ["cut"])
    # Route 30 is shut at new game (area 1): Joey's corridor and a blocker at (9,6) on the eastern road
    # share FLAG_JOHTO_HIDE_ROUTE_30_BATTLE, which the lab sets when Prof. Elm has the Mystery Egg.
    R30 = ["FLAG_JOHTO_HIDE_ROUTE_30_BATTLE"]
    co = reach(("CherrygroveCity", 30, 8), A, R30)
    check("jbypass_5: the Route 30 blocker (9,6) stands at new game and is gone once the flag is set",
          (9, 6) in cg.objects[r30.id] and (9, 6) not in co.objects[r30.id])
    check("jbypass_5: SHUT at new game: with all six arrival moves Cherrygrove does not reach Route 30's north end (6,1), Route 31, Violet or Azalea",
          not has(cg, "Route30", 6, 1) and not ({"Route31", "VioletCity", "AzaleaTown"} & maps(cg)))
    check("jbypass_5: OPEN once the egg is handed over (flag set): Cherrygrove reaches (6,1) and Route 31, with or without Cut (the west corridor is clear)",
          has(co, "Route30", 6, 1) and "Route31" in maps(co)
          and has(reach(("CherrygroveCity", 30, 8), [a for a in A if a != "CUT"], R30), "Route30", 6, 1))
    w30 = reach(("Route30", 5, 27), A, confine=True)
    check("jbypass_5: in the west corridor (5,27) the player reaches (4,26) but not (5,26) or (4,25) (Joey; the south-only ledge)",
          has(w30, "Route30", 5, 27) and has(w30, "Route30", 4, 26) and not has(w30, "Route30", 5, 26) and not has(w30, "Route30", 4, 25))
    e30 = reach(("Route30", 12, 31), A, confine=True)
    check("jbypass_5: the eastern road reaches the blocker's south side (10,6) but not the tree (8,6)'s side (7,6) or the north end (6,1)",
          has(e30, "Route30", 10, 6) and not has(e30, "Route30", 9, 6) and not has(e30, "Route30", 7, 6) and not has(e30, "Route30", 6, 1))
    e30o = reach(("Route30", 12, 31), A, R30, confine=True)
    check("jbypass_5: with the flag set the eastern road reaches (9,6), and with Cut (6,1)",
          has(e30o, "Route30", 9, 6) and has(e30o, "Route30", 6, 1))

    # -- other tests ------------------------------------------------------------------------------------
    sp = stepper(w, A)
    check("johto_ledges: Route 29 (24,8) hops south to (24,10); (24,10) cannot climb back",
          press_from(sp, "Route29", 24, 8, C.S) == [(w.by_name["Route29"].id, 24, 10)] and not press_from(sp, "Route29", 24, 10, C.N))
    check("johto_ledges: Route 27 (31,8) hops west to (29,8) and not back east",
          press_from(sp, "Route27", 31, 8, C.W) == [(w.by_name["Route27"].id, 29, 8)] and not press_from(sp, "Route27", 29, 8, C.E))
    nocut = stepper(w, [a for a in A if a != "CUT"])
    check("johto_cut_headbutt: the Ilex Forest cut tree (8,25) blocks without Cut and opens with it",
          not press_from(nocut, "IlexForest", 8, 26, C.N) and press_from(sp, "IlexForest", 8, 26, C.N) == [(w.by_name["IlexForest"].id, 8, 25)])
    wp = stepper(w, A + ["WHIRLPOOL"])
    check("johto_whirlpool: Route 27's whirlpool (66,14) stops a surfing player at (66,15) without HM09 and lets them through with it",
          not press_from(sp, "Route27", 66, 15, C.N, True) and press_from(wp, "Route27", 66, 15, C.N, True) == [(w.by_name["Route27"].id, 66, 14)])
    ice = [(o.x, o.y) for o in w.by_name["IcePathB2FMahoganySide"].objs if o.kind == "npc"]
    check("johto_ice_path: the four fixed rocks (11,3), (4,7), (3,12), (12,13) are standing objects", sorted(ice) == [(3, 12), (4, 7), (11, 3), (12, 13)], str(ice))
    tj = reach(("Route26", 7, 5), A, arrive=True)
    check("kjlink_tohjo: from Route 26 the arrival moves reach Tohjo Falls' top (20,5), the west exit side and New Bark Town",
          has(tj, "TohjoFalls", 20, 5) and "NewBarkTown" in maps(tj))
    ts = reach(("Route26", 7, 5), [a for a in A if a != "SURF"], arrive=True)
    check("kjlink_tohjo: without Surf Route 26 does not reach New Bark Town", "NewBarkTown" not in maps(ts))
    tf_with = reach(("TohjoFalls", 20, 10), A, confine=True)
    tf_without = reach(("TohjoFalls", 20, 10), [a for a in A if a != "WATERFALL"], confine=True)
    check("kjlink_waterfall_badge: at the foot of the east falls (20,10) the top (20,5) is reached with Waterfall and not without",
          has(tf_with, "TohjoFalls", 20, 5) and not has(tf_without, "TohjoFalls", 20, 5))
    tw = reach(("Route26", 7, 5), [a for a in A if a != "WATERFALL"], arrive=True)
    nw = reach(("NewBarkTown", 12, 10), [a for a in A if a != "WATERFALL"])
    check("kjlink_tohjo (search; CLAUDE.md): Route 27's ledge (30,8) lets Surf alone go from Kanto to New Bark Town, but going back needs Waterfall",
          "NewBarkTown" in maps(tw) and "Route26" not in maps(nw))
    nb = reach(("NewBarkTown", 12, 10), A)
    check("kjlink_tohjo: from New Bark Town the walk back east reaches Route 26 and the League gate", {"Route26", "VictoryRoadGate"} <= maps(nb))
    gt = reach(("VictoryRoadGate", 17, 7), A, arrive=True)
    gto = reach(("VictoryRoadGate", 17, 7), A, ["FLAG_DITTO_JOHTO_GATE_OPEN"], arrive=True)
    check("kjlink_gate: from the Route 22 side the Johto guard (10,11) shuts the corridor south; Route 26 is not reached, Route 28 neither",
          "Route26" not in maps(gt) and "Route28" not in maps(gt))
    check("kjlink_gate: with FLAG_DITTO_JOHTO_GATE_OPEN (seven badges) the corridor south is open: Route 26 is reached, Route 28 still not",
          "Route26" in maps(gto) and "Route28" not in maps(gto))
    gc = reach(("VictoryRoadGate", 17, 7), A, ["FLAG_DITTO_JOHTO_GATE_OPEN", "FLAG_SYS_GAME_CLEAR"], arrive=True)
    check("kjlink_gate (search only): with the Hoenn league beaten as well, Route 28 opens", "Route28" in maps(gc))
    r26 = reach(("Route26", 7, 5), A, arrive=True)
    check("kjlink_gate: Route 26's arrival tile is the step below the door, (7,6)", has(r26, "Route26", 7, 6) and not has(r26, "Route26", 7, 5))
    # -- the guard also asks for HM07, so no one enters Johto without Waterfall --------------------------
    guard = (REPO / "data/maps/VictoryRoadGate/scripts.inc").read_text()
    body = guard.split("VictoryRoadGate_EventScript_JohtoGuard::")[1].split("VictoryRoadGate_EventScript_JohtoGuardNeedBadges::")[0]
    check("kjlink_gate: the guard's script checks ITEM_HM07 before FLAG_DITTO_JOHTO_GATE_OPEN is set",
          0 < body.find("checkitem ITEM_HM07") < body.find("setflag FLAG_DITTO_JOHTO_GATE_OPEN"))
    check("kjlink_gate: so a player without Waterfall (gate shut) reaches no Johto map past the gate",
          maps(reach(("VictoryRoadGate", 17, 7), [a for a in A if a != "WATERFALL"], arrive=True)) == {"VictoryRoadGate"})
    # -- the numbers the doc quotes (docs/ditto/johto_scripting.md) --------------------------------------
    def count(start, abil, flags=(), arrive=False):
        return len(maps(reach(start, abil, flags, arrive)))
    nb = ("NewBarkTown", 12, 10)
    r26 = ("Route26", 7, 5)
    sudo_flag = ["FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO"]
    rf = ["FLAG_JOHTO_HIDE_ROUTE_30_BATTLE"]  # the doc's numbers are terrain only: Route 30 open
    got = [count(nb, []), count(r26, [], arrive=True), count(nb, A, rf), count(r26, A, rf, arrive=True),
           count(nb, A + ["WHIRLPOOL", "ROCK_CLIMB"], rf), count(nb, A, sudo_flag + rf), count(nb, A + ["WHIRLPOOL", "ROCK_CLIMB"], sudo_flag + rf)]
    check("doc numbers: maps reached (New Bark none / Route 26 none / New Bark six / Route 26 six / + Whirlpool, Rock Climb / Sudowoodo cleared / and + both)"
          " = 18 / 5 / 71 / 71 / 71 / 187 / 195 (the Ilex woodcutter shuts the forest, so Goldenrod is no longer reached from New Bark)", got == [18, 5, 71, 71, 71, 187, 195], str(got))
    # -- the scripted gates and the way home (--states) ----------------------------------------------------
    for wf in (True, False):
        for n in ("arrival", "clair", "hoenn_league"):
            s = run_johto(w, n, wf, start=("NewBarkTown", 12, 10), arrive=False)
            back = "MAP_ROUTE22" in kanto_exits(s)
            check(f"states: {'with' if wf else 'WITHOUT'} Waterfall at {n}, from New Bark Town Kanto is "
                  f"{'reachable' if wf else 'not reachable'} on foot (only with the guard's flag forced; see kgat_johto_stuck)", back == wf)
        check(f"states: {'with' if wf else 'WITHOUT'} Waterfall, {'no' if wf else 'some'} tile reached from the League gate is stuck",
              bool(stuck_states(w, run_johto(w, "arrival", wf))) != wf)
    # -- the Fast Ship (kship_*) --------------------------------------------------------------------------
    ship_maps = {m.name for m in w.maps.values() if m.name.startswith("FastShip")}
    early = [run_johto(w, n) for n in NAMES if n != "hoenn_league"]
    check("kship_shut: before the Hoenn league no state boards the ship", not any(ship_maps & reached_names(w, s) for s in early))
    late = run_johto(w, "hoenn_league")
    check("kship_voyage: after it the ship is boarded", ship_maps <= reached_names(w, late), str(sorted(ship_maps - reached_names(w, late))))
    abil, flags = state_at("hoenn_league")
    C.ROADBLOCKS[:] = johto_rules()
    aboard = search(w, SHIP_ABOARD, abil, flags)
    C.ROADBLOCKS[:] = []
    check("kship_voyage: from aboard the player can land at either port (Olivine Port, and Vermilion as an exit)",
          "OlivinePort" in reached_names(w, aboard) and "MAP_VERMILION_CITY" in aboard.exits)
    shipless = [f for f in flags if f != SHIP_FLAG]
    C.ROADBLOCKS[:] = johto_rules()
    without = search(w, ("VictoryRoadGate", 17, 7), abil, shipless, arrive=True)
    C.ROADBLOCKS[:] = []
    new = reached_names(w, late) - reached_names(w, without)
    check("kship_voyage: the only maps the league adds are the ship, the Battle Tower and what the Route 28 guard kept shut",
          all(n.startswith(("FastShip", "Route28", "SilverCave", "BattleTower1F")) for n in new), str(sorted(new)))
    # -- the Battle Tower (kbtw_*) ------------------------------------------------------------------------
    frontier = "MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY"
    unused = {"BattleTowerElevator", "BattleTowerHallway", "BattleTowerBattleRoom"}
    check("kbtw_closed: before the Hoenn league no state gets inside the tower or to the Frontier",
          not any("BattleTower1F" in reached_names(w, s) or frontier in s.exits for s in early))
    check("kbtw_ride: after it the receptionist is reached and leads to the Frontier's tower",
          "BattleTower1F" in reached_names(w, late) and frontier in late.exits)
    check("kbtw_ride: the elevator, hallway and battle room cannot be walked into",
          not any(unused & reached_names(w, s) for s in early + [late]))
    got = run_johto(w, "arrival")
    check("states: at arrival Route 32 (cooltrainer) and Route 30 (Egg) hold: no Azalea, no Violet",
          not ({"AzaleaTown", "VioletCity"} & reached_names(w, got)))
    print(f"{ok[0]} passed, {ok[1]} failed")
    return ok[1] == 0


def table(w):
    """The reach table: maps reached from New Bark and from the Route 26 arrival, per set of field moves."""
    rows = [("no field moves", []), ("arrival six", ARRIVAL)]
    prev = list(ARRIVAL)
    for mv, why in ADDED:
        prev = prev + [mv]
        rows.append((f"+ {mv} ({why})", list(prev)))
    out = []
    starts = [("New Bark Town (12,10)", ("NewBarkTown", 12, 10), False), ("Route 26 arrival (7,5)", ("Route26", 7, 5), True)]
    for label, ab in rows:
        cells = []
        for _, st, arr in starts:
            s = search(w, st, ab, arrive=arr)
            cells.append(f"{len(reached_names(w, s)):3} maps / {len(s.parent):6} states")
        out.append(f"{label:50} " + " | ".join(cells))
    s = search(w, starts[0][1], ARRIVAL, ["FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO"])
    s2 = search(w, starts[0][1], ARRIVAL + ["WHIRLPOOL", "ROCK_CLIMB"], ["FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO"])
    out.append(f"{'arrival six, Sudowoodo cleared (hypothetical)':50} {len(reached_names(w, s)):3} maps / {len(s.parent):6} states")
    out.append(f"{'+ WHIRLPOOL + ROCK_CLIMB, Sudowoodo cleared':50} {len(reached_names(w, s2)):3} maps / {len(s2.parent):6} states")
    print(f"{'(of ' + str(len(w.maps)) + ' maps)':50} " + " | ".join(f"{n:^25}" for n, _, _ in starts))
    print("\n".join(out))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--start", default="NewBarkTown,12,10")
    ap.add_argument("--arrive", action="store_true", help="the start tile is a warp's destination: apply the arrival rule (a door tile walks the player one step south)")
    ap.add_argument("--with", dest="abil", default="")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--reach")
    ap.add_argument("--unreached", action="store_true")
    ap.add_argument("--minimal", nargs="+")
    ap.add_argument("--trapped", action="store_true")
    ap.add_argument("--strict", action="store_true")
    ap.add_argument("--states", action="store_true", help="story states with the scripted gates: gates, traps, the way back to Kanto")
    ap.add_argument("--self-check", action="store_true")
    ap.add_argument("--table", action="store_true")
    ap.add_argument("--old-arrival", action="store_true", help="the Kanto rule (the player stays ON a door tile after a warp): shows the error this tool used to make")
    a = ap.parse_args()
    w = build()
    if a.states:
        cmd_states(w)
        return
    if a.self_check:
        sys.exit(0 if self_check(w) else 1)
    if a.table:
        table(w)
        return
    sm, sx, sy = a.start.split(",")
    start = (sm, int(sx), int(sy))
    abil = [x for x in a.abil.split(",") if x]
    if a.minimal:
        found = {t: [] for t in a.minimal}
        pool = HMS + [m for m, _ in ADDED]
        for r in range(len(pool) + 1):
            for sub in itertools.combinations(pool, r):
                names = reached_names(w, search(w, start, sub, a.flag, arrive=a.arrive, walkout=not a.old_arrival))
                for t in a.minimal:
                    if t in names and not any(set(p) <= set(sub) for p in found[t]):
                        found[t].append(sub)
        for t, subs in found.items():
            print(f"{t:28}", " | ".join("+".join(x) or "nothing" for x in subs) if subs else "not reached with any of them")
        return
    s = search(w, start, abil, a.flag, arrive=a.arrive, walkout=not a.old_arrival)
    if a.trapped:
        root = next(t for t, (par, note) in s.parent.items() if par is None)
        safe = {root[:3]}
        centers = set() if a.strict else {m.id for m in w.maps.values() if "Pokecenter1F" in m.name}
        comps = C.find_trapped(w, s, safe, centers)
        out = [f"{len(s.parent)} states reached from {a.start} with [{', '.join(abil) or 'no field moves'}]: {len(comps)} trapped set(s)"]
        C.report_trapped(w, s, comps, "set", out)
        print("\n".join(out))
        return
    names = reached_names(w, s)
    if a.reach:
        st = s.maps_reached().get(w.by_name[a.reach].id)
        if st is None:
            print(f"{a.reach} is not reached")
            sys.exit(1)
        print("\n".join(C.describe_path(w, s, st)))
        return
    print(f"{len(names)} of {len(w.maps)} Johto maps reached from {a.start} with [{', '.join(abil) or 'no field moves'}]")
    if a.unreached:
        for n in sorted(set(w.by_name) - names):
            why = blockers(w, s, n)
            print(f"  {n}" + (f"  <- {why[0]}" if why else ""))


if __name__ == "__main__":
    main()
