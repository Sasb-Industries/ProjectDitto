#!/usr/bin/env python3
"""Johto's gyms in FireRed's tiles. Writes art/gyms.png and the eight drawings, from Crystal's floor plans.

Azalea: Celadon's greenhouse.  Goldenrod: planters on pink tiles.  Violet: a hall with pits, sky blue floor.
Blackthorn: Lance's teal hall over lava.  Mahogany: Seafoam's ice.  Olivine: Pewter's rocks.  And the Bike Shop.
"""
import sys
from pathlib import Path

import make_rooms_art as m
from make_lab_art import cut, px
from PIL import Image, ImageDraw

r = m.r
here = Path(__file__).resolve().parent
INK, GREY, MID, PALE, WHITE = (82, 82, 99), (123, 123, 123), (173, 173, 165), (214, 214, 206), (255, 255, 255)
Ce, G, Pw, Bk, LG = (r.source(n) for n in ("CeladonGym", "G", "PewterGym", "BikeShop", "PokemonLeague"))
N = 24
out = Image.new("RGBA", (16 * N, 32), (0, 0, 0, 0))
ALIAS = []


def put(im, c, *names):
    out.paste(im, (c * 16, 0))
    for n, a in enumerate(names):
        ALIAS.append(f"alias {a} = art:gyms@{c + n},0")
        if im.height > 16:
            ALIAS.append(f"alias {a}_ = art:gyms@{c + n},1")


# a round bush of Celadon's, one cell
grass = [px(Ce, [[t]]) for t in (0x281, 0x282, 0x289, 0x28A)]
two = px(Ce, [[0x2BA], [0x2BE]])
bush = cut(two.crop((0, 8, 16, 24)), *grass)
put(bush, 0, "bush")
bloom = bush.copy()
d = ImageDraw.Draw(bloom)
for x, y in ((3, 4), (10, 3), (6, 8), (12, 9)):
    d.rectangle([x, y, x + 1, y + 1], fill=(231, 90, 82))
    d.point((x, y), fill=(255, 206, 148))
put(bloom, 1, "bloom")
put(cut(px(Ce, [[0x2B6]]), *grass), 2, "flower")


tree = cut(px(G, [[0x0E, 0x0F], [0x1E, 0x1F], [0x26, 0x27]]), *[px(G, [[t]]) for t in (1, 8, 0x10)])
tree.save(here / "art" / "bigtree.png")


def planter(top):
    im = Image.new("RGBA", (16, 16))
    d = ImageDraw.Draw(im)
    d.rectangle([0, 8, 15, 15], fill=INK)
    d.rectangle([1, 9, 14, 14], fill=(206, 173, 90))
    d.line([1, 9, 14, 9], fill=(239, 222, 148))
    d.line([1, 14, 14, 14], fill=(148, 115, 57))
    im.alpha_composite(top.crop((0, 0, 16, 12)), (0, 0))
    return im


put(planter(bush), 3, "box")
put(planter(bloom), 4, "boxf")
# the far edge of a pit: the floor's face, then darkness
pit = Image.new("RGBA", (16, 16), (0, 0, 0, 255))
d = ImageDraw.Draw(pit)
for y0, y1, c in ((0, 0, WHITE), (1, 4, (173, 181, 206)), (5, 5, INK), (6, 9, (57, 57, 82))):
    d.rectangle([0, y0, 15, y1], fill=c)
for x in (3, 11):
    d.line([x, 1, x, 4], fill=(123, 123, 148))
for x in range(16):
    for y in (10, 11, 12):
        if (x + y) % 2 or y == 10:
            pit.putpixel((x, y), (57, 57, 82, 255) if y < 12 else (0, 0, 0, 255))
put(pit, 5, "pit")


