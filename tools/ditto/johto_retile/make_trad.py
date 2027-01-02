#!/usr/bin/env python3
"""Johto's old buildings (Violet, Ecruteak), drawn in FireRed's manner: light from the top left, FireRed's
slate outline, roofs striped like Pewter's and the Fighting Dojo's.

Writes art/trad_*.png and the stamps in trad.inc. Houses stand on 3 rows, 'put' them one row above.
"""
from pathlib import Path

from PIL import Image

HERE = Path(__file__).resolve().parent
OUT, SHADOW = (66, 74, 107), (123, 123, 132)
WALL, WALL2, WALL3 = (247, 239, 222), (222, 214, 189), (181, 173, 156)
TIMBER, TIMBER2, BOARD = (148, 99, 57), (107, 66, 49), (198, 156, 90)
GLASS = (82, 90, 123)
BROWN = [(198, 156, 115), (165, 115, 82), (140, 90, 66), (107, 66, 57)]  # light, main, line, dark
CHAR = [(148, 140, 140), (115, 107, 115), (90, 82, 99), (66, 57, 74)]
GOLD = [(255, 231, 132), (231, 189, 74), (206, 148, 49), (165, 107, 41)]
lines = ["# Made by make_trad.py: Violet's and Ecruteak's old buildings.", ""]


