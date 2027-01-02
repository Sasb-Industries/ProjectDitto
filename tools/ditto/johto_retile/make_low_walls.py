#!/usr/bin/env python3
"""Walls one cell high. Crystal's rooms have one row of wall where the player can stand right below; FireRed's
walls have two. These take FireRed's cap and skirting, with its own pictures and windows cut to fit.
Writes art/low.png: one row for each look (olive, green, grey, and the gatehouses' pale wall), and low.inc.
  then: 6 plant (its leaves; 'GenericBuilding2:2F1' or B:04F below)  7 television  8 computer  9,10 a doorway two wide
  and art/bits.png: a doormat for a side door (two high), flower troughs, a bed
  columns: 0 plain  1 picture  2 window  3 poster  4 clock  5 radio on its cabinet (upper half, over a whole wall)
"""
from pathlib import Path

import make_rooms_art as m
from PIL import Image, ImageDraw

r, px = m.r, m.px
G2 = r.source("GenericBuilding2")
LOOKS = {"o": (0x20, 0x28, None), "g": (0xAE, 0xB0, None), "s": (0x10B, 0x110, None), "p": (0x303, 0x28F, G2), "l": (0x69, 0x71, None)}


def two(a, b, src=None):
    src = src or m.B
    return r.paint([src.pic(a), src.pic(b)], 1, 2).convert("RGBA")


def cut(a, b, base, src=None):
    """What hangs on a wall, without the wall."""
    im, wall = two(a, b, src), two(*base, src)
    diff = [(x, y) for y in range(32) for x in range(16) if im.getpixel((x, y)) != wall.getpixel((x, y))]
    box = (min(p[0] for p in diff), min(p[1] for p in diff), max(p[0] for p in diff) + 1, max(p[1] for p in diff) + 1)
    return im.crop(box)


picture = cut(0x184, 0x185, (0x20, 0x28))
window = cut(0xB8, 0xC0, (0xAE, 0xB0))
poster = cut(0x96, 0x9E, (0x20, 0x28))


def off(im, ground):
    """A piece without the floor or wall behind it."""
    im = im.copy()
    im.putdata([(0, 0, 0, 0) if a == b else a for a, b in zip(im.get_flattened_data(), ground.get_flattened_data())])
    return im


def one(t, src=None):
    return r.paint([(src or m.B).pic(t)], 1, 1).convert("RGBA")


