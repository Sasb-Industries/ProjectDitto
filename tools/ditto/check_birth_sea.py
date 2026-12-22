#!/usr/bin/env python3
"""Checks the maze of currents (data/layouts/SevenIsland_BirthSea): no endless slide, no current
that runs into rocks or off the map, and from every tile the player can stop on, both the way out
(west edge) and the far end (x >= 38) can still be reached. --route prints the key presses from the
way in to the far end."""
import struct
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
W = H = 40
CURRENTS = {492: (0, -1), 493: (0, 1), 494: (-1, 0), 495: (1, 0)}
DIRS = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}


def load():
    data = (REPO / "data/layouts/SevenIsland_BirthSea/map.bin").read_bytes()
    cells = struct.unpack(f"<{W * H}H", data)
    return {(x, y): cells[y * W + x] for y in range(H) for x in range(W)}


def blocked(grid, p):
    return p not in grid or (grid[p] >> 10) & 3 != 0


def move(grid, p, d, problems):
    """Where one key press from p ends up: a tile, "out", or p when blocked."""
    q = (p[0] + d[0], p[1] + d[1])
    if q[0] < 0 and not blocked(grid, p):
        return "out"
    if blocked(grid, q):
        return p
    seen = set()
    while grid[q] & 0x3FF in CURRENTS:
        if q in seen:
            problems.add(f"endless current at {q}")
            return q
        seen.add(q)
        c = CURRENTS[grid[q] & 0x3FF]
        n = (q[0] + c[0], q[1] + c[1])
        if blocked(grid, n):
            problems.add(f"current at {q} runs into {n}")
            return q
        q = n
    return q


def main():
    grid, problems = load(), set()
    start = (0, 18)
    edges, todo, path = {}, [start], {start: ""}
    while todo:
        p = todo.pop(0)
        if p == "out" or p[0] >= 38:
            edges.setdefault(p, [])
            if p == "out":
                continue
        edges[p] = []
        for key, d in DIRS.items():
            q = move(grid, p, d, problems)
            edges[p].append(q)
            if q not in path:
                path[q] = path[p] + key
                todo.append(q)
    goals = {p for p in edges if p != "out" and p[0] >= 38}
    for name, targets in (("the way out", {"out"}), ("the far end", goals)):
        can = set(targets)
        while True:
            more = {p for p, qs in edges.items() if p not in can and any(q in can for q in qs)}
            if not more:
                break
            can |= more
        for p in sorted(set(edges) - can - {"out"}):
            problems.add(f"trap: {name} cannot be reached from {p}")
    if not goals:
        problems.add("the far end cannot be reached")
    for line in sorted(problems):
        print("FAIL", line)
    if "--route" in sys.argv and goals:
        print(min((path[p] for p in goals), key=len))
    print(f"{len(edges)} stopping tiles, {len(problems)} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
