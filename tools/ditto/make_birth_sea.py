#!/usr/bin/env python3
"""Writes the maze of currents between Seven Island's sea and Birth Island.

The layout is data/layouts/SevenIsland_BirthSea (40x40, KantoGeneral + KantoSeviiIslands67).
It is a 5x5 grid of calm pools (4x4 tiles). Neighbouring pools are either walled off by rocks
or joined by a channel of current tiles that carries the player one way. ARROWS below is the
maze; tools/ditto/check_birth_sea.py proves that no pool is a trap. Run it after changing this.
"""
import struct
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
OUT = REPO / "data/layouts/SevenIsland_BirthSea"
SIZE = 40

# Metatile | elevation 1 (water) << 12 | collision << 10.
POOL = 0x112B                          # light water
CHANNEL = {"N": 0x11EC, "S": 0x11ED, "W": 0x11EE, "E": 0x11EF}  # KantoGeneral 492-495
ROCKS = ([0x510, 0x511, 0x518, 0x519], [0x5CB, 0x5CC, 0x5D3, 0x5D4])

# Pool rows top to bottom; between two pools of a row ">" "<" or " " (rocks), and under each
# pool row the channels to the row below: "v" "^" or " ".
ARROWS = """
o>o>o<o<o
^ ^ v   ^
o o o>o>o
^ ^   v  
o o o<o<o
^ ^ v   ^
o>o o>o o
^     v ^
o<o<o<o>o
"""


def cells():
    grid = [[None] * SIZE for _ in range(SIZE)]

    def fill(x, y, w, h, value):
        for j in range(y, y + h):
            for i in range(x, x + w):
                grid[j][i] = value

    rows = ARROWS.strip("\n").split("\n")
    for r in range(5):
        line = rows[2 * r]
        for c in range(5):
            fill(2 + 8 * c, 2 + 8 * r, 4, 4, POOL)
            if c < 4 and line[2 * c + 1] != " ":
                fill(6 + 8 * c, 2 + 8 * r, 4, 2, CHANNEL["E" if line[2 * c + 1] == ">" else "W"])
        if r < 4:
            below = rows[2 * r + 1]
            for c in range(5):
                if below[2 * c] != " ":
                    fill(2 + 8 * c, 6 + 8 * r, 2, 4, CHANNEL["S" if below[2 * c] == "v" else "N"])
    fill(0, 18, 2, 2, POOL)    # the way in from Seven Island's sea (west edge)
    fill(38, 18, 2, 2, POOL)   # the far end: the current to Birth Island
    for y in range(SIZE):
        for x in range(SIZE):
            if grid[y][x] is None:
                rock = ROCKS[((x // 2) * 3 + (y // 2) * 5) % 3 == 0]
                grid[y][x] = rock[(y % 2) * 2 + x % 2]
    return grid


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "map.bin").write_bytes(b"".join(struct.pack("<H", v) for row in cells() for v in row))
    (OUT / "border.bin").write_bytes(struct.pack("<4H", *ROCKS[0]))


if __name__ == "__main__":
    main()
