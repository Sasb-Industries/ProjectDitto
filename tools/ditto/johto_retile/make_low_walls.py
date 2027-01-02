#!/usr/bin/env python3
"""Walls one cell high. Crystal's rooms have one row of wall where the player can stand right below; FireRed's
walls have two. These take FireRed's cap and skirting, with its own pictures and windows cut to fit.
Writes art/low.png: one row for each look (olive, green, grey, and the gatehouses' pale wall), and low.inc.
  columns: 0 plain  1 picture  2 window  3 poster  4 clock  5 radio on its cabinet (upper half, over a whole wall)
"""
from pathlib import Path

import make_rooms_art as m
from PIL import Image, ImageDraw

r, px = m.r, m.px
G2 = r.source("GenericBuilding2")
LOOKS = {"o": (0x20, 0x28, None), "g": (0xAE, 0xB0, None), "s": (0x10B, 0x110, None), "p": (0x303, 0x28F, G2)}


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
print(picture.size, window.size, poster.size)
out = Image.new("RGBA", (16 * 6, 16 * len(LOOKS)))
lines = ["# Made by make_low_walls.py: walls one cell high, for the looks o (olive), g (green), s (grey), p (pale)."]
for n, (look, (a, b, src)) in enumerate(LOOKS.items()):
    full = two(a, b, src)
    low = Image.new("RGBA", (16, 16))
    low.paste(full.crop((0, 0, 16, 8)), (0, 0))
    low.paste(full.crop((0, 24, 16, 32)), (0, 8))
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
    for c, name in enumerate(("low", "pic", "win", "post", "clock", "radio")):
        lines.append(f"alias {look}.{name} = art:low@{c},{n}")
here = Path(__file__).resolve().parent
out.save(here / "art" / "low.png")
(here / "low.inc").write_text("\n".join(lines) + "\n")
