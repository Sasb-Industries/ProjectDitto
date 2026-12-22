#!/usr/bin/env python3
"""Checks the Team Rocket sea blockade of Kanto's southern sea (areas 1 and 7).

Usage: python3 tools/ditto/check_kanto_sea.py [--list]

Floods the world graph of map tiles (collision 0, connections, warps; no elevation, no
ledges, no field-move limits, no trainers, no cut trees or boulders: every one of those
only ever makes the real game MORE closed than this model) from the Fuchsia side and from the
Pallet side, twice: with the blockade objects (those hidden by
FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE, on Route 19 and Route 21 South) in place, and without.

Passes if, with the blockade in place, neither side reaches Route 20, Seafoam Islands or
Cinnabar (the island, its interiors, the Pokemon Mansion), and with it lifted both sides do.
Exit status 1 on failure.
"""
import json
import sys
from collections import deque
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import render_map  # noqa: E402
from check_kanto_spinners import load  # noqa: E402

HIDE = "FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE"
SHUT = ("Route20", "SeafoamIslands_", "CinnabarIsland", "PokemonMansion_")


class World:
    def __init__(self):
        self.layouts = json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"]
        self.dirs = render_map.tileset_dirs()
        self.cache, self.maps = {}, {}

    def get(self, name):
        if name not in self.maps:
            ev, w, h, beh, col = load(name, self.dirs, self.layouts, self.cache)
            self.maps[name] = dict(ev=ev, w=w, h=h, col=col, beh=beh)
        return self.maps[name]

    def by_id(self, map_id):
        for p in (REPO / "data/maps").glob("*/map.json"):
            pass
        return self.ids[map_id]


def map_names():
    out = {}
    for p in (REPO / "data/maps").glob("*/map.json"):
        out[json.loads(p.read_text()).get("id")] = p.parent.name
    return out


def flood(world, ids, seeds, blockers):
    seen = set()
    q = deque(seeds)
    seen.update(seeds)

    def push(n):
        if n not in seen:
            seen.add(n)
            q.append(n)

    while q:
        name, x, y = q.popleft()
        m = world.get(name)
        ev = m["ev"]
        for wp in ev.get("warp_events", []):
            if (wp["x"], wp["y"]) == (x, y) and wp["dest_map"] in ids:
                dn = ids[wp["dest_map"]]
                dws = world.get(dn)["ev"].get("warp_events", [])
                i = int(wp["dest_warp_id"]) if str(wp["dest_warp_id"]).isdigit() else None
                if i is not None and i < len(dws):
                    push((dn, dws[i]["x"], dws[i]["y"]))
        for dx, dy in ((0, -1), (0, 1), (-1, 0), (1, 0)):
            nx, ny = x + dx, y + dy
            if 0 <= nx < m["w"] and 0 <= ny < m["h"]:
                if m["col"][nx, ny] == 0 and (name, nx, ny) not in blockers:
                    push((name, nx, ny))
                continue
            # off the edge: take the connection
            d = {(0, -1): "up", (0, 1): "down", (-1, 0): "left", (1, 0): "right"}[(dx, dy)]
            for c in ev.get("connections") or []:
                if c["direction"] != d or c["map"] not in ids:
                    continue
                tn, off = ids[c["map"]], c["offset"]
                t = world.get(tn)
                if d == "up":
                    tx, ty = x - off, t["h"] - 1
                elif d == "down":
                    tx, ty = x - off, 0
                elif d == "left":
                    tx, ty = t["w"] - 1, y - off
                else:
                    tx, ty = 0, y - off
                if 0 <= tx < t["w"] and 0 <= ty < t["h"] and t["col"][tx, ty] == 0 \
                        and (tn, tx, ty) not in blockers:
                    push((tn, tx, ty))
    return seen


def main():
    world = World()
    ids = map_names()
    blockers = set()
    for name in ("Route19", "Route21_South"):
        for o in world.get(name)["ev"]["object_events"]:
            if o["flag"] == HIDE:
                blockers.add((name, o["x"], o["y"]))
    seeds = {"Fuchsia side": ("FuchsiaCity", 25, 32), "Pallet side": ("PalletTown", 10, 10)}
    for label, s in seeds.items():
        assert world.get(s[0])["col"][s[1], s[2]] == 0, (label, s)
    bad = 0
    print(f"{len(blockers)} blockade tiles: " + ", ".join(f"{n}({x},{y})" for n, x, y in sorted(blockers)))
    for lifted in (False, True):
        for label, s in seeds.items():
            seen = flood(world, ids, [s], set() if lifted else blockers)
            maps = {n for n, _, _ in seen}
            shut = sorted(n for n in maps if n.startswith(SHUT))
            ok = (len(shut) > 0) == lifted
            if lifted:
                ok = ok and {"Route20", "CinnabarIsland", "SeafoamIslands_1F"} <= maps
            bad += not ok
            print(f"{'lifted' if lifted else 'closed'} from {label}: reaches "
                  f"{len(shut)} southern-sea maps {'(' + ', '.join(shut[:4]) + ', ...)' if shut else ''}"
                  f" -> {'OK' if ok else 'FAIL'}")
    # Seafoam Islands: from the east door, over the cave's floors (stairs, holes), the west door
    # is reachable (map data only; boulders and currents are not modelled)
    inside = flood(world, ids, [("SeafoamIslands_1F", 32, 20)], set())
    ok = ("SeafoamIslands_1F", 6, 20) in inside
    bad += not ok
    print(f"Seafoam Islands east door joined to the west door through the cave -> {'OK' if ok else 'FAIL'}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
