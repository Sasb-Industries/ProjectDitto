#!/usr/bin/env python3
"""Checks that the Pokemon Mansion's statue-switch puzzle can be solved (Secret Key reachable).

Usage: python3 tools/ditto/check_kanto_mansion.py

Models the Mansion as a graph over (floor, x, y, switch on/off): collision from the map files,
changed by the "press switch" scripts in data/maps/PokemonMansion_1F/scripts.inc (each
setmetatile's last argument is the new collision), warps and holes (any warp event, stepping on
it), and the four statues (any of them toggles the one shared switch when the player stands
beside it). Objects other than item balls block their tile; field moves are not needed.
From the Cinnabar entrance it must reach a tile beside B1F (5,7), the Secret Key's ball, and report a route
length. Exit status 1 if not.
"""
import json
import re
import sys
from collections import deque
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_kanto_sea as cs  # noqa: E402

FLOORS = ["1F", "2F", "3F", "B1F"]


def press_changes():
    text = (REPO / "data/maps/PokemonMansion_1F/scripts.inc").read_text()
    out = {}
    for fl in FLOORS:
        for kind in ("PressSwitch", "ResetSwitch"):
            m = re.search(rf"PokemonMansion_EventScript_{kind}_{fl}::\n(.*?)\n\treturn", text, re.S)
            out[kind, fl] = [(int(a), int(b), int(c)) for a, b, c in
                             re.findall(r"setmetatile\s+(\d+),\s*(\d+),\s*\w+,\s*(\d)", m.group(1))]
    return out


def main():
    world, ids = cs.World(), cs.map_names()
    ch = press_changes()
    maps = {fl: world.get(f"PokemonMansion_{fl}") for fl in FLOORS}
    blocked = {fl: {(o["x"], o["y"]) for o in m["ev"]["object_events"]
                    if o["graphics_id"] != "OBJ_EVENT_GFX_ITEM_BALL"} for fl, m in maps.items()}
    statues = {fl: [(b["x"], b["y"]) for b in m["ev"].get("bg_events", [])
                    if b.get("script", "") and "Statue" in b["script"]] for fl, m in maps.items()}

    def coll(fl, x, y, on):
        base = maps[fl]["col"].get((x, y), 1)
        if on:
            for (cx, cy, c) in ch["PressSwitch", fl]:
                if (cx, cy) == (x, y):
                    return c
        return base

    start = ("1F", 8, 32, False)
    goal = ("B1F", 5, 7)
    prev, q = {start: None}, deque([start])
    while q:
        cur = q.popleft()
        fl, x, y, on = cur
        m = maps[fl]
        nxt = []
        for wp in m["ev"].get("warp_events", []):
            if (wp["x"], wp["y"]) == (x, y) and wp["dest_map"] in ids:
                dn = ids[wp["dest_map"]]
                if dn.startswith("PokemonMansion_"):
                    d = world.get(dn)["ev"]["warp_events"][int(wp["dest_warp_id"])]
                    nxt.append((dn[len("PokemonMansion_"):], d["x"], d["y"], on))
        for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            n = (x + dx, y + dy)
            if (0 <= n[0] < m["w"] and 0 <= n[1] < m["h"] and coll(fl, *n, on) == 0
                    and n not in blocked[fl]):
                nxt.append((fl, n[0], n[1], on))
            if n in statues[fl]:
                nxt.append((fl, x, y, not on))
        for n in nxt:
            if n not in prev:
                prev[n] = cur
                q.append(n)
    # the key is an item ball on a solid tile: pick it up from any tile beside it
    hit = [s for s in prev if s[0] == goal[0] and abs(s[1] - goal[1]) + abs(s[2] - goal[2]) == 1]
    if not hit:
        print("FAIL: the Secret Key's tile is not reachable")
        return 1
    n, s = 0, hit[0]
    toggles = 0
    while prev[s]:
        toggles += prev[s][3] != s[3]
        s, n = prev[s], n + 1
    print(f"OK: Secret Key reachable from the Cinnabar entrance in {n} steps with {toggles} switch presses")
    return 0


if __name__ == "__main__":
    sys.exit(main())
