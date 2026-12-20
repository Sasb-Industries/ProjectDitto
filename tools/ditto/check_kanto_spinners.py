#!/usr/bin/env python3
"""Checks that every Kanto map with FireRed spinner tiles can be played without a softlock.

Usage: python3 tools/ditto/check_kanto_spinners.py [--map NAME] [--show] [--route sx,sy tx,ty]
(--route needs --map and prints the shortest key presses, U/D/L/R, between two tiles.)

Models src/field_player_avatar.c: stepping onto an arrow tile (MB_SPIN_*) slides the player
that way, one tile at a time, over plain floor and further arrows (an arrow turns the slide),
until a stop tile (MB_STOP_SPINNING), a wall or an object blocks the next tile, or a warp tile
is reached. Then the player is free again and may walk (or step onto another arrow).

For each map it finds every position the player can be free at, starting from each warp tile
(where the player arrives), and checks:
  1. no slide runs forever (a cycle of arrows with no stop tile),
  2. from every reachable free position some warp tile can still be reached (no softlock).
It also reports reachable warps and, with --show, draws the map with arrows and reachability.

Limits: objects (NPCs, trainers; not item balls) at their starting tiles block movement; tiles changed at
run time by scripts (setmetatile: hideout barriers, locked doors) are taken as in the map file,
which is the open state; elevation is ignored; trainer line-of-sight is ignored.
Exit status 1 if any map fails.
"""
import json
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import render_map  # noqa: E402

MB = {0x54: "R", 0x55: "L", 0x56: "U", 0x57: "D", 0x58: "S"}
DIRS = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}


def load(map_name, dirs, layouts, cache):
    ev = json.loads((REPO / "data/maps" / map_name / "map.json").read_text())
    lay = next(l for l in layouts if l["id"] == ev["layout"])
    key = (lay["primary_tileset"], lay["secondary_tileset"])
    if key not in cache:
        cache[key] = tuple(
            (d / "metatile_attributes.bin").read_bytes() for d in (dirs[key[0]], dirs[key[1]]))
    pa, sa = cache[key]
    w, h = lay["width"], lay["height"]
    data = (REPO / lay["blockdata_filepath"]).read_bytes()
    beh, col = {}, {}
    for y in range(h):
        for x in range(w):
            v = int.from_bytes(data[(y * w + x) * 2:(y * w + x) * 2 + 2], "little")
            mt, c = v & 0x3FF, (v >> 10) & 3
            a = pa if mt < 512 else sa
            i = (mt if mt < 512 else mt - 512) * 2
            beh[x, y] = int.from_bytes(a[i:i + 2], "little") & 0xFF
            col[x, y] = c
    return ev, w, h, beh, col


