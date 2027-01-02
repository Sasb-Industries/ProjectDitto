#!/usr/bin/env python3
"""Olivine's lighthouse and Goldenrod's buildings: FireRed's where it has them, cut to Crystal's sizes, and
drawn in its manner where it has not. Writes art/city_*.png and the stamps in city.inc."""
import collections

from PIL import Image

import make_houses as mh
from make_trad import HERE, OUT, SHADOW, TIMBER2, Pic

lines = ["# Made by make_city.py: Olivine's lighthouse, Goldenrod.", ""]


def save(im, name, behind=1, foot_open=()):
    im = im.im if isinstance(im, Pic) else im
    im.save(HERE / "art" / f"city_{name}.png")
    lines.append(f"stamp city_{name}")
    for y in range(im.height // 16):
        lines.append(" ".join(f"+art:city_{name}@{x},{y}{'/o' if y < behind else ''}" for x in range(im.width // 16)))
    lines.append("")


def onto(im, rows):
    """The picture at the foot of a canvas `rows` cells high."""
    out = Image.new("RGBA", (im.width, rows * 16))
    out.paste(im, (0, rows * 16 - im.height))
    return out


def rows_out(im, a, b):
    out = Image.new("RGBA", (im.width, im.height - (b - a)))
    out.paste(im.crop((0, 0, im.width, a)), (0, 0))
    out.paste(im.crop((0, b, im.width, im.height)), (0, a))
    return out


# ------------------------------------------------ the lighthouse: 4 wide, 14 high, the lamp one row above
W = [(255, 255, 255), (231, 231, 239), (206, 206, 222), (173, 181, 206), (140, 148, 181)]
R = [(247, 140, 115), (222, 99, 90), (206, 82, 74), (173, 41, 41), (132, 33, 49)]
L = [(255, 255, 206), (255, 239, 123), (239, 198, 74)]
STEEL = [(206, 214, 231), (148, 156, 181), (99, 107, 140)]
GLASS = [(165, 222, 255), (99, 173, 239), (74, 123, 206)]


def round_band(p, x0, x1, y0, y1, tones):
    """Part of a round tower: lit from the left, darkest at the right."""
    w = x1 - x0
    for x in range(x0, x1 + 1):
        t = (x - x0) / w
        c = tones[1] if t < .08 else tones[0] if t < .34 else tones[1] if t < .58 else tones[2] if t < .78 else tones[3] if t < .93 else tones[4]
        p.box(x, y0, x, y1, c)
    p.box(x0, y0, x0, y1, OUT)
    p.box(x1, y0, x1, y1, OUT)


H = 15 * 16
p = Pic(64, H)
for y in range(66, H):  # the tower widens towards its foot
    t = (y - 66) / (H - 66)
    a = round(13 - 9 * t)
    band = (y - 66) // 29
    round_band(p, a, 63 - a, y, y, R if band % 2 else W)
    if (y - 66) % 29 == 0 and y > 66:
        p.box(a + 1, y, 62 - a, y, SHADOW)
for n, y in enumerate((74, 103, 132, 161, 190)):  # windows
    x = 27 if n % 2 == 0 else 33
    p.box(x, y + 1, x + 8, y + 13, OUT)
    p.box(x + 1, y, x + 7, y, OUT)
    p.box(x + 1, y + 1, x + 7, y + 12, GLASS[1])
    p.box(x + 1, y + 1, x + 7, y + 4, GLASS[2])
    p.box(x + 2, y + 9, x + 6, y + 11, GLASS[0])
    p.box(x + 4, y + 1, x + 4, y + 12, OUT)
round_band(p, 2, 61, H - 7, H - 1, STEEL + [STEEL[2]] * 2)  # the plinth
p.box(2, H - 8, 61, H - 8, OUT)
p.box(2, H - 1, 61, H - 1, OUT)
p.box(15, H - 24, 32, H - 1, OUT)  # the door, in the second column
p.box(16, H - 23, 31, H - 1, STEEL[1])
p.box(18, H - 20, 29, H - 1, OUT)
p.box(19, H - 19, 28, H - 1, GLASS[1])
p.box(19, H - 19, 28, H - 15, GLASS[2])
p.box(23, H - 19, 24, H - 1, OUT)
p.box(20, H - 9, 22, H - 4, GLASS[0])
p.box(25, H - 9, 27, H - 4, GLASS[0])
round_band(p, 8, 55, 58, 65, STEEL + [STEEL[2]] * 2)  # under the gallery
p.box(4, 52, 59, 58, OUT)
round_band(p, 4, 59, 53, 57, W)
for x in range(5, 60, 6):  # its railing
    p.box(x, 43, x, 52, STEEL[2])
p.box(4, 43, 59, 43, STEEL[0])
p.box(4, 44, 59, 44, STEEL[2])
p.box(4, 48, 59, 48, STEEL[1])
for y in range(24, 52):  # the lamp
    for x in range(16, 48):
        d = ((x - 31.5) / 13) ** 2 + ((y - 37) / 12) ** 2
        c = L[0] if d < .25 else L[1] if d < .6 else L[2] if d < 1 else GLASS[1]
        if y < 43 or x % 6 != 5:
            p.dot(x, y, c)
for x in (15, 23, 31, 32, 40, 48):
    p.box(x, 24, x, 42, OUT)
for y in range(8, 25):  # its cap
    t = (y - 8) / 16
    a = round(31 - 19 * t ** .8)
    round_band(p, a, 63 - a, y, y, R)
p.box(11, 24, 52, 25, OUT)
p.box(31, 1, 32, 8, OUT)
p.box(30, 3, 33, 5, STEEL[1])
save(p, "lighthouse")

# ------------------------------------------------ the Radio Tower: two wide above, four wide below, 12 high
D = [(148, 156, 189), (115, 123, 165), (90, 99, 140), (66, 74, 115)]
LIT = [(255, 239, 148), (247, 206, 82)]


def steel(p, x0, y0, x1, y1):
    p.box(x0, y0, x1, y1, OUT)
    p.box(x0 + 1, y0 + 1, x1 - 1, y1 - 1, D[1])
    p.box(x0 + 1, y0 + 1, x0 + 4, y1 - 1, D[0])
    p.box(x1 - 4, y0 + 1, x1 - 1, y1 - 1, D[2])
    p.box(x0 + 5, y0 + 1, x0 + 5, y1 - 1, OUT)
    p.box(x1 - 5, y0 + 1, x1 - 5, y1 - 1, OUT)


def floors(p, x0, x1, ys, step=8):
    for y in ys:
        p.box(x0, y, x1, y + 9, D[3])
        p.box(x0, y + 10, x1, y + 10, D[0])
        for x in range(x0 + 1, x1 - 4, step):
            p.box(x, y + 2, x + 5, y + 7, LIT[1])
            p.box(x, y + 2, x + 5, y + 4, LIT[0])
            p.box(x + 5, y + 2, x + 5, y + 7, (206, 148, 49))


H = 13 * 16
p = Pic(64, H)
steel(p, 0, 26, 33, H - 1)
steel(p, 32, 13 * 16 - 6 * 16 - 2, 63, H - 1)
for x0, y0 in ((0, 26), (32, H - 98)):  # roofs with their dishes
    p.box(x0, y0, x0 + 31, y0 + 11, OUT)
    p.box(x0 + 1, y0 + 1, x0 + 30, y0 + 9, W[3])
    p.box(x0 + 3, y0 + 3, x0 + 28, y0 + 7, W[1])
floors(p, 7, 26, range(41, H - 30, 16))
floors(p, 39, 56, range(H - 83, H - 24, 16))
p.box(15, 2, 17, 30, OUT)  # the mast
for y in range(4, 28, 4):
    p.box(16, y, 16, y + 1, R[2] if y // 4 % 2 else W[0])
p.box(9, 12, 23, 12, OUT)
p.box(11, 20, 21, 20, OUT)
p.box(15, 0, 17, 2, R[1])
p.box(42, H - 110, 53, H - 99, OUT)
p.box(43, H - 109, 52, H - 102, W[1])
p.box(45, H - 107, 50, H - 104, R[1])
p.box(13, H - 28, 34, H - 1, OUT)  # the entrance, in the second column
p.box(14, H - 27, 33, H - 20, R[2])
p.box(14, H - 27, 33, H - 26, R[1])
for x in (16, 20, 24, 28):
    p.box(x, H - 24, x + 2, H - 23, W[0])
p.box(16, H - 18, 31, H - 1, GLASS[1])
p.box(16, H - 18, 31, H - 13, GLASS[2])
p.box(18, H - 9, 21, H - 4, GLASS[0])
p.box(26, H - 9, 29, H - 4, GLASS[0])
p.box(23, H - 18, 24, H - 1, OUT)
save(rows_out(p.im, 41, 57), "radio", 0)

# ------------------------------------------------ Goldenrod: Saffron's houses in four widths
low = mh.clear_ground(mh.town("SaffronCity", 22, 18, 4, 4), 8, True)
door = mh.clear_ground(mh.town("SaffronCity", 17, 10, 4, 5), 8, True)
low = rows_out(low, 20, 36)
save(low, "low4")
save(mh.cut(low, [(24, 40)]), "low3")
save(mh.cut(low, [(16, 48)]), "low2")
one = door.crop((0, 0, 64, 80))  # one floor, with the door
one = rows_out(rows_out(one, 46, 62), 20, 36)
save(one, "door4")
save(door, "tall_door")
save(mh.clear_ground(mh.town("SaffronCity", 25, 10, 4, 5), 8, True), "tall")

# the Magnet Train's track: two rows, one cell, repeating
p = Pic(16, 32)
p.box(0, 4, 15, 23, (198, 181, 140))
for x, y in ((2, 11), (9, 14), (13, 17), (5, 18), (11, 9), (7, 12)):
    p.box(x, y, x + 1, y, (165, 148, 115))
for x in (1, 9):  # sleepers
    p.box(x, 5, x + 4, 22, TIMBER2)
    p.box(x, 5, x + 3, 21, (148, 99, 66))
for y in (7, 18):  # rails
    p.box(0, y, 15, y, W[1])
    p.box(0, y + 1, 15, y + 1, STEEL[1])
    p.box(0, y + 2, 15, y + 2, OUT)
save(p, "rails", 0)

# the Department Store: Celadon's, its left door and middle kept, one floor less
im = mh.clear_ground(mh.town("CeladonCity", 9, 5, 9, 11), 1)
im = im.crop((0, 0, im.width, im.getbbox()[3]))
full = Image.new("RGBA", (100, im.height))
full.paste(mh.cut(im.crop((0, 0, 144, 70)), [(50, 94)]), (0, 0))
full.paste(mh.cut(im.crop((0, 70, 144, im.height)), [(94, 138)]), (0, 70))
box = full.getbbox()
full = full.crop(box)
full = mh.cut(full, [(92, 92 + full.width - 96)])
full = full.crop((0, 0, 96, 162))  # without the fence's feet below it
full = rows_out(rows_out(full, 100, 116), 20, 22)
save(onto(rows_out(full, 100, 116), 8), "dept", 0)

# the Game Corner: Celadon's, narrowed on the left so that its arch stands over the third column
im = mh.clear_ground(mh.town("CeladonCity", 31, 17, 7, 6), 1)
for y in range(8):
    for x in range(im.width):
        im.putpixel((x, y), (0, 0, 0, 0))
im = im.crop(im.getbbox())
im = mh.cut(im, [(8, 8 + im.width - 96)])
save(onto(im, 5), "corner")

# the Bike Shop: Cerulean's, with less of its glass roof
im = mh.clear_ground(mh.town("CeruleanCity", 12, 23, 4, 7), 1)
im = im.crop((0, im.getbbox()[1], 64, im.getbbox()[3]))
save(onto(rows_out(im, 16, 16 + im.height - 64), 4), "bike", 0)
# the Day-Care: the same house, two cells longer
im = Image.open(HERE / "art" / "city_tall_door.png")
im = rows_out(im, 46, 62)
long = Image.new("RGBA", (96, 64))
long.paste(im.crop((0, 0, 48, 64)), (0, 0))
long.paste(im.crop((16, 0, 64, 64)).crop((16, 0, 48, 64)), (64, 0))
long.paste(im.crop((32, 0, 48, 64)), (48, 0))
save(long, "daycare")


# ------------------------------------------------ Goldenrod is one tileset: each family of buildings gets one palette
def colours_of(names):
    n = collections.Counter()
    for a in names:
        n.update(c[:3] for c in Image.open(HERE / "art" / f"city_{a}.png").convert("RGBA").get_flattened_data() if c[3])
    return n


def gap(a, b):
    """How different two colours look (redmean)."""
    m = (a[0] + b[0]) / 2
    return (2 + m / 256) * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + (2 + (255 - m) / 256) * (a[2] - b[2]) ** 2


def repaint(names, to):
    for a in names:
        f = HERE / "art" / f"city_{a}.png"
        im = Image.open(f).convert("RGBA")
        im.putdata([to[c[:3]] + (255,) if c[3] else (0, 0, 0, 0) for c in im.get_flattened_data()])
        im.save(f)


def reduce(names, limit=15):
    """Merge the colours that differ least until `limit` are left."""
    n = collections.Counter()
    to = {}
    for c, k in colours_of(names).items():
        d = mh.r.c24(mh.r.c15(c))
        to[c] = d
        n[d] += k
    while len(n) > limit:
        _, a, b = min((gap(a, b) * min(n[a], n[b]) ** .5, a, b) for a in n for b in n if n[a] >= n[b] and a != b)
        n[a] += n.pop(b)
        to = {c: a if d == b else d for c, d in to.items()}
    repaint(names, to)


def native(name):
    """The nearest colours in whichever palette of FireRed's outdoors suits the picture best."""
    g, used = mh.r.source("G"), colours_of([name])
    pals = [[tuple(c) for c in (g.prim if n < 6 else g.sec).pals[n][1:]] for n in range(7)]
    best = min(pals, key=lambda p: sum(k * min(gap(c, d) for d in p) for c, k in used.items()))
    repaint([name], {c: min(best, key=lambda d: gap(c, d)) for c in used})


reduce(["low4", "low3", "low2", "door4", "tall_door", "tall", "daycare"])
reduce(["dept"])
reduce(["lighthouse"])
reduce(["corner"])
# FireRed's rock and fences, off their grass and in one palette, to stand on any ground (rules_outdoor.py)
out = Image.new("RGBA", (16 * 7, 32))
for n, t in enumerate((0x68, 0x6A, 0xE7, 0xEE, 0xEF, 0xF4, 0xF5, 0x78, 0x7A)):
    im = mh.town_piece(t)
    out.paste(im, (n * 16, 0) if n < 7 else ((n - 7) * 16, 16))
save(out, "loose", 0)
for a in ("radio", "bike", "rails", "loose"):
    native(a)
(HERE / "city.inc").write_text("\n".join(lines))
