#!/usr/bin/env python3
"""Draw the sea link between Hoenn and Kanto: Route 135, Tidal Hollow and the Tidal Isle.

    python3 tools/ditto/make_sea_link.py          # write the five layouts
    python3 tools/ditto/make_sea_link.py --check  # only say whether the files are current

Each map is a plan (rock, floor, sand, water) and the tiles are chosen from it by the rules the
original games follow, learned from their own maps:
 - Tidal Hollow: Emerald's Seafloor Cavern, rooms 6 and 7 (gTileset_Pacifidlog's cave half).
 - Route 135: Route 105 (gTileset_Dewford); its islet, palms and ridges are cut from there.
 - Tidal Isle: FireRed's Route 20 mountain on Route 21's kind of beach.
A sea map is closed by a line of rocks the player can see: every run checks, by a flood fill,
that no water or ground the player can reach touches the edge of a map except at a connection.

Warps, sizes and connections live in map.json and layouts.json and are not written here; the
plans must keep a door or exit where map.json has a warp (checked too). Change the plans here
and re-run: hand edits to these map.bin files are lost.
"""
import json
import struct
import sys
from collections import Counter, deque
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
LAYOUTS = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if "id" in l}
WALL = 1 << 10
FLOOR, WATER = 3 << 12, 1 << 12  # elevations


def read(name):
    lay = LAYOUTS[json.loads((REPO / f"data/maps/{name}/map.json").read_text())["layout"]]
    w, h = lay["width"], lay["height"]
    return w, h, struct.unpack(f"<{w * h}H", (REPO / lay["blockdata_filepath"]).read_bytes())