def analyse(map_name, dirs, layouts, cache, show=False, route=None):
    ev, w, h, beh, col = load(map_name, dirs, layouts, cache)
    if not any(b in MB for b in beh.values()):
        return None
    # Item balls vanish once picked up, and a slide that stops beside one lets the player pick
    # it up, so they never lock anything: not counted. Everything else blocks.
    objs = {(o["x"], o["y"]) for o in ev.get("object_events", [])
            if o["graphics_id"] != "OBJ_EVENT_GFX_ITEM_BALL"}
    warps = {(wp["x"], wp["y"]) for wp in ev.get("warp_events", [])}

    def blocked(p):
        return not (0 <= p[0] < w and 0 <= p[1] < h) or col[p] != 0 or p in objs

    problems = []

    def move(start, d):
        nxt = (start[0] + DIRS[d][0], start[1] + DIRS[d][1])
        if blocked(nxt):
            return None
        pos = nxt
        if pos in warps:
            return pos, "warp"
        b = MB.get(beh[pos])
        if b is None or b == "S":
            return pos, "free"
        seen = set()
        while True:                      # on an arrow: slide
            b = MB.get(beh[pos])
            if b == "S":
                return pos, "free"
            if b is not None:
                d = b
            if (pos, d) in seen:
                return pos, "loop"
            seen.add((pos, d))
            nxt = (pos[0] + DIRS[d][0], pos[1] + DIRS[d][1])
            if blocked(nxt):
                return pos, "free"       # stopped on a wall/object: free again
            pos = nxt
            if pos in warps:
                return pos, "warp"

    edges, loops, reach = {}, [], set()
    entry = list(warps)
    reach.update(entry)
    todo = list(entry)
    while todo:
        p = todo.pop()
        edges[p] = []
        if p in warps and p not in entry:
            continue
        for d in "UDLR":
            r = move(p, d)
            if r is None:
                continue
            q, kind = r
            if kind == "loop":
                loops.append((p, d))
                continue
            edges[p].append(q)
            if q not in reach:
                reach.add(q)
                todo.append(q)
    if route:
        (sx, sy), (tx, ty) = route
        prev, todo = {(sx, sy): None}, [(sx, sy)]
        while todo:
            p = todo.pop(0)
            if p in warps and p != (sx, sy):
                continue
            for d in "UDLR":
                r = move(p, d)
                if r and r[1] != "loop" and r[0] not in prev:
                    prev[r[0]] = (p, d)
                    todo.append(r[0])
        if (tx, ty) not in prev:
            print(f"no route from {(sx, sy)} to {(tx, ty)}")
        else:
            keys, q = [], (tx, ty)
            while prev[q]:
                q, d = prev[q][0], prev[q][1]
                keys.append(d)
            keys.reverse()
            print("ROUTE " + "".join(keys))
            p, trace = (sx, sy), []
            for d in keys:
                p = move(p, d)[0]
                trace.append(f"{d}:{p[0]},{p[1]}")
            print("TRACE " + " ".join(trace))
    # softlock: reachable free positions that cannot reach any warp tile
    rev = {}
    for p, qs in edges.items():
        for q in qs:
            rev.setdefault(q, set()).add(p)
    can_exit, todo = set(warps & reach), list(warps & reach)
    while todo:
        q = todo.pop()
        for p in rev.get(q, ()):
            if p not in can_exit:
                can_exit.add(p)
                todo.append(p)
    stuck = sorted(p for p in reach if p not in can_exit)
    if loops:
        problems.append(f"endless slides from {loops[:5]}")
    if stuck:
        problems.append(f"{len(stuck)} reachable positions cannot reach any warp, e.g. {stuck[:6]}")
    if show:
        for y in range(h):
            row = ""
            for x in range(w):
                p = (x, y)
                b = MB.get(beh[p])
                if p in warps: ch = "W"
                elif blocked(p): ch = "#"
                elif b: ch = {"R": ">", "L": "<", "U": "^", "D": "v", "S": "o"}[b]
                elif p in reach: ch = "."
                else: ch = " "
                row += ch
            print(row)
    n = sum(1 for p in beh if beh[p] in MB)
    return n, len(reach), len(warps), problems


def main():
    args = sys.argv[1:]
    show = "--show" in args
    only = args[args.index("--map") + 1] if "--map" in args else None
    route = None
    if "--route" in args:  # --route sx,sy tx,ty : shortest key presses (U/D/L/R) between two free tiles
        i = args.index("--route")
        route = [tuple(int(v) for v in a.split(",")) for a in args[i + 1:i + 3]]
    layouts = json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"]
    dirs = render_map.tileset_dirs()
    cache, bad, checked = {}, 0, 0
    for mj in sorted((REPO / "data/maps").glob("*/map.json")):
        name = mj.parent.name
        if only and name != only:
            continue
        if json.loads(mj.read_text()).get("layout", "") not in {l["id"] for l in layouts}:
            continue
        try:
            r = analyse(name, dirs, layouts, cache, show and only, route)
        except FileNotFoundError:
            continue  # a layout whose tileset art is not in the tree: not a Kanto spinner map
        if r is None:
            continue
        checked += 1
        n, reach, nw, problems = r
        print(f"{name}: {n} arrow/stop tiles, {reach} reachable positions, {nw} warps: "
              + ("OK" if not problems else "FAIL " + "; ".join(problems)))
        bad += bool(problems)
    print(f"{checked} maps with spinner tiles checked, {bad} failing")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