def block(emblem=False):
    im = Image.new("RGBA", (16, 16))
    d = ImageDraw.Draw(im)
    d.rectangle([0, 0, 15, 15], fill=INK)
    d.rectangle([1, 1, 14, 10], fill=PALE)
    d.line([1, 1, 14, 1], fill=WHITE), d.line([1, 1, 1, 10], fill=WHITE)
    d.rectangle([1, 11, 14, 14], fill=GREY)
    d.line([1, 11, 14, 11], fill=MID)
    if emblem:  # a blue feather
        d.polygon([(4, 8), (5, 4), (10, 2), (11, 3), (9, 7)], fill=(82, 156, 231), outline=(49, 115, 198))
        d.line([3, 9, 9, 4], fill=WHITE)
    else:
        d.rectangle([4, 4, 11, 7], outline=MID)
    return im


put(block(), 6, "block")
put(block(True), 7, "perch")
# lava: FireRed's sea in the colours of fire
sea = px(G, [[0x12B]])
ramp = [(255, 206, 90), (247, 140, 66), (231, 99, 49), (198, 66, 41)]
tones = sorted({p[:3] for p in sea.get_flattened_data()}, key=sum, reverse=True)
lava = sea.copy()
lava.putdata([ramp[min(3, tones.index(p[:3]))] + (255,) for p in sea.get_flattened_data()])
put(lava, 8, "lava")
lip = lava.copy()
d = ImageDraw.Draw(lip)
for y0, y1, c in ((0, 0, PALE), (1, 3, GREY), (4, 4, INK), (5, 5, (148, 49, 41))):
    d.rectangle([0, y0, 15, y1], fill=c)
for x in (5, 13):
    d.line([x, 1, x, 3], fill=INK)
put(lip, 9, "lavatop")
rock = cut(px(Pw, [[0x2A3]]), px(Pw, [[0x294]]))
put(rock, 10, "rock")
for c, base, name in ((11, lava, "sunk"), (12, lip, "sunktop")):
    s = base.copy()
    s.alpha_composite(rock.crop((0, 0, 16, 14)), (0, 2))
    ImageDraw.Draw(s).line([2, 15, 13, 15], fill=(255, 206, 90))
    put(s, c, name)
# steps up to Jasmine, two wide
steps = Image.new("RGBA", (32, 16))
d = ImageDraw.Draw(steps)
for k in range(4):
    d.rectangle([0, k * 4, 31, k * 4 + 2], fill=(PALE, PALE, MID, MID)[k])
    d.line([0, k * 4 + 3, 31, k * 4 + 3], fill=INK)
    d.line([0, k * 4, 31, k * 4], fill=WHITE)
d.line([0, 0, 0, 15], fill=INK), d.line([31, 0, 31, 15], fill=INK)
put(steps, 13, "stepl", "stepr")
# the light barrier along the walls: steel posts
post = Image.new("RGBA", (16, 16), INK)
d = ImageDraw.Draw(post)
for y in (0, 8):
    d.rectangle([2, y, 13, y + 6], fill=MID)
    d.line([2, y, 13, y], fill=WHITE), d.line([2, y + 6, 13, y + 6], fill=GREY)
    d.rectangle([6, y + 2, 9, y + 4], fill=(206, 90, 82))
