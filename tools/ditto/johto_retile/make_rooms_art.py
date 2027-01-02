#!/usr/bin/env python3
"""Pieces for rooms that Crystal needs and FireRed has no metatile for, cut from FireRed's own or drawn in
its colours. Writes art/rooms.png, one row of cells each:

  row 0  0,1  a doormat two cells wide (see-through around it; 'floor+art:rooms@0,0/u')
         2    a doormat one cell wide
         3    a flight of stairs going up, straight on, one cell (goes into the top of a wall)
         4    stairs going down in the floor, one cell
         5    a hole in the floor        6  a ladder up on a wall       7  a ladder down in the floor
  rows 1-3    a dividing wall one cell wide, seen from above, for the three house walls of KantoBuilding
              (columns 0 olive, 1 green, 2 grey): top cell, middle cell (repeat), bottom cell with the face
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import retile_johto as r

B = r.source("B")


def px(rows):
    return r.paint([B.pic(t) for row in rows for t in row], len(rows[0]), len(rows)).convert("RGBA")


out = Image.new("RGBA", (16 * 8, 16 * 4), (0, 0, 0, 0))
d = ImageDraw.Draw(out)

# mats
mat = px([[0x12, 0x13, 0x14], [0x1A, 0x1B, 0x1C]])
plain = px([[0x01] * 3, [0x08] * 3])
blank = B.pic(0x01)
# what differs from the floor and the dark, in the middle cell, gives the rows; the rim's colour gives the sides
rows = [y for y in range(32) if mat.getpixel((24, y)) != plain.getpixel((24, y))]
rim = mat.getpixel((24, rows[0]))
box = [(x, y) for y in rows for x in range(48) if mat.getpixel((x, y)) == rim]
x1 = max(p[0] for p in box)
x0 = 47 - x1  # the left rim is the colour of the floor's joints, so mirror the right one
y0, y1 = min(p[1] for p in box), max(p[1] for p in box)
whole = mat.crop((x0, y0, x1 + 1, y1 + 1))
w, h = whole.size


def narrow(width):
    im = Image.new("RGBA", (width, h))
    half = width // 2
    im.paste(whole.crop((0, 0, half, h)), (0, 0))
    im.paste(whole.crop((w - (width - half), 0, w, h)), (half, 0))
    return im


mid = whole.crop((w // 2, 0, w // 2 + 1, h))
two = Image.new("RGBA", (30, h))
for x in range(30):
    two.paste(mid, (x, 0))
two.paste(whole.crop((0, 0, 10, h)), (0, 0))
two.paste(whole.crop((w - 10, 0, w, h)), (20, 0))
top = max(0, 16 - h)
out.paste(two.crop((0, 0, 30, min(h, 16))), (1, top))
out.paste(narrow(14).crop((0, 0, 14, min(h, 16))), (33, top))

# stairs, in the colours of B:017 and B:01E
gold = [(255, 239, 148), (231, 206, 99), (181, 148, 41), (123, 99, 41)]
dark, shade = (82, 82, 99), (123, 123, 132)


def box_at(cx, cy, *parts):
    for (a, b, c, e), col in parts:
        d.rectangle([cx * 16 + a, cy * 16 + b, cx * 16 + c, cy * 16 + e], fill=col)


box_at(3, 0, ((0, 0, 15, 15), dark))
for n in range(5):
    y = 15 - 3 * n
    inset = n // 2
    tone = gold[min(n // 2 + 1, 3)]
    box_at(3, 0, ((1 + inset, y - 2, 14 - inset, y - 1), gold[min(n // 2, 2)]), ((1 + inset, y, 14 - inset, y), tone))
box_at(4, 0, ((0, 0, 15, 15), dark), ((1, 1, 14, 14), (49, 49, 66)))
for n in range(4):
    box_at(4, 0, ((2, 13 - 3 * n - 1, 13, 13 - 3 * n), gold[min(n, 3)]), ((2, 13 - 3 * n + 1, 13, 13 - 3 * n + 1), gold[3]))
box_at(5, 0, ((1, 2, 14, 13), dark), ((2, 3, 13, 12), (24, 24, 41)))
box_at(7, 0, ((1, 1, 14, 14), dark), ((2, 2, 13, 13), (24, 24, 41)))
for cx in (6, 7):
    lo, hi = (0, 15) if cx == 6 else (2, 13)
    box_at(cx, 0, ((4, lo, 5, hi), gold[1]), ((10, lo, 11, hi), gold[1]), ((6, lo, 6, hi), gold[3]), ((12, lo, 12, hi), gold[3]))
    for y in range(lo + 1, hi, 4):
        box_at(cx, 0, ((4, y, 11, y), gold[0]), ((4, y + 1, 11, y + 1), gold[2]))

# dividing walls: the white cap of the wall, run down the room, and the wall's face at its foot
for n, (upper, lower) in enumerate(((0x20, 0x28), (0xAE, 0xB0), (0x10B, 0x110))):
    face = px([[upper], [lower]])
    cap, line = face.getpixel((8, 1)), face.getpixel((8, 4))
    edge = (115, 115, 123)
    for cy in (1, 2, 3):
        box_at(n, cy, ((0, 0, 15, 15), edge), ((1, 0, 14, 15), cap), ((13, 0, 14, 15), line))
    foot = Image.new("RGBA", (16, 12))
    foot.paste(face.crop((0, 4, 16, 9)), (0, 0))
    foot.paste(face.crop((0, 25, 16, 32)), (0, 5))
    out.paste(foot, (n * 16, 3 * 16 + 4))
    box_at(n, 3, ((0, 3, 15, 3), edge), ((0, 4, 0, 15), edge), ((15, 4, 15, 15), edge))
out.save(Path(__file__).resolve().parent / "art" / "rooms.png")
print(w, h)
