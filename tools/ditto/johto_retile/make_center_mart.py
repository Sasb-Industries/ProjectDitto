#!/usr/bin/env python3
"""FireRed's Pokemon Center and Mart, refitted to Crystal's 4x4 cells with the door in the second column.

Each is mirrored (FireRed's door is right of the middle), the Center is narrowed from 5 cells to 4, and the
sign is put back the right way round. Writes art/center.png and art/mart.png: 4 cells wide, 5 high, the first
row being what overhangs the cells behind the building. Grass is see-through.
"""
import sys
from pathlib import Path

from PIL import Image, ImageOps

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import retile_johto as r


def grid(rows):
    im = r.paint([r.source("G").pic(t) if t else None for row in rows for t in row], len(rows[0]), len(rows))
    im = im.convert("RGBA")
    px = im.load()
    grass = {r.c24(c) for c in r.backing()} | {(165, 231, 198)}
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y][:3] in grass or px[x, y][:3] == (255, 0, 255):
                px[x, y] = (0, 0, 0, 0)
    return im


def refit(im, cut):
    sign = im.crop((8, 65, 25, 72))
    im = ImageOps.mirror(im)
    if im.width > 64:
        narrow = Image.new("RGBA", (64, im.height))
        narrow.paste(im.crop((0, 0, cut, im.height)), (0, 0))
        narrow.paste(im.crop((cut + im.width - 64, 0, im.width, im.height)), (cut, 0))
        im = narrow
    im.paste(sign, (40, 65))
    return im


art = Path(__file__).resolve().parent / "art"
refit(grid([[0, 0, 0, 0], [0x28, 0x29, 0x2A, 0x2B], [0x30, 0x31, 0x32, 0x33], [0x38, 0x39, 0x3A, 0x3B],
            [0x40, 0x41, 0x62, 0x63]]), 0).save(art / "mart.png")
refit(grid([[0x17B, 0x17C, 0x17D, 0x17E, 0x17F], [0x48, 0x49, 0x4A, 0x4B, 0x187], [0x50, 0x51, 0x52, 0x53, 0x18F],
            [0x58, 0x59, 0x5A, 0x5B, 0x197], [0x60, 0x61, 0x62, 0x186, 0x19F]]), 6).save(art / "center.png")
