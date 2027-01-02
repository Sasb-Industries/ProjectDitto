#!/usr/bin/env python3
"""FireRed's houses and gym cut to Crystal's sizes, with the door where Crystal has it.

Crystal's houses are 4 cells wide with the door in the second column; most of FireRed's are 5 or 6. Each is
taken from its own town, strips of plain wall or roof are cut out, and the ground around it is dropped.
Writes art/house_<style>.png (full height), art/house_<style>_low.png (16 pixels less roof, for Crystal's
houses that stand on 2 rows) and art/gym.png, and the stamps for them in houses.inc.
"""
import struct
import sys
from pathlib import Path

from PIL import Image, ImageOps

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import retile_johto as r

HERE = Path(__file__).resolve().parent
# style: (town, x, y, cells wide, cells high, row where the wall starts, cuts in the roof, cuts in the wall, roof rows to drop)
STYLES = {
    "dark": ("PewterCity", 8, 27, 5, 4, 46, [(30, 46)], [(56, 72)], (26, 42)),
    "purple": ("LavenderTown", 8, 8, 5, 4, 42, [(30, 46)], [(2, 6), (16, 28)], (18, 34)),
    "plum": ("ThreeIsland", 3, 3, 5, 4, 45, [(32, 48)], [(49, 56), (64, 67), (71, 77)], (24, 40)),
    "red": ("ThreeIsland", 2, 28, 5, 4, 45, [(32, 48)], [(49, 56), (64, 67), (71, 77)], (24, 40)),
    "green": ("ViridianCity", 24, 8, 5, 4, 46, [(16, 32)], [(33, 40), (63, 65), (70, 77)], (20, 36)),
    "blue": ("CeruleanCity", 21, 25, 6, 4, 42, [(28, 60)], [(10, 26), (60, 70), (79, 85)], (18, 34)),
    "slate": ("FuchsiaCity", 13, 28, 5, 4, 42, [(32, 48)], [(53, 69)], (18, 34)),
    "brown": ("FourIsland", 11, 10, 4, 4, 46, [], [], (22, 38)),
    "orange": ("VermilionCity", 18, 14, 4, 5, 42, [], [], (16, 32)),
    "yellow": ("SaffronCity", 17, 10, 4, 5, 42, [], [], (20, 36)),
    "flat": ("CeladonCity", 36, 25, 4, 5, 42, [], [], None),
}


def town(name, x, y, w, h):
    """Part of a FireRed map, its ground see-through."""
    l = next(v for v in r.all_layouts().values() if r.folder(v) == name)
    d = struct.unpack(f"<{l['width'] * l['height']}H", (r.REPO / l["blockdata_filepath"]).read_bytes())
    s = r.source(l["secondary_tileset"].replace("gTileset_Kanto", ""))
    return r.paint([s.pic(d[(y + j) * l["width"] + x + i] & 0x3FF) for j in range(h) for i in range(w)], w, h).convert("RGBA")


def clear_ground(im, top, paved=False):
    """Ground colours that touch the edge go; nothing above `top` is building."""
    px, w, h = im.load(), im.width, im.height
    for y in range(top):
        for x in range(w):
            px[x, y] = (0, 0, 0, 0)
    stack = [(x, y) for x in range(w) for y in (top, h - 1)] + [(x, y) for y in range(top, h) for x in (0, w - 1)]
    green = {r.c24(c) for c in r.backing()} | {(189, 239, 214), (239, 255, 255), (140, 214, 189)}
    while stack:
        x, y = stack.pop()
        if 0 <= x < w and 0 <= y < h and px[x, y][3] and (
                px[x, y][:3] in GROUND | green or paved and min(px[x, y][:3]) > 95 and abs(px[x, y][0] - px[x, y][1]) < 12):
            px[x, y] = (0, 0, 0, 0)
            stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return im


GROUND = set()
for t in ("G:0DC", "G:0DB", "G:0E3", "G:16E", "G:071", "G:001", "G:008", "G:104", "G:12B", "G:12C"):
    for q in r.Tokens("General").pic(t).lo:
        GROUND |= {r.c24(c) for c in q.px if c}


def cut(im, strips):
    for a, b in sorted(strips, reverse=True):
        out = Image.new("RGBA", (im.width - (b - a), im.height))
        out.paste(im.crop((0, 0, a, im.height)), (0, 0))
        out.paste(im.crop((b, 0, im.width, im.height)), (a, 0))
        im = out
    return im


