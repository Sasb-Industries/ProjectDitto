#!/usr/bin/env python3
"""Project Ditto: the Pokedex's added DATA tab and TYPE CHART menu entry.

Draws graphics/pokedex/data_tab.png (4x2 tiles) and type_chart_item.png (9x2 tiles) in the
letter style and palette of menu.png, and rewrites the two tilemaps that show them:
screen_select_bar_main.bin (AREA, CRY, SIZE, DATA, CANCEL) and start_menu_main.bin (with
TYPE CHART above CLOSE POKeDEX). The tiles load at tile 256 (DATA_TAB_TILE in src/pokedex.c).
Run from anywhere; it is safe to run again."""
import struct
from pathlib import Path
from PIL import Image

DIR = Path(__file__).resolve().parents[2] / "graphics/pokedex"
FIRST_TILE = 256

GLYPHS = {
    "D": ["####.", "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", "####."],
    "A": [".###.", "#...#", "#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"],
    "T": ["#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."],
    "Y": ["#...#", "#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#..", "..#.."],
    "P": ["####.", "#...#", "#...#", "#...#", "####.", "#....", "#....", "#....", "#...."],
    "E": ["#####", "#....", "#....", "#....", "####.", "#....", "#....", "#....", "#####"],
    "C": [".####", "#....", "#....", "#....", "#....", "#....", "#....", "#....", ".####"],
    "H": ["#...#", "#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#", "#...#"],
    "R": ["####.", "#...#", "#...#", "#...#", "####.", "#.#..", "#..#.", "#..#.", "#...#"],
}


def draw(im, text, x, y, ink, shadow):
    for ch in text:
        if ch == " ":
            x += 4
            continue
        dots = {(x + i, y + j) for j, row in enumerate(GLYPHS[ch]) for i, c in enumerate(row) if c == "#"}
        for px, py in dots:
            for sx, sy in ((px + 1, py), (px, py + 1), (px + 1, py + 1)):
                if (sx, sy) not in dots:
                    im.putpixel((sx, sy), shadow)
        for p in dots:
            im.putpixel(p, ink)
        x += 7


def blank(menu, tile, width):
    """A width-tile strip made of one of menu.png's two-tile-high fill columns."""
    x, y = (tile % 16) * 8, (tile // 16) * 8
    column = menu.crop((x, y, x + 8, y + 16))
    im = Image.new("P", (width * 8, 16))
    im.putpalette(menu.getpalette())
    for i in range(width):
        im.paste(column, (i * 8, 0))
    return im


def main():
    menu = Image.open(DIR / "menu.png")

    data = blank(menu, 0x21, 4)
    draw(data, "DATA", 3, 4, 0xF, 0xD)
    data.save(DIR / "data_tab.png")

    item = blank(menu, 0xFF, 9)
    for i in range(9):  # tile 0xFF is plain; only its top half is used for the second row
        item.paste(item.crop((i * 8, 0, i * 8 + 8, 8)), (i * 8, 8))
    draw(item, "TYPE CHART", 0, 3, 0x9, 0x5)
    item.save(DIR / "type_chart_item.png")

    def tab(letters):
        top = [0x2020] + letters + [0x2420]
        return top, [t + 0x10 for t in top]

    tabs = [tab([0x2022, 0x2023, 0x2024]), tab([0x2027, 0x2028, 0x2029]), tab([0x202C, 0x202D, 0x202E])]
    new = [0x2000 | (FIRST_TILE + i) for i in range(8)]
    tabs.append(([0x2020] + new[:4] + [0x2420], [0x2030] + new[4:] + [0x2430]))
    cancel = [0x2047, 0x2048, 0x2049, 0x204A, 0x204B, 0x204C, 0x2447]
    tabs.append((cancel, [t + 0x10 for t in cancel]))

    path = DIR / "screen_select_bar_main.bin"
    old = struct.unpack("<96H", path.read_bytes())
    rows = [[0x204F], [0x204F]]
    for top, bottom in tabs:
        rows[0] += top
        rows[1] += bottom
    for r in range(2):
        rows[r] += [0x204F] + list(old[r * 32 + 30:r * 32 + 32])
        assert len(rows[r]) == 32
    path.write_bytes(struct.pack("<96H", *rows[0], *rows[1], *old[64:]))

    path = DIR / "start_menu_main.bin"
    words = list(struct.unpack("<384H", path.read_bytes()))  # 12 rows of 32
    if not any(words[10 * 32:]):  # not yet added: the last two rows are still empty
        item_rows = []
        for r, src in ((0, 7), (1, 8)):  # the CLOSE POKeDEX rows, for their border
            row = words[src * 32:(src + 1) * 32]
            row[18:29] = [0x20FF] * 11  # the columns between the two border tiles
            row[18:27] = [0x2000 | (FIRST_TILE + r * 9 + i) for i in range(9)]
            item_rows += row
        words = words[:7 * 32] + item_rows + words[7 * 32:10 * 32]
        path.write_bytes(struct.pack("<384H", *words))


if __name__ == "__main__":
    main()