class Map:
    def __init__(self, name, fill):
        self.name = name
        self.json = json.loads((REPO / f"data/maps/{name}/map.json").read_text())
        self.lay = LAYOUTS[self.json["layout"]]
        self.w, self.h = self.lay["width"], self.lay["height"]
        self.plan = [[fill] * self.w for _ in range(self.h)]
        self.out = [[None] * self.w for _ in range(self.h)]

    def rect(self, ch, x0, y0, x1, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.plan[y][x] = ch

    def at(self, x, y):
        """The plan's letter; past the edge the map goes on as it ended."""
        return self.plan[min(max(y, 0), self.h - 1)][min(max(x, 0), self.w - 1)]

    def put(self, x, y, rows, flags):
        for j, row in enumerate(rows):
            for i, t in enumerate(row):
                if t is not None:
                    self.out[y + j][x + i] = t | flags

    def data(self):
        return struct.pack(f"<{self.w * self.h}H", *[v for row in self.out for v in row])


# ------------------------------------------------------------------------- the cave
# Plan letters: # rock, . floor, ~ water.

def cave_tiles(m):
    """Seafloor Cavern's rules. A rock cell shows a face, an edge or a corner depending on
    which sides are open; a second line of rock follows the first; behind that it is solid."""
    is_open = lambda x, y: m.at(x, y) != "#"

    def sides(x, y, op):
        return [op(x + dx, y + dy) for dx, dy in ((0, -1), (0, 1), (1, 0), (-1, 0), (1, 1), (-1, 1), (1, -1), (-1, -1))]

    first = {(x, y) for y in range(-2, m.h + 2) for x in range(-2, m.w + 2) if not is_open(x, y) and any(sides(x, y, is_open))}

    def rock(x, y, op, second):
        n, s, e, w, se, sw, ne, nw = sides(x, y, op)
        if (n and s) or (e and w):
            if not second:
                raise SystemExit(f"{m.name}: rock one tile thick at ({x},{y})")
            return 0x27E
        wet = not second and m.at(x, y - 1) == "~"
        wet_side = wet and m.at(x + (1 if e else -1), y) == "~"
        if s:
            return 0x282 if e else 0x280 if w else 0x281
        if n:
            if e or w:
                return (0x2C5 if wet_side else 0x29C) if e else (0x2C3 if wet_side else 0x29B)
            return 0x276 if wet else 0x293
        if e:
            return 0x27A
        if w:
            return 0x278
        if se:
            return 0x28D
        if sw:
            return 0x28E
        if ne or nw:
            return 0x276 if not second and m.at(x + (1 if ne else -1), y - 1) == "~" else 0x293
        return None

    def water(x, y):
        land = lambda dx, dy: m.at(x + dx, y + dy) != "~"
        # beside the rounded top corner of a rock the water runs on: that tile draws its own shore
        side = lambda dx: land(dx, 0) and not (m.at(x + dx, y) == "#" and m.at(x + dx, y - 1) == "~")
        n, w, e = land(0, -1), side(-1), side(1)
        if n:
            return 0x180 if w else 0x181 if e else 0x189
        if w:
            return 0x190 if land(-1, -1) else 0x179
        if e:
            return 0x192 if land(1, -1) else 0x178
        if land(-1, -1) and not land(-1, 0):
            return 0x198
        if land(1, -1) and not land(1, 0):
            return 0x19A
        return 0x170

    for y in range(m.h):
        for x in range(m.w):
            c = m.plan[y][x]
            if c == "#":
                t = rock(x, y, is_open, False)
                if t is None:
                    t = rock(x, y, lambda a, b: (a, b) in first, True)
                m.out[y][x] = (t or 0x27E) | WALL
            elif c == "~":
                m.out[y][x] = water(x, y) | WATER
            else:
                m.out[y][x] = (0x271 if m.at(x, y - 1) == "~" else 0x279) | FLOOR


def door(m, x, y):
    """A passage in the wall above: the player walks up into (x, y)."""
    m.put(x - 1, y - 1, [[0x288, 0x289, 0x28A], [0x290, 0x291, 0x292]], WALL)
    m.out[y][x] = 0x291 | FLOOR


def way_out(m, x, y):
    """A passage to the south: the player walks down off (x, y)."""
    m.out[y][x] = 0x296 | FLOOR
    m.put(x - 1, y + 1, [[0x298, 0x299, 0x29A]], WALL)


def crag(m, x, y, n):
    """Room 6's rock in the water, n + 4 wide and 4 high; its tiles draw their own waterline."""
    m.put(x, y, [
        [None, 0x2C3] + [0x276] * n + [0x2C5, None],
        [0x275, 0x28F] + [0x27E] * n + [0x297, 0x277],
        [0x27D, 0x280] + [0x281] * n + [0x282, 0x27F],
        [0x285] + [0x286] * (n + 2) + [0x287]], WALL)


def stones(m, *spots):
    for i, (x, y) in enumerate(spots):
        m.out[y][x] = (0x273, 0x274)[i % 2] | WALL


SURF_ROCK = [[0x150, 0x151], [0x158, 0x159]]   # a rock with waves breaking on it
SEA_ROCK = [[0x175, 0x176], [0x17D, 0x17E]]    # a bare rock


def surf_rocks(m, *spots):
    for x, y in spots:
        m.put(x, y, SURF_ROCK, WALL)


def hollow_east():
    m = Map("TidalHollow_East", "#")
    m.rect("~", 5, 5, 16, 16)
    m.rect("~", 3, 9, 18, 15)
    m.rect("~", 9, 16, 17, 17)
    m.rect(".", 2, 3, 4, 7)          # the west ledge, below the passage
    m.rect("~", 2, 8, 6, 14)
    m.rect(".", 21, 3, 25, 6)        # the east passage, on foot
    m.rect(".", 19, 7, 26, 17)
    m.rect(".", 18, 14, 20, 17)
    m.rect(".", 9, 18, 24, 20)       # the landing
    m.rect("~", 17, 9, 20, 13)
    cave_tiles(m)
    crag(m, 8, 9, 2)
    door(m, 4, 2)
    door(m, 23, 2)
    way_out(m, 16, 20)
    stones(m, (2, 3), (9, 18), (9, 20), (10, 20), (26, 7), (25, 17), (26, 16), (26, 17), (21, 3), (24, 20))
    surf_rocks(m, (14, 7), (4, 12))
    return m


def hollow_hall():
    m = Map("TidalHollow_Hall", "#")
    m.rect("~", 7, 6, 35, 15)
    m.rect("~", 12, 5, 30, 17)
    m.rect("~", 10, 15, 28, 18)
    m.rect("~", 31, 16, 32, 16)
    m.rect(".", 2, 3, 6, 8)          # the north-west pocket, below the passage
    m.rect("~", 2, 9, 6, 13)
    m.rect(".", 2, 14, 9, 21)        # the south landing
    m.rect(".", 5, 19, 14, 22)
    m.rect(".", 25, 10, 28, 12)      # an islet to rest on
    m.rect(".", 26, 13, 27, 13)
    # the way for those who smash rocks: a dry gallery up the east side
    m.rect(".", 32, 19, 40, 22)
    m.rect(".", 38, 10, 40, 19)
    m.rect(".", 40, 8, 40, 9)
    m.rect(".", 36, 4, 40, 7)
    cave_tiles(m)
    crag(m, 14, 8, 4)
    door(m, 5, 2)
    way_out(m, 11, 22)
    way_out(m, 35, 22)
    stones(m, (2, 3), (2, 8), (3, 8), (2, 14), (2, 21), (3, 21), (5, 22), (14, 19), (13, 22), (14, 22), (36, 4), (38, 10), (38, 11), (40, 20), (40, 21), (39, 22), (40, 22), (32, 19), (32, 22), (28, 10))
    surf_rocks(m, (10, 12), (23, 6), (31, 9), (21, 15), (30, 13))
    return m


def hollow_west():
    m = Map("TidalHollow_West", "#")
    m.rect("~", 5, 5, 25, 11)
    m.rect("~", 9, 4, 21, 16)
    m.rect("~", 3, 7, 26, 11)
    m.rect(".", 3, 12, 8, 16)        # the west landing, by the way out to Kanto
    m.rect(".", 5, 14, 10, 16)
    m.rect(".", 22, 12, 26, 16)      # the east landing
    m.rect(".", 20, 14, 24, 16)
    cave_tiles(m)
    crag(m, 12, 7, 3)
    way_out(m, 7, 16)
    way_out(m, 23, 16)
    stones(m, (3, 12), (3, 16), (4, 16), (26, 12), (25, 16), (26, 16), (26, 15), (20, 16))
    surf_rocks(m, (6, 8), (21, 6), (23, 9), (11, 12))
    return m


# ------------------------------------------------------------------------- the sea

def rock_line(m, spots, kinds):
    """Rocks 2x2, one after another, mixing the kinds without a visible pattern."""
    for i, (x, y) in enumerate(spots):
        m.put(x, y, kinds[(i * i + i // 3) % len(kinds)], WALL)


def sand_tiles(m, t):
    """t: the tiles by position. Plan letter s is sand."""
    for y in range(m.h):
        for x in range(m.w):
            if m.plan[y][x] != "s":
                continue
            wet = lambda dx, dy: m.at(x + dx, y + dy) != "s"
            n, s, e, w = wet(0, -1), wet(0, 1), wet(1, 0), wet(-1, 0)
            key = ("n" if n else "s" if s else "") + ("w" if w else "e" if e else "")
            if not key:
                key = "+nw" if wet(-1, -1) else "+ne" if wet(1, -1) else "+sw" if wet(-1, 1) else "+se" if wet(1, 1) else ""
            m.out[y][x] = t[key]


def cut(m, source, x0, y0, x1, y1, x, y, sea, without=()):
    """Copy a set piece out of an original map, without the sea around it or the parts of
    neighbouring rocks that reach into the box (without: boxes in the original's tiles)."""
    w, _, b = source
    for j in range(y0, y1 + 1):
        for i in range(x0, x1 + 1):
            v = b[j * w + i]
            if v & 0x3FF != sea and not any(a <= i <= c and d <= j <= e for a, d, c, e in without):
                m.out[y + j - y0][x + i - x0] = v


def route135():
    m = Map("Route135", "~")
    r105 = read("Route105")
    kind = Counter(v for v in r105[2])
    raw = lambda t: max((v for v in kind if v & 0x3FF == t), key=lambda v: kind[v])
    sand = {k: raw(t) for k, t in {
        "nw": 0x11B, "n": 0x11C, "ne": 0x11D, "w": 0x123, "": 0x124, "e": 0x125,
        "sw": 0x12B, "s": 0x12C, "se": 0x12D, "+sw": 0x145, "+se": 0x146, "+nw": 0x13D, "+ne": 0x13E}.items()}
    # bare sandbanks along the way
    m.rect("s", 38, 20, 41, 22)
    m.rect("s", 39, 19, 41, 23)
    m.rect("s", 10, 5, 13, 7)
    m.rect("s", 11, 4, 13, 7)
    sand_tiles(m, sand)
    cut(m, r105, 6, 17, 12, 23, 2, 11, 0x170, [(6, 23, 6, 23), (12, 23, 12, 23)])     # the islet with the cave mouth
    cut(m, r105, 10, 42, 18, 62, 21, 5, 0x170, [(10, 42, 13, 42), (10, 62, 12, 62), (17, 61, 18, 62)])    # the long palm island
    cut(m, r105, 29, 7, 32, 20, 34, 2, 0x170, [(29, 7, 29, 7), (32, 16, 32, 20)])     # a ridge from the north
    cut(m, r105, 30, 60, 33, 73, 14, 14, 0x170, [(30, 60, 30, 61), (32, 73, 33, 73)])   # and one from the south
    both = [SURF_ROCK, SEA_ROCK]
    top = [(0, 2), (2, 1), (4, 0), (6, 1), (8, 0), (10, 0), (12, 1), (14, 0), (16, 1), (18, 1), (20, 0), (22, 1), (24, 0),
           (26, 0), (28, 1), (30, 0), (32, 1), (34, 0), (36, 0), (38, 1), (40, 0), (42, 1), (44, 1), (46, 0)]
    left = [(1, 4), (0, 6), (0, 8), (1, 10), (0, 12), (0, 14), (0, 16), (1, 18), (0, 20), (1, 22), (2, 24), (2, 26)]
    bottom = [(4, 27), (6, 28), (8, 27), (10, 28), (12, 28), (16, 28), (18, 27), (20, 28), (22, 28), (24, 27), (26, 28), (28, 28),
              (30, 27), (32, 28), (34, 28), (36, 27), (38, 28), (40, 27), (42, 26), (44, 24), (46, 22), (45, 20), (46, 18)]
    strays = [(8, 9), (10, 20), (6, 22), (19, 22), (17, 9), (31, 8), (32, 21), (34, 17), (41, 6), (42, 14), (29, 25), (12, 12)]
    rock_line(m, top + left + bottom, both)
    rock_line(m, strays, both)
    for row in m.out:
        row[:] = [0x170 | WATER if v is None else v for v in row]
    return m


FR_ROCK_A = [[0x110, 0x111], [0x118, 0x119]]
FR_ROCK_B = [[0x1CB, 0x1CC], [0x1D3, 0x1D4]]

# FireRed's second mountain on Route 20 (Seafoam), with the right side's own sand-backed edge.
MOUNTAIN = """
.  .  .  98 99 99 99 9a .  .  .
.  .  98 bb 6b 6c 6d ba 9a .  .
.  98 bb 6b bb 71 ba 6d ba 9a .
98 73 71 73 71 71 71 75 71 75 9a
a0 73 71 7b b3 71 b2 7d 71 75 a2
a0 7b b3 71 7b 7c 7d 71 b2 7d a2
a8 b3 7b b3 71 71 71 b2 7d b2 aa
.  a8 b3 7b 7c 7c 7c 7d b2 aa .
.  .  a8 79 79 a9 79 79 aa .  .
"""


def tidal_isle():
    m = Map("Route21_TidalIsle", "~")
    m.rect("s", 5, 3, 13, 14)
    m.rect("s", 3, 5, 15, 13)
    m.rect("s", 6, 14, 12, 15)
    sand_tiles(m, {k: t | FLOOR for k, t in {
        "nw": 0x10C, "n": 0x10D, "ne": 0x10E, "w": 0x114, "": 0x115, "e": 0x116, "sw": 0x11C, "s": 0x11D, "se": 0x11E,
        "+nw": 0x125, "+ne": 0x126, "+sw": 0x12D, "+se": 0x12E}.items()})
    m.put(4, 4, [[None if t == "." else int(t, 16) for t in row.split()] for row in MOUNTAIN.strip().split("\n")], WALL)
    m.out[12][9] = 0xA9 | FLOOR       # the cave mouth
    m.out[12][5] = 0x2 | WALL         # the sign
    ring = [(0, 1), (2, 0), (4, 1), (6, 0), (8, 0), (10, 1), (12, 0), (14, 0), (16, 2), (17, 4),
            (0, 3), (1, 5), (0, 7), (0, 9), (1, 11), (0, 13), (0, 15), (2, 17), (4, 18), (6, 17), (8, 18), (10, 18),
            (12, 17), (14, 18), (16, 16), (17, 14)]
    rock_line(m, ring, [FR_ROCK_A, FR_ROCK_B])
    # Route 21's own rocks stand at (0-1, 28-29) and (0-1, 34-35), rows 6-7 and 12-13 here
    m.put(18, 6, FR_ROCK_A, WALL)
    m.put(18, 12, FR_ROCK_B, WALL)
    for row in m.out:
        row[:] = [0x12B | WATER if v is None else v for v in row]
    # past the rocks the sea is deep and dark, as on Route 21, and goes on as the border does
    seen, todo = set(), [(9, 13)]
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or not (0 <= x < m.w and 0 <= y < m.h) or m.out[y][x] & WALL:
            continue
        seen.add((x, y))
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    for y in range(m.h):
        for x in range(m.w):
            if m.out[y][x] == 0x12B | WATER and (x, y) not in seen:
                m.out[y][x] = 0x1D9
    return m


# ------------------------------------------------------------------------- checks and output

def check(m):
    """Doors sit where map.json has them, and what the player can reach never meets a bare edge."""
    free = lambda x, y: not (m.out[y][x] >> 10) & 3
    faults = []
    seen = set()
    todo = deque((w["x"], w["y"]) for w in m.json["warp_events"])
    if m.name == "Route135":  # Route 106 is open water all down its 20 rows
        todo += [(m.w - 1, y) for y in range(20) if free(m.w - 1, y)]
    for x, y in todo:
        if not free(x, y):
            faults.append(f"warp ({x},{y}) is in a wall")
    linked = {c["direction"] for c in m.json["connections"] or []}
    while todo:
        x, y = todo.popleft()
        if (x, y) in seen:
            continue
        seen.add((x, y))
        for dx, dy, way in ((1, 0, "right"), (-1, 0, "left"), (0, 1, "down"), (0, -1, "up")):
            a, b = x + dx, y + dy
            if not (0 <= a < m.w and 0 <= b < m.h):
                if way not in linked:
                    faults.append(f"({x},{y}) is open to the {way} edge")
            elif free(a, b):
                todo.append((a, b))
    if "right" in linked:
        print(f"{m.name}: open to the east at rows {sorted(y for x, y in seen if x == m.w - 1)}")
    shut = [(x, y) for y in range(m.h) for x in range(m.w) if free(x, y) and (x, y) not in seen and m.plan[y][x] != "~"]
    if shut:
        faults.append(f"ground that cannot be reached: {shut}")
    if faults:
        raise SystemExit(f"{m.name}: " + "; ".join(faults))


BORDER = {"TidalHollow": 0x27E, "Route135": 0x170, "Route21": 0x1D9}


def main():
    stale = []
    for m in (route135(), hollow_east(), hollow_hall(), hollow_west(), tidal_isle()):
        check(m)
        border = next(v for k, v in BORDER.items() if m.name.startswith(k))
        for path, data in ((m.lay["blockdata_filepath"], m.data()), (m.lay["border_filepath"], struct.pack("<4H", *[border] * 4))):
            f = REPO / path
            if f.read_bytes() != data:
                stale.append(path)
                if "--check" not in sys.argv:
                    f.write_bytes(data)
    print("changed:" if stale else "all current", *stale)
    if stale and "--check" in sys.argv:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