PC = r.source("PokemonCenter")
leaves = off(one(0x47), one(0x01))
tv = off(one(0x2D), one(0x20))
pc = off(one(0x285, PC), one(0x284, PC))
print(picture.size, window.size, poster.size)
out = Image.new("RGBA", (16 * 11, 16 * len(LOOKS)))
lines = ["# Made by make_low_walls.py: walls one cell high, for the looks o (olive), g (green), s (grey), p (pale), l (laboratory)."]
for n, (look, (a, b, src)) in enumerate(LOOKS.items()):
    full = two(a, b, src)
    low = Image.new("RGBA", (16, 16))
    low.paste(full.crop((0, 0, 16, 8)), (0, 0))
    low.paste(full.crop((0, 24, 16, 32)), (0, 8))
    if src:  # the scallops of the gatehouses' wall do not fit
        low.paste(full.crop((8, 0, 9, 4)).resize((16, 4)), (0, 0))
        low.paste(full.crop((0, 20, 16, 32)), (0, 4))
    for c, hung in enumerate((None, picture, window, poster)):
        cell = low.copy()
        if hung:
            h = hung if hung.height <= 13 else hung.crop((0, 0, hung.width, 13))
            if hung.height > 13:  # keep its lower rim
                h.paste(hung.crop((0, hung.height - 2, hung.width, hung.height)), (0, 11))
            cell.paste(h, ((16 - h.width) // 2, 1))
        out.paste(cell, (c * 16, n * 16))
    clock = low.copy()
    d = ImageDraw.Draw(clock)
    d.ellipse([3, 2, 12, 11], fill=(255, 255, 255), outline=(82, 82, 99))
    d.line([8, 4, 8, 7], fill=(82, 82, 99))
    d.line([8, 7, 10, 7], fill=(82, 82, 99))
    out.paste(clock, (64, n * 16))
    radio = full.crop((0, 0, 16, 16))
    d = ImageDraw.Draw(radio)
    d.line([11, 3, 13, 0], fill=(82, 82, 99))
    d.rectangle([1, 6, 14, 15], fill=(82, 82, 99))
    d.rectangle([2, 7, 13, 14], fill=(206, 90, 82))
    d.rectangle([2, 7, 13, 7], fill=(247, 140, 115))
    for x in (3, 9):
        d.rectangle([x, 9, x + 3, 12], fill=(82, 82, 99))
        d.rectangle([x + 1, 10, x + 2, 11], fill=(173, 181, 206))
    out.paste(radio, (80, n * 16))
    plant = low.copy()
    plant.alpha_composite(leaves, (0, 0))
    out.paste(plant, (96, n * 16))
    for c, top in ((7, tv), (8, pc)):
        cell = low.copy() if c == 8 else full.crop((0, 0, 16, 16))
        cell.alpha_composite(top, (0, 0))
        out.paste(cell, (c * 16, n * 16))
    door = Image.new("RGBA", (32, 16))
    door.paste(low, (0, 0)), door.paste(low, (16, 0))
    d = ImageDraw.Draw(door)
    d.rectangle([1, 2, 30, 15], fill=(115, 115, 123))
    d.rectangle([2, 3, 29, 15], fill=(173, 173, 165))
    d.rectangle([4, 5, 27, 15], fill=(82, 82, 107))
    d.rectangle([4, 5, 27, 6], fill=(57, 57, 82))
    out.paste(door, (144, n * 16))
    for c, name in enumerate(("low", "pic", "win", "post", "clock", "radio", "plant", "tv", "pc", "dl", "dr")):
        lines.append(f"alias {look}.{name} = art:low@{c},{n}")
bits = Image.new("RGBA", (16 * 8, 32))
side = Image.open(Path(__file__).resolve().parent / "art" / "rooms.png").convert("RGBA").crop((0, 0, 32, 16)).rotate(90, expand=True)
bits.paste(side, (0, 0))
bits.paste(side.transpose(Image.FLIP_LEFT_RIGHT), (16, 0))
G = r.source("G")
lawn = {r.c24(c) for c in r.backing()}
bloom = one(4, G)
bloom.putdata([(0, 0, 0, 0) if p[:3] in lawn else p for p in bloom.get_flattened_data()])
for c, flip in ((2, False), (3, True)):  # troughs of flowers
    d = ImageDraw.Draw(bits)
    x = c * 16
    d.rectangle([x, 7, x + 15, 14], fill=(82, 82, 99))
    d.rectangle([x + 1, 8, x + 14, 13], fill=(206, 173, 90))
    d.rectangle([x + 1, 8, x + 14, 8], fill=(239, 222, 148))
    d.rectangle([x + 1, 12, x + 14, 13], fill=(148, 115, 57))
    f = bloom.transpose(Image.FLIP_LEFT_RIGHT) if flip else bloom
    bits.alpha_composite(f.crop((0, 0, 16, 13)), (x, 0))
G1 = r.source("GenericBuilding1")  # the bed of Pallet's player, made one cell wide
bed = off(r.paint([G1.pic(t) for t in (0x283, 0x284, 0x285, 0x28B, 0x28C, 0x28D, 0x293, 0x294, 0x295)], 3, 3).convert("RGBA"),
          r.paint([m.B.pic(1)] * 9, 3, 3).convert("RGBA"))
for y in range(48):  # the floor there is partly shaded
    for x in range(48):
        if bed.getpixel((x, y))[:3] in {r.c24(c) for t in (1, 9, 2, 3) for q in m.B.pic(t).flat() for c in q.px if c} - {(82, 82, 99)}:
            bed.putpixel((x, y), (0, 0, 0, 0))
bed = bed.crop((12, 0, 36, 48))
bed = bed.crop((0, bed.getbbox()[1], 24, bed.getbbox()[3]))
print("bed", bed.size)
half = Image.new("RGBA", (16, bed.height))
half.paste(bed.crop((0, 0, 8, bed.height)), (0, 0)), half.paste(bed.crop((16, 0, 24, bed.height)), (8, 0))
bits.paste(half.crop((0, max(0, bed.height - 32), 16, bed.height)), (64, max(0, 32 - bed.height)))
for n, a in enumerate(("mate1", "matw1", "trough1", "trough2")):
    lines.append(f"alias {a} = art:bits@{n},0")
lines += ["alias mate2 = art:bits@0,1", "alias matw2 = art:bits@1,1"]
bits.save(Path(__file__).resolve().parent / "art" / "bits.png")
here = Path(__file__).resolve().parent
out.save(here / "art" / "low.png")
(here / "low.inc").write_text("\n".join(lines) + "\n")
