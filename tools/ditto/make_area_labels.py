#!/usr/bin/env python3
"""Project Ditto: draws graphics/pokedex/area_labels.png, the small signs on the Pokedex area
screen: MORN, DAY, NIGHT, the region names and the up/down arrows, one 32x16 frame each."""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
FONT = {  # 5 rows per letter
    "A": ("010", "101", "111", "101", "101"), "D": ("110", "101", "101", "101", "110"),
    "E": ("111", "100", "110", "100", "111"), "G": ("011", "100", "101", "101", "011"),
    "H": ("101", "101", "111", "101", "101"), "I": ("111", "010", "010", "010", "111"),
    "J": ("001", "001", "001", "101", "010"), "K": ("101", "101", "110", "101", "101"),
    "M": ("10001", "11011", "10101", "10001", "10001"), "N": ("1001", "1101", "1111", "1011", "1001"),
    "O": ("010", "101", "101", "101", "010"), "R": ("110", "101", "110", "101", "101"),
    "S": ("011", "100", "010", "001", "110"), "T": ("111", "010", "010", "010", "010"),
    "V": ("101", "101", "101", "101", "010"), "Y": ("101", "101", "010", "010", "010"),
}
LABELS = ["MORN", "DAY", "NIGHT", "HOENN", "KANTO", "JOHTO", "SEVII", None]
CLEAR, EDGE, FILL, TEXT = 0, 1, 2, 3


def main():
    im = Image.new("P", (32, 16 * len(LABELS)), CLEAR)
    im.putpalette([255, 0, 255, 40, 40, 56, 255, 222, 74, 40, 40, 56] + [0] * 36)
    px = im.load()
    for n, label in enumerate(LABELS):
        top = n * 16
        width = 14 if label is None else 32
        for y in range(2, 14):
            for x in range(width):
                corner = x in (0, width - 1) and y in (2, 13)
                if not corner:
                    px[x, top + y] = EDGE if x in (0, width - 1) or y in (2, 13) else FILL
        if label is None:  # up and down arrows
            for row, (a, b) in enumerate(((6, 7), (5, 8), (4, 9))):
                for x in range(a, b + 1):
                    px[x, top + 4 + row] = TEXT
                    px[x, top + 11 - row] = TEXT
            continue
        glyphs = [FONT[c] for c in label]
        x = (32 - (sum(len(g[0]) + 1 for g in glyphs) - 1)) // 2
        for g in glyphs:
            for y, row in enumerate(g):
                for dx, bit in enumerate(row):
                    if bit == "1":
                        px[x + dx, top + 5 + y] = TEXT
            x += len(g[0]) + 1
    im.save(ROOT / "graphics/pokedex/area_labels.png", bits=4)


if __name__ == "__main__":
    main()
