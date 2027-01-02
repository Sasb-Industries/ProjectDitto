#!/usr/bin/env python3
"""National Park's furniture, Ilex Forest's shrine and the Battle Tower. Writes art/park_*.png and park.inc.
The tower is FireRed's Trainer Tower, widened to Crystal's ten cells and two doors."""
import sys

from PIL import Image

from make_trad import HERE, OUT, SHADOW, TIMBER, TIMBER2, BOARD, BROWN, Pic

sys.path.insert(0, str(HERE.parent))
import retile_johto as r  # noqa: E402

lines = ["# Made by make_park.py: National Park, Ilex Forest's shrine, the Battle Tower.", ""]


def save(im, name, behind=0):
    im = im.im if isinstance(im, Pic) else im
    im.save(HERE / "art" / f"park_{name}.png")
    lines.append(f"stamp park_{name}")
    for y in range(im.height // 16):
        lines.append(" ".join(f"+art:park_{name}@{x},{y}{'/o' if y < behind else ''}" for x in range(im.width // 16)))
    lines.append("")


# a bench, seen from the front: 2x2; people walk over its foot row
p = Pic(32, 32)
p.box(1, 5, 30, 20, OUT)
for n, y in enumerate((6, 10)):      # back
    p.box(2, y, 29, y + 2, BOARD)
    p.box(2, y + 2, 29, y + 2, TIMBER)
p.box(2, 14, 29, 19, BOARD)          # seat
p.box(2, 16, 29, 16, TIMBER)
p.box(2, 19, 29, 19, TIMBER)
for x in (3, 26):
    p.box(x, 21, x + 2, 24, OUT)
    p.box(x + 1, 21, x + 1, 23, TIMBER2)
p.box(6, 21, 25, 22, SHADOW)
save(p, "bench")

# a bin and a drinking fountain
p = Pic(32, 16)
p.box(4, 3, 11, 14, OUT)
p.box(3, 2, 12, 4, OUT)
p.box(5, 3, 10, 3, (90, 99, 140))
p.box(5, 5, 10, 13, (148, 156, 189))
p.box(5, 5, 6, 13, (206, 214, 231))
p.box(9, 5, 10, 13, (115, 123, 165))
p.box(21, 4, 26, 14, OUT)
p.box(18, 2, 29, 6, OUT)
p.box(19, 3, 28, 5, (206, 214, 231))
p.box(21, 3, 26, 4, (99, 173, 239))
p.box(22, 7, 25, 13, (148, 156, 189))
p.box(22, 7, 22, 13, (206, 214, 231))
save(p, "bin")

# the flowerbed's frame: 10x2; FireRed's flowers go under it
p = Pic(160, 32)
STONE = [(206, 214, 231), (148, 156, 189), (115, 123, 165)]
for x0, y0, x1, y1 in ((0, 0, 159, 4), (0, 26, 159, 31), (0, 0, 4, 31), (155, 0, 159, 31)):
    p.box(x0, y0, x1, y1, OUT)
    p.box(x0 + 1, y0 + 1, x1 - 1, y1 - 1, STONE[1])
p.box(1, 1, 158, 1, STONE[0])
p.box(1, 27, 158, 27, STONE[0])
p.box(1, 30, 158, 30, STONE[2])
for x in range(16, 159, 16):
    p.box(x, 1, x, 3, STONE[2])
    p.box(x, 27, x, 30, STONE[2])
for y in (11, 19):
    p.box(1, y, 3, y, STONE[2])
    p.box(156, y, 158, y, STONE[2])
save(p, "bed")

# the shrine of the forest's guardian: one cell wide, two high, weathered wood on a stone foot
p = Pic(16, 32)
for y in range(3, 12):                # roof
    a = 7 - min(7, (y - 3) * 7 // 8)
    p.box(a, y, 15 - a, y, BROWN[1] if y % 3 else BROWN[2])
    p.dot(a, y, OUT), p.dot(15 - a, y, OUT)
p.box(7, 2, 8, 2, OUT)
p.box(0, 12, 15, 12, OUT)
p.box(0, 13, 15, 13, BROWN[3])
p.box(2, 14, 13, 25, OUT)             # the little house and its doors
p.box(3, 14, 12, 24, BOARD)
p.box(5, 16, 10, 24, TIMBER2)
p.box(5, 16, 7, 24, TIMBER)
p.box(7, 16, 8, 24, OUT)
p.box(3, 14, 12, 14, TIMBER2)
p.box(1, 26, 14, 30, OUT)
p.box(2, 27, 13, 29, (148, 156, 189))
p.box(2, 27, 13, 27, (206, 214, 231))
save(p, "shrine")

WATER = [(206, 222, 239), (82, 156, 231), (74, 123, 222), (49, 115, 198)]  # from the sea's own palette

# the fountain: Celadon's, off its lawn, over the middle of Crystal's four cells
f = r.paint([r.source("CeladonCity").pic(0x2CD + n) for n in range(12)], 3, 4).convert("RGBA")
lawn = {r.c24(c) for m in (1, 8, 9, 0x10, 0x11) for q in r.source("G").pic(m).flat() for c in q.px if c}
q, stack, gone = f.load(), [(x, y) for x in (0, 47) for y in range(64)], set()
while stack:
    x, y = stack.pop()
    if 0 <= x < 48 and 0 <= y < 64 and (x, y) not in gone and q[x, y][:3] in lawn:
        gone.add((x, y))
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
for x, y in gone:
    q[x, y] = (0, 0, 0, 0)
f = f.crop(f.getbbox())
out = Image.new("RGBA", (64, 64))
out.paste(f, (32 - f.width // 2, 32 - f.height // 2))
save(out, "fountain")

# a whirlpool, in the sea's own colours: a spiral of foam round a dark eye
import math  # noqa: E402
p = Pic(16, 16)
for y in range(16):
    for x in range(16):
        dx, dy = x - 7.5, (y - 7.5) * 1.25
        d = math.hypot(dx, dy)
        if d > 7.9:
            continue
        turn = (math.atan2(dy, dx) / (2 * math.pi) * 2 + d / 3.1) % 1
        p.dot(x, y, WATER[3] if d < 1.7 else WATER[0] if turn < .28 else WATER[1] if turn < .5 else WATER[2])
save(p, "whirl")

# the Battle Tower
W, H = 11, 9                          # the part of Seven Island's map around it, from column 53
cells = [int(v[:3], 16) for l in """
079 079 2A0 2A9 2AA 2AB 2AC 2AD 2A6 079 079
068 071 2A8 2B1 2B2 2B3 2B4 2B5 2AE 071 06A
0BB 287 2A0 2A1 2A2 2A3 2A4 2A5 2A6 071 0BA
071 28F 2A8 2A9 2AA 2AB 2AC 2AD 2AE 2AF 071
071 297 2B0 2B1 2B2 2B3 2B4 2B5 2B6 2B7 071
071 29F 2B8 2B9 2BA 2BB 2BC 2BD 2BE 2BF 071
0B3 2A7 2C0 2C1 2C2 2C3 2C4 2C5 2C6 2C7 0B2
079 079 079 079 2CB 2CC 2CD 079 079 079 079
009 008 001 001 2D3 2D4 2D5 001 008 009 068""".strip().split("\n") for v in l.split()]
g, t = r.source("G"), r.source("SeviiIslands67")
im = r.paint([(t if c >= 0x280 else g).pic(c) for c in cells], W, H).convert("RGBA")
around = {r.c24(c) for m in (0x71, 0x79, 0x68, 0x6A, 0xBA, 0xBB, 0xB2, 0xB3, 1, 8, 9) for q in g.pic(m).flat() for c in q.px if c}
around -= {(66, 74, 107), (123, 123, 132)}
px, stack, gone = im.load(), [(x, y) for x in range(W * 16) for y in (0, H * 16 - 1)] + \
    [(x, y) for y in range(H * 16) for x in (0, W * 16 - 1)], set()
while stack:
    x, y = stack.pop()
    if 0 <= x < W * 16 and 0 <= y < H * 16 and (x, y) not in gone and px[x, y][:3] in around:
        gone.add((x, y))
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
for x, y in gone:
    px[x, y] = (0, 0, 0, 0)
seen, stack = set(), [(W * 8, 60)]     # the tower itself, without the specks left of the grass
while stack:
    x, y = stack.pop()
    if 0 <= x < W * 16 and 0 <= y < H * 16 and (x, y) not in seen and px[x, y][3]:
        seen.add((x, y))
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
for y in range(H * 16):
    for x in range(W * 16):
        if (x, y) not in seen:
            px[x, y] = (0, 0, 0, 0)
im = im.crop(im.getbbox())
assert im.size == (124, 131), im.size


def joined(parts, h):
    out, x = Image.new("RGBA", (sum(p.width for p in parts), h)), 0
    for p in parts:
        out.paste(p, (x, 0))
        x += p.width
    return out


cut = lambda x0, y0, x1, y1: im.crop((x0, y0, x1, y1))
porch = joined([cut(49, 97, 62, 131)] + [cut(61, 97, 62, 131)] * 16 + [cut(62, 97, 75, 131)], 34)
wall = cut(0, 0, 124, 112)
for x in range(48, 76):                # the wall behind the porch
    wall.paste(wall.crop((16 + x % 16 + 8, 95, 17 + x % 16 + 8, 112)), (x, 95))
body = joined([wall.crop((0, 0, 74, 112)), wall.crop((50, 0, 124, 112))], 112)
tower = Image.new("RGBA", (160, 160))
for y in range(-29, 0):                # more floors: they repeat every 24 pixels
    tower.paste(body.crop((0, y % 24 + 0, 148, y % 24 + 1)), (6, y + 29))
tower.alpha_composite(body, (6, 29))
tower.alpha_composite(porch, (80 - porch.width // 2, 126))
save(tower, "tower")
(HERE / "park.inc").write_text("\n".join(lines))