put(post, 15, "post")
tile = [px(Bk, [[t]]) for t in (0x29D, 0x29E, 0x29F, 0x2A3)]
shop = [px(Bk, [[t]]) for t in (0x298, 0x293)]
mid = Image.new("RGBA", (16, 16))
mid.paste(shop[0].crop((0, 8, 16, 16)), (0, 0)), mid.paste(shop[0].crop((0, 8, 16, 16)), (0, 8))
put(mid, 16, "counter")
marble = [px(LG, [[t]]) for t in (0x310, 0x311, 0x317, 0x318)]
put(cut(px(m.B, [[0x241], [0x249]]), px(m.B, [[8]])), 17, "statue")
put(cut(px(LG, [[0x370], [0x378]]), *marble), 18, "horn")
one = Image.new("RGBA", (16, 16))
one.paste(steps.crop((0, 0, 8, 16)), (0, 0)), one.paste(steps.crop((24, 0, 32, 16)), (8, 0))
put(one, 19, "steps")
fw = Image.new("RGBA", (16, 16))
fu = r.source("FuchsiaGym")
fw.paste(px(fu, [[0x287]]).crop((0, 0, 16, 8)), (0, 0)), fw.paste(px(fu, [[0x28F]]).crop((0, 8, 16, 16)), (0, 8))
put(fw, 20, "gwall")
green = Image.new("RGBA", (16, 16))
green.paste(px(Ce, [[0x283]]).crop((0, 0, 16, 7)), (0, 0)), green.paste(px(Ce, [[0x28C]]).crop((0, 7, 16, 16)), (0, 7))
put(green, 21, "glass")
bwall = Image.new("RGBA", (16, 16))
bwall.paste(px(Bk, [[0x286]]).crop((0, 0, 16, 8)), (0, 0)), bwall.paste(px(Bk, [[0x296]]).crop((0, 0, 16, 8)), (0, 8))
put(bwall, 22, "bwall")
out.save(here / "art" / "gyms.png")
(here / "gyms.inc").write_text("# Made by make_gyms.py.\n" + "\n".join(ALIAS) + "\n")

W = ["alias w0 = q(PokemonLeague:284,PokemonLeague:284,PokemonLeague:285,PokemonLeague:285)",
     "alias w1 = q(PokemonLeague:286,PokemonLeague:286,PokemonLeague:287,PokemonLeague:287)"]


def draw(name, set_, words, cell, extra=()):
    c = r.Crystal(name)
    g = [[c.cells[y * c.w + x] & 0x3FF for x in range(c.w)] for y in range(c.h)]
    rows = [" ".join(cell(x, y, g[y][x], g) for x in range(c.w)) for y in range(c.h)]
    text = [f"# Made by make_gyms.py from Crystal's plan. {words[0]}", f"set {set_}", "primary Building", "include rooms", "include gyms"]
    (here / f"{name}.txt").write_text("\n".join(text + list(words[1:]) + list(extra) + ["at 0 0"] + rows) + "\n")


def common(x, y, k, g):
    left = x == 0 or g[y][x - 1] != k
    return {0x04: "f+matl/u" if left else "f+matr/u", 0x12: "f+matl/u" if left else "f+matr/u",
            0x18: "f+statue/u", 0x19: "f+statue_/u"}.get(k)


def azalea(x, y, k, g):
    f = "CeladonGym:281" if (x * 7 + y * 5) % 11 else "CeladonGym:282"
    if y == 0:
        return "glass"
    lawn = k in range(0x0A, 0x0E)
    sand = not lawn
    near = [g[j][i] for i, j in ((x - 1, y), (x + 1, y)) if 0 <= i < 10]
    if k in (5, 6):
        sand = y >= 12 and x not in (0, 1, 8, 9) or 3 in near and 4 <= y <= 9
        return ("f" if sand else "CeladonGym:281") + ("+bloom/u" if k == 5 else "+bush/u")
    if 0x1E <= k <= 0x21:
        return f"CeladonGym:281+big{k - 0x1E + 2}/u"
    if y == 5 and x in (4, 5):
        return f"CeladonGym:281+big{x - 4}/u"
    return common(x, y, k, g) or (f if lawn else "f")


draw("AzaleaGym", "GymBug", ["Celadon's greenhouse, gone wild.", "alias f = CeladonGym:2A5"] +
     [f"alias big{n} = art:bigtree@{n % 2},{n // 2}" for n in range(6)], azalea)
draw("GoldenrodGym", "GymNormal", ["Whitney's planters, on Fuchsia's pink tiles.", "alias f = FuchsiaGym:281"],
     lambda x, y, k, g: "gwall" if y == 0 else {5: "f+boxf/u", 6: "f+box/u"}.get(k) or common(x, y, k, g)
     or ("FuchsiaGym:289" if y == 1 else "f"))