class Pic:
    def __init__(self, w, h):
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.px, self.w, self.h = self.im.load(), w, h

    def dot(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[x, y] = c + (255,)

    def box(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.dot(x, y, c)

    def roof(self, x0, x1, y0, y1, tones, top, ridge=True):
        """A hipped roof from ridge row y0 to eave row y1, x0..x1 at the eave, `top` pixels in at the ridge."""
        light, main, line, dark = tones
        n = y1 - y0
        for y in range(y0, y1 + 1):
            t = (y - y0) / n
            inset = round(top * (1 - t) ** 1.7)
            a, b = x0 + inset, x1 - inset
            for x in range(a, b + 1):
                c = line if (y - y0) % 4 == 3 else main
                if x < a + 5:  # the lit hip and the one in shade
                    c = light if (y - y0) % 4 != 3 else main
                elif x > b - 5:
                    c = line if (y - y0) % 4 != 3 else dark
                elif (y - y0) % 4 == 0 and (x + (y - y0) // 4 * 4) % 8 < 4:
                    c = light
                self.dot(x, y, c)
            for x in (a, b):
                self.dot(x, y, OUT)
            if x0 + 5 <= a + 5 < b - 5:
                self.dot(a + 5, y, line)
                self.dot(b - 5, y, dark)
        a, b = x0 + top, x1 - top
        if ridge:
            self.box(a - 1, y0 - 2, b + 1, y0 - 2, OUT)
            self.box(a - 1, y0 - 1, b + 1, y0, light)
            self.box(a - 1, y0 + 1, b + 1, y0 + 1, dark)
            for x in (a - 2, b + 2):
                self.box(x, y0 - 1, x, y0 + 1, OUT)
        # the eave: a pale edge, curling up at its ends
        self.box(x0, y1 - 1, x1, y1 - 1, WALL2)
        self.box(x0, y1, x1, y1, dark)
        self.box(x0 + 1, y1 + 1, x1 - 1, y1 + 1, OUT)
        for x, d in ((x0, 1), (x1, -1)):
            self.dot(x, y1 - 2, WALL2)
            self.dot(x, y1 - 3, OUT)
            self.dot(x, y1, OUT)
            self.dot(x + d, y1 - 2, WALL2)

    def wall(self, x0, x1, y0, y1, door=None, windows=(), base=True):
        """Plaster between posts, over a skirting of boards. y0 is right under an eave, so in its shade."""
        self.box(x0, y0, x1, y1, WALL)
        self.box(x0, y0, x1, y0 + 1, WALL3)
        self.box(x0, y0 + 2, x1, y0 + 2, WALL2)
        if base:
            self.box(x0, y1 - 4, x1, y1 - 1, BOARD)
            self.box(x0, y1 - 5, x1, y1 - 5, TIMBER)
            for x in range(x0 + 3, x1, 4):
                self.box(x, y1 - 4, x, y1 - 1, TIMBER)
        for x in (x0 + 1, x1 - 2):
            self.box(x, y0, x + 1, y1, TIMBER)
        self.box(x0, y0, x0, y1, OUT)
        self.box(x1, y0, x1, y1, OUT)
        self.box(x0, y1, x1, y1, OUT)
        for x in windows:
            self.box(x, y0 + 3, x + 6, y0 + 8, TIMBER2)
            self.box(x + 1, y0 + 4, x + 5, y0 + 7, GLASS)
            for k in (2, 4):
                self.box(x + k, y0 + 4, x + k, y0 + 7, BOARD)
        if door is not None:
            self.box(door, y1 - 14, door + 15, y1, OUT)
            self.box(door + 1, y1 - 13, door + 14, y1 - 1, TIMBER2)
            for a in (door + 2, door + 8):
                self.box(a, y1 - 12, a + 5, y1 - 1, BOARD)
                self.box(a + 1, y1 - 12, a + 1, y1 - 1, TIMBER)
                self.box(a + 4, y1 - 12, a + 4, y1 - 1, TIMBER)
                self.box(a, y1 - 7, a + 5, y1 - 7, TIMBER2)
            self.dot(door + 7, y1 - 6, GOLD[0])
            self.dot(door + 8, y1 - 6, GOLD[0])

    def save(self, name, behind=1):
        """Stamp and picture. The top `behind` rows hang over the cells behind the building."""
        self.im.save(HERE / "art" / f"trad_{name}.png")
        lines.append(f"stamp trad_{name}")
        for y in range(self.h // 16):
            lines.append(" ".join(f"+art:trad_{name}@{x},{y}{'/o' if y < behind else ''}" for x in range(self.w // 16)))
        lines.append("")


def house(name, cells, door):
    w = cells * 16
    p = Pic(w, 64)
    p.wall(3, w - 4, 43, 63, None if door is None else door * 16,
           [x for x in range(10, w - 16, 15 if cells == 4 else 17) if door is None or not door * 16 - 9 < x < door * 16 + 18])
    p.roof(0, w - 1, 11, 42, BROWN, 7)
    p.save(name)


house("house", 4, 1)
house("house_blind", 4, None)
house("hall", 6, 2)

p = Pic(64, 48)  # on two rows
p.wall(3, 60, 27, 47, 16, (40,))
p.roof(0, 63, 8, 26, BROWN, 6)
p.save("house_low")

# Sprout Tower: three storeys and a great roof, one row over its 5
p = Pic(64, 96)
p.wall(5, 58, 76, 95, 16, (40,))
p.roof(0, 63, 66, 75, BROWN, 4, False)
p.wall(8, 55, 55, 65, None, (14, 28, 43), False)
p.roof(2, 61, 45, 54, BROWN, 4, False)
p.wall(10, 53, 35, 44, None, (15, 28, 42), False)
p.roof(3, 60, 12, 34, BROWN, 12)
p.box(31, 1, 32, 10, GOLD[1])
for y in (2, 5, 8):
    p.box(29, y, 34, y, GOLD[2])
p.dot(31, 0, GOLD[0])
p.save("sprout")

# Tin Tower: storey upon storey out of the top of the map, trimmed in gold
p = Pic(64, 128)
p.wall(5, 58, 110, 127, 16, (41,))
eave = 109
for n in range(8):
    a = n * 3 // 4
    p.roof(a, 63 - a, eave - 7, eave, BROWN, 3, False)
    p.box(a + 1, eave - 1, 62 - a, eave - 1, GOLD[1])
    top = eave - 8
    p.wall(6 + a, 57 - a, max(top - 7, 0) if top > 0 else 0, max(top, 0), None, (), False)
    for x in (14, 28, 42):
        p.box(x, top - 5, x + 6, top - 1, TIMBER2)
        p.box(x + 1, top - 4, x + 5, top - 2, GLASS)
    eave = top - 8
p.save("tin", 0)

# Burned Tower: the same house, its roof fallen in
p = Pic(64, 80)
p.wall(3, 60, 59, 79, 16, (40,))
p.roof(0, 63, 27, 58, CHAR, 7)
hole = [(20, 30, 44), (18, 33, 47), (21, 36, 49), (17, 39, 46), (22, 42, 50), (19, 45, 44), (24, 48, 42)]
for a, y, b in hole:
    for yy in range(y, y + 3):
        p.box(a, yy, b, yy, (41, 33, 49))
        p.dot(a - 1, yy, CHAR[3])
        p.dot(b + 1, yy, CHAR[0])
for a, y, b in hole[1::2]:
    p.box(a + 5, y, a + 6, y + 5, TIMBER2)
    p.box(b - 9, y - 3, b - 8, y + 2, TIMBER2)
for x, y in ((8, 61), (9, 62), (10, 61), (48, 60), (49, 61), (50, 62), (51, 61), (36, 60), (37, 61)):
    p.box(x, y, x, y + 3, CHAR[1])
p.save("burned")
(HERE / "trad.inc").write_text("\n".join(lines))