def save(im, name):
    im.save(HERE / "art" / f"{name}.png")
    print(name, im.size)


lines = ["# Made by make_houses.py: FireRed's houses at Crystal's size (4 wide, door in the second column).",
         "# house_X is 4 rows (5: yellow, flat), house_X_low 3: 'put' it so that the last row is the door's row.", ""]


def stamp(name, w, h, foot=0):
    lines.append(f"stamp {name}")
    for y in range(h):
        over = "/o" if y == 0 else ""
        lines.append(" ".join("." if y >= h - foot and x < 2 else f"+art:{name}@{x},{y}{over}" for x in range(w)))
    lines.append("")


for style, (name, x, y, w, h, wall, roof_cut, wall_cut, drop) in STYLES.items():
    im = town(name, x, y, w, h)
    if style == "orange":  # the planter hangs over the row in front: keep only what is the house and the planter
        px = im.load()
        for yy in range(64, 80):
            for xx in range(64):
                if yy >= 71 or not 37 <= xx < 61:
                    px[xx, yy] = (0, 0, 0, 0)
    im = clear_ground(im, {"plum": 9, "red": 9, "slate": 9, "orange": 8, "yellow": 8}.get(style, 7), style == "yellow")
    roof = cut(im.crop((0, 0, im.width, wall)), roof_cut)
    body = cut(im.crop((0, wall, im.width, im.height)), wall_cut)
    full = Image.new("RGBA", (64, im.height))
    full.paste(roof, (0, 0))
    full.paste(body, (0, wall))
    save(full, f"house_{style}")
    foot = 1 if style == "orange" else 0
    stamp(f"house_{style}", 4, h, foot)
    if drop:
        a, b = drop
        low = Image.new("RGBA", (64, im.height - 16))
        low.paste(full.crop((0, 0, 64, a)), (0, 0))
        low.paste(full.crop((0, b, 64, im.height)), (0, a))
        save(low, f"house_{style}_low")
        stamp(f"house_{style}_low", 4, h - 1, foot)

# The gym: mirrored, its sign put back the right way round, its porch moved up so that the door is in the last row
im = clear_ground(town("ViridianCity", 33, 6, 6, 5), 1)
sign, porch = im.crop((18, 59, 37, 67)), im.crop((41, 47, 71, 80))
ImageOps.mirror(porch)
plain = im.crop((72, 46, 73, 72))
for xx in range(41, 72):
    im.paste(plain, (xx, 46))
for yy in range(72, 80):
    for xx in range(96):
        im.putpixel((xx, yy), (0, 0, 0, 0))
im = ImageOps.mirror(im)
im.paste(sign, (96 - 37, 59))
porch = ImageOps.mirror(porch)
im.paste(porch, (96 - 71, 39), porch)
out = Image.new("RGBA", (96, 80))
out.paste(im.crop((0, 0, 96, 72)), (0, 8))
save(out, "gym")
stamp("gym", 6, 5)
# The side doors of a gatehouse (as at Route 11) and the step behind one (Route 5), over whatever ground is there
def piece(tokens, name, w, h):
    im = r.paint([r.source("G").pic(t) for t in tokens], w, h).convert("RGBA")
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y][:3] in LAND:
                px[x, y] = (0, 0, 0, 0)
    save(im, name)
    stamp(name, w, h)


LAND = {r.c24(c) for c in r.backing()}
for t in (0x0DC, 0x0DB, 0x0DD, 0x0D4, 0x0E4, 0x0D3, 0x0E3, 0x001, 0x008):
    for q in r.source("G").pic(t).lo:
        LAND |= {r.c24(c) for c in q.px if c}
def town_piece(t):
    im = r.paint([r.source("G").pic(t)], 1, 1).convert("RGBA")
    grass = {r.c24(c) for c in r.backing()}
    im.putdata([(0, 0, 0, 0) if c[:3] in grass else c for c in im.get_flattened_data()])
    return im


piece([0x18D, 0x138, 0x140, 0x148], "porch_w", 1, 4)
piece([0x001, 0x13C, 0x144, 0x14C], "porch_e", 1, 4)
piece([0x178, 0x17A], "lip", 2, 1)
(HERE / "houses.inc").write_text("\n".join(lines))
