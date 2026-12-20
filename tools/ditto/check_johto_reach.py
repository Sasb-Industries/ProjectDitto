#!/usr/bin/env python3
"""Which Johto maps can the player reach with a given set of field moves? (terrain and objects only)

A cut-down use of check_kanto_gates.py's search over Johto's maps. It reads every Johto map's
collision, elevation, ledges, water, warps, connections and objects (an object stands in its
tile unless its hide flag is set; hide flags set at new game come from
data/scripts/ditto_johto_events.inc), and nothing else. It does NOT model any Crystal roadblock
that is a coordinate trigger or a script (none are placed yet), whirlpools, Fly, Dig, NPC
movement or trainer sight. So "reachable" here means "no wall, water, tree, rock or standing NPC
stops the player", and a gate that Crystal builds from a trigger looks open to it.

Usage:
  python3 tools/ditto/check_johto_reach.py                                  # from New Bark, no field moves
  python3 tools/ditto/check_johto_reach.py --with CUT,SURF,ROCK_SMASH,STRENGTH,FLASH,WATERFALL
  python3 tools/ditto/check_johto_reach.py --with ... --unreached           # maps NOT reached, with the object or hole in the way
  python3 tools/ditto/check_johto_reach.py --with ... --reach AzaleaTown    # a path to one map
  python3 tools/ditto/check_johto_reach.py --minimal EcruteakCity BlackthornCity   # smallest field-move sets that reach them
  --trapped         enter-but-never-leave sets (see check_kanto_gates.find_trapped), for the start and field moves given;
                    safe = the start tile, any Pokemon Center 1F, or leaving Johto (--strict: the start tile and leaving only).
                    Terrain and objects only, so every finding needs a model-gap check (a script or trigger the model lacks)
  --start MAP,x,y   where the player starts (default NewBarkTown,12,10)
  --flag FLAG       an extra flag treated as set (repeatable); FLAG_JOHTO_HIDE_ROUTE_30_BATTLE is always
                    treated as set, because Elm's lab sets it when the player has a starter

Field moves are the names check_kanto_gates.py uses (CUT, SURF, ROCK_SMASH, STRENGTH, FLASH,
WATERFALL, ROCK_CLIMB); Whirlpool is not modelled, so whirlpool islands report as unreached.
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
ALWAYS_SET = ["FLAG_JOHTO_HIDE_ROUTE_30_BATTLE"]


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


def build():
    C.ROADBLOCKS[:] = []   # Kanto's scripted roadblocks, doors and lifts do not apply here
    C.DOORS[:] = []
    C.FALL_TILES.clear()
    return JohtoWorld()


def hide_flags():
    text = (REPO / "data/scripts/ditto_johto_events.inc").read_text()
    return set(re.findall(r"setflag (FLAG_\w+)", text))


def search(w, start, abilities, flags=()):
    story = C.Story(hide_flags() | set(ALWAYS_SET) | set(flags), {}, set(), set())
    s = C.Search(w, story, ())
    s.run(set(abilities), (w.by_name[start[0]].id, start[1], start[2]))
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
            out.append(f"{m.name} warp ({wp['x']},{wp['y']}): " + ("; ".join(objs) if objs else "no object; terrain or whirlpool"))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--start", default="NewBarkTown,12,10")
    ap.add_argument("--with", dest="abil", default="")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--reach")
    ap.add_argument("--unreached", action="store_true")
    ap.add_argument("--minimal", nargs="+")
    ap.add_argument("--trapped", action="store_true")
    ap.add_argument("--strict", action="store_true")
    a = ap.parse_args()
    w = build()
    sm, sx, sy = a.start.split(",")
    start = (sm, int(sx), int(sy))
    abil = [x for x in a.abil.split(",") if x]
    if a.minimal:
        found = {t: [] for t in a.minimal}
        for r in range(len(HMS) + 1):
            for sub in itertools.combinations(HMS, r):
                names = reached_names(w, search(w, start, sub, a.flag))
                for t in a.minimal:
                    if t in names and not any(set(p) <= set(sub) for p in found[t]):
                        found[t].append(sub)
        for t, subs in found.items():
            print(f"{t:28}", " | ".join("+".join(x) or "nothing" for x in subs) if subs else "not reached with any of them")
        return
    s = search(w, start, abil, a.flag)
    if a.trapped:
        safe = {(w.by_name[start[0]].id, start[1], start[2])}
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
