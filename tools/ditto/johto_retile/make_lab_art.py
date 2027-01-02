#!/usr/bin/env python3
"""FireRed's loose furniture without the floor it stands on, for rooms with another floor. Writes art/lab.png and lab.inc."""
from pathlib import Path

import make_rooms_art as m
from PIL import Image, ImageDraw

r = m.r
L, S, C, P = (r.source(n) for n in ("Lab", "School", "PokemonCenter", "PokemonLeague"))
INK = (82, 82, 99)


def px(src, rows):
    return r.paint([src.pic(t) for row in rows for t in row], len(rows[0]), len(rows)).convert("RGBA")


def cut(im, *floors):
    """Takes the floor away from the outside inwards, so white parts of the furniture stay."""
    im = im.copy()
    floor = {p[:3] for f in floors for p in f.get_flattened_data()}
    w, h = im.size
    todo = [(x, y) for x in range(w) for y in range(h) if x in (0, w - 1) or y in (0, h - 1)]
    seen = set()
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or not (0 <= x < w and 0 <= y < h) or im.getpixel((x, y))[:3] not in floor:
            continue
        seen.add((x, y))
        im.putpixel((x, y), (0, 0, 0, 0))
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return im


tiles = [px(m.B, [[t]]) for t in (0x81, 0x80, 0x82, 0x79)]
wood = [px(S, [[t]]) for t in (0x29E, 0x296)]
parquet = [px(m.B, [[t]]) for t in (1, 9)]
yellow = [px(C, [[t]]) for t in (0x281, 0x2B7, 0x283)]
out = Image.new("RGBA", (16 * 17, 32))
names = []


def put(im, c, *name):
    out.paste(im, (c * 16, 32 - im.height))
    for n, a in enumerate(name):
        for row in range(2):
            names.append(f"alias {a}{row + 1} = art:lab@{c + n},{row}")


desk = px(L, [[0x305, 0x306, 0x307], [0x30D, 0x30E, 0x30F]])
two = Image.new("RGBA", (32, 32))
two.paste(desk.crop((0, 0, 24, 32)), (0, 0)), two.paste(desk.crop((40, 0, 48, 32)), (24, 0))
put(cut(two, *tiles), 0, "pcl", "pcr")
stool = cut(px(S, [[0x288], [0x290]]), *wood)
box = stool.getbbox()
seat = Image.new("RGBA", (16, 16))
seat.paste(stool.crop((0, 8, 16, min(32, 8 + 12))), (0, 1))
put(seat, 2, "seat")
pod = cut(px(S, [[0x2AC], [0x2AD]]), *wood)
b = pod.getbbox()
pod = pod.crop((0, b[1], 16, b[3]))
low = Image.new("RGBA", (16, 16))
k = min(16, pod.height)
low.paste(pod.crop((0, 0, 16, 7)), (0, 16 - k)), low.paste(pod.crop((0, pod.height - (k - 7), 16, pod.height)), (0, 23 - k))
put(low, 3, "podium")
sofa = cut(px(C, [[0x2BA, 0x2BB], [0x2C0, 0x2C1]]), *yellow)
b = sofa.getbbox()
print("sofa", b)
put(sofa, 4, "sofal", "sofar")
put(cut(px(m.B, [[0x07], [0x0F]]), *parquet), 6, "rug")
board = px(S, [[0x28B, 0x28C]])
long = Image.new("RGBA", (48, 32))
wide = Image.new("RGBA", (48, 14))
for x0, x1, at in ((0, 20, 0), (4, 12, 20), (12, 32, 28)):
    piece = board.crop((x0, 0, x1, 16))
    wide.paste(piece.crop((0, 0, x1 - x0, 11)), (at, 0)), wide.paste(piece.crop((0, 13, x1 - x0, 16)), (at, 11))
long.paste(wide, (0, 17))
put(long, 7, "board_a", "board_b", "board_c")
bin_ = Image.new("RGBA", (16, 16))
d = ImageDraw.Draw(bin_)
d.polygon([(3, 4), (12, 4), (11, 15), (4, 15)], fill=(173, 181, 206), outline=INK)
d.ellipse([3, 2, 12, 6], fill=INK, outline=INK)
d.line([5, 3, 10, 3], fill=(239, 239, 247))
for x in (6, 9):
    d.line([x, 8, x, 13], fill=(123, 123, 148))
put(bin_, 10, "bin")
plain = Image.new("RGBA", (32, 32))
clean = cut(desk, *tiles)
for x in range(32):
    sx = x if x < 5 else (x + 16 if x > 26 else 5)
    plain.paste(clean.crop((sx, 0, sx + 1, 32)), (x, 0))
d = ImageDraw.Draw(plain)
for x, y in ((6, 15), (19, 17)):  # papers
    d.rectangle([x, y, x + 7, y + 5], fill=(255, 255, 255), outline=INK)
    d.line([x + 2, y + 2, x + 5, y + 2], fill=(173, 181, 206))
    d.line([x + 2, y + 4, x + 5, y + 4], fill=(173, 181, 206))
put(plain, 11, "deskl", "deskr")
put(cut(px(m.B, [[0x57], [0x5F]]), *parquet), 13, "plant")
foot = Image.new("RGBA", (32, 32))
foot.paste(cut(px(m.B, [[0x3B, 0x3C]]), *parquet), (0, 16))
put(foot, 14, "shelfl", "shelfr")
foot = Image.new("RGBA", (16, 32))
foot.paste(cut(px(L, [[0x30B]]), *tiles), (0, 16))
put(foot, 16, "pcfoot")
here = Path(__file__).resolve().parent
out.save(here / "art" / "lab.png")
(here / "lab.inc").write_text("# Made by make_lab_art.py: furniture without its floor; 1 upper cell, 2 lower cell.\n" + "\n".join(names) + "\n")
