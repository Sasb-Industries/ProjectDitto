#!/usr/bin/env python3
"""Which Hoenn maps can the player reach before the Hoenn return (the storm on Route 118)?

An upper bound, from check_kanto_gates.py's search over Hoenn's terrain: every object that has a
hide flag is taken as gone (all of Hoenn's story blockers cleared), the player holds every field
move but Dive, and only the storm debris and its blocked tiles stay. A map it cannot reach is
certainly new on the return; a map it reaches may be visited on the first leg (and keeps its early
levels). Not modelled: Dive, Fly, the ferry, scripts that open tiles, NPC movement.

    python3 tools/ditto/check_hoenn_reach.py            # the two lists, with the storm
    python3 tools/ditto/check_hoenn_reach.py --open     # without the storm (sanity: east is reached)
    python3 tools/ditto/check_hoenn_reach.py --reach MAP
"""
import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_kanto_gates as C  # noqa: E402

REPO = C.REPO
STORM_FLAG = "FLAG_DITTO_EAST_HOENN_OPEN"
STORM_TILES = [(57, 0), (58, 0), (59, 0)]
START = ("LittlerootTown", 10, 10)
ABILITIES = {"CUT", "SURF", "ROCK_SMASH", "STRENGTH", "FLASH", "WATERFALL"}


def hoenn_names():
    groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
    skip = ("Kanto", "Johto", "Sevii", "Ditto", "SpecialArea")
    return [m for k, v in groups.items() if k.startswith("gMapGroup_") and not any(s in k for s in skip) for m in v if not m.startswith("SecretBase")]


class HoennWorld(C.World):
    def __init__(self):
        self.layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if l}
        self.dirs = C.render_map.tileset_dirs()
        self.attr_cache = {}
        self.maps, self.by_name = {}, {}
        for n in hoenn_names():
            m = self.load(n)
            self.maps[m.id] = m
            self.by_name[n] = m
        self.rock_climb = self.load_rock_climb()
        self.groups, self.lift_entry = {}, {}
        for m in self.maps.values():
            self.link(m)


def search(w, storm=True):
    C.ROADBLOCKS[:] = []
    C.DOORS[:] = []
    C.FALL_TILES.clear()
    C.CURRENT_END_TILES.clear()
    flags = {o.flag for m in w.maps.values() for o in m.objs if o.flag != "0"}
    if storm:
        flags.discard(STORM_FLAG)
    s = C.Search(w, C.Story(flags), ())
    if storm:
        rid = w.by_name["Route118"].id
        s.blocked_tiles.update((rid, x, y) for x, y in STORM_TILES)
    s.run(ABILITIES, (w.by_name[START[0]].id, START[1], START[2]))
    # The cable car is a script, not a warp: from the Route 112 station it sets down at Mt. Chimney's,
    # which a second search starts from (its parents are merged into the first one's).
    if w.by_name["Route112_CableCarStation"].id in s.maps_reached():
        top = C.Search(w, C.Story(flags), ())
        top.blocked_tiles = s.blocked_tiles
        m = w.by_name["MtChimney_CableCarStation"]
        x, y = m.raw["warp_events"][0]["x"], m.raw["warp_events"][0]["y"]
        top.run(ABILITIES, (m.id, x, y - 1))
        s.parent = {**top.parent, **s.parent}
    return s


def self_check(w):
    """kship_*: the Fast Ship (Johto to Kanto, after the HOENN LEAGUE) cannot be a way round the storm."""
    ship = [m.name for m in w.maps.values() if m.name.startswith("FastShip")]
    into = [(m.name, wp["dest_map"]) for m in w.maps.values() for wp in m.warps
            if "FAST_SHIP" in str(wp.get("dest_map", "")) or "OLIVINE" in str(wp.get("dest_map", ""))]
    scripts = [(REPO / "data/maps" / n / "scripts.inc").read_text() for n in ("OlivinePort", "VermilionCity")]
    checks = [
        ("kship_shut: no Hoenn map is the ship or leads to it", not ship and not into),
        ("kship_shut: both ports ask for the beaten Hoenn league, which comes after the return",
         all("FLAG_SYS_GAME_CLEAR" in s for s in scripts)),
    ]
    tower = (REPO / "data/maps/BattleTower1F/scripts.inc").read_text()
    riders = [n.parent.name for n in (REPO / "data/maps").glob("*/scripts.inc")
              if "setflag FLAG_JOHTO_TOWER_RODE" in n.read_text()]
    checks += [
        ("kbtw_closed: the way back to Johto's tower is only opened by riding up from it, after the Hoenn league",
         riders == ["BattleTower1F"] and "goto_if_unset FLAG_SYS_GAME_CLEAR" in tower),
    ]
    for name, cond in checks:
        print(("ok   " if cond else "FAIL ") + name)
    return all(c for _, c in checks)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--open", action="store_true")
    ap.add_argument("--reach")
    ap.add_argument("--self-check", action="store_true")
    args = ap.parse_args()
    w = HoennWorld()
    if args.self_check:
        sys.exit(0 if self_check(w) else 1)
    s = search(w, storm=not args.open)
    reached = {w.maps[i].name for i in s.maps_reached()}
    if args.reach:
        for st, note in s.path(s.maps_reached()[w.by_name[args.reach].id]):
            print(w.maps[st[0]].name, st[1], st[2], note)
        return
    print(f"reachable before the return ({len(reached)}):\n  " + "\n  ".join(sorted(reached)))
    rest = sorted(n for n in w.by_name if n not in reached)
    print(f"only on the return ({len(rest)}):\n  " + "\n  ".join(rest))


if __name__ == "__main__":
    main()