draw("VioletGym", "GymBird", ["A hall with pits under a wooden roof.", "alias f = PokemonLeague:2A8"] + W,
     lambda x, y, k, g: f"w{x % 2}" if y == 0 else "PokemonLeague:2A9" if k == 0x11 else
     {0x32: "f+perch/u", 0x15: "pit", 0: "B:008"}.get(k) or common(x, y, k, g) or "f")


def black1(x, y, k, g):
    solid = {0x1C, 0x1D, 0x2A, 0x2B, 0x2C, 0x16, 0x17, 0x13, 0x14, 0x2E}
    if y == 0:
        return f"w{x % 2}"
    if k in solid:
        t = "lava" if g[y - 1][x] in solid else "lavatop"
        return t + "+horn/u" if y == 1 and x in (4, 6) else t
    return {0x31: "f+horn_/u", 0x29: "f+steps/u"}.get(k) or common(x, y, k, g) or "f"


draw("BlackthornGym1F", "GymDragon", ["Lance's teal hall, over lava.", "alias f = PokemonLeague:310"] + W, black1,
     ["extra FLOOR 007 = PokemonLeague:310", "extra LAVA 02E = lava", "extra LAVA_EDGE 014 = lavatop", "extra BOULDER 036 = sunk"])
draw("BlackthornGym2F", "GymDragon", ["Upstairs: blocks, holes and boulders.", "alias f = PokemonLeague:310"] + W,
     lambda x, y, k, g: f"w{x % 2}" if y == 0 else {9: "f+block/u", 8: "f+hole/u", 0x28: "f+stairdown/u"}.get(k)
     or ("PokemonLeague:311" if y == 1 else "f"))


def ice(x, y, k, g):
    if y < 2:
        return "PokemonLeague:" + (("284", "286"), ("285", "287"))[y][x % 2]
    if k == 9:
        return f"i+art:cave_rocks@{(x + y * 2) % 3},3/u"
    return {0x2F: "i", 0x30: "f"}.get(k) or common(x, y, k, g) or "f"


draw("MahoganyGym", "GymIce", ["Seafoam's ice in Lorelei's hall.", "alias f = SeafoamIslands:281", "alias i = SeafoamIslands:34B"], ice)


def steel(x, y, k, g):
    if k in (0x37, 0x38):
        return "post"
    if k == 0x1D:
        return "PewterGym:2A3"
    if k in (0x2D, 0x2F, 0x32):
        return "PewterGym:2B3"
    if k == 0x35:
        return "stepl" if x == 4 else "stepr"
    if k in (0x2C, 0x2E, 0x30, 0x31, 0x33, 0x34, 0x36):
        return "f+block/u"
    return {0x2A: "f+statue/u", 0x2B: "f+statue_/u"}.get(k) or common(x, y, k, g) or "f"


draw("OlivineGym", "GymSteel", ["Pewter's rocks around a floor of steel.", "alias f = PewterGym:294"], steel)
S = "2A0 2A1 bwall bwall bwall bwall 290 bwall|2A8 2A9 284 29E 284 284 298 29D|2A2 282 28C 28B f f counter f|2A2 282 f f f f counter f|" \
    "f f f f f f 293 desk|2A2 282 f f f f f f|2A2 282 f f f f 2A2 282|f f f+matl/u f+matr/u f f 28C 28B"
rows = [" ".join("BikeShop:" + t if t[0] == "2" else t for t in row.split()) for row in S.split("|")]
(here / "GoldenrodBikeShop.txt").write_text("# Made by make_gyms.py. Cerulean's Bike Shop, with Goldenrod's floor plan.\nset BikeShop\nprimary Building\n"
    "include rooms\ninclude gyms\nalias f = BikeShop:29E\nalias desk = q(BikeShop:299,BikeShop:29A,BikeShop:299,BikeShop:29A)\n" + "".join(f"ok {x} {y}\n" for x, y in ((0, 2), (0, 3), (0, 5), (0, 6), (6, 6))) + "at 0 0\n" + "\n".join(rows) + "\n")
