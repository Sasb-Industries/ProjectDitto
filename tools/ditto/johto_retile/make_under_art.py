#!/usr/bin/env python3
"""Pieces for what is under the ground in Johto: Team Rocket's hideout, Goldenrod's tunnel and the Ruins of
Alph. Walls one cell thick in FireRed's colours, its furniture without the floor it stands on, and the few
things it has nothing for. Writes art/under_*.png and under.inc (rules_under.py names the wall pieces itself).

  art/under_hide.png, under_ruin.png, under_tun.png   walls: one column for each set of sides that go on into
      more wall (1 north, 2 east, 4 south, 8 west); rows 0 a whole wall in one cell (top and face), 1 only the
      top, 2 only the face, 3 and 4 a whole wall at the map's west and east edge, 5 at its south edge
  art/under_unown.png    the letters of the word rooms, taken from Crystal's own pictures and carved
"""
import struct
from pathlib import Path

import make_rooms_art as m
from PIL import Image, ImageDraw

r = m.r
HERE = Path(__file__).resolve().parent
ART = HERE / "art"
NOTHING = (0, 0, 0, 0)
BLACK = (0, 0, 0, 255)


def rgba(c):
    return tuple(c) + (255,)


def src(token):
    name, ident = token.split(":")
    return r.paint([r.source(name).pic(int(ident, 16))], 1, 1).convert("RGBA")


def block(rows):
    im = Image.new("RGBA", (16 * len(rows[0]), 16 * len(rows)))
    for y, row in enumerate(rows):
        for x, t in enumerate(row):
            im.paste(src(t), (x * 16, y * 16))
    return im


def cut(im, *floors, extra=()):
    """Takes the floor away from the outside inwards, so what is the floor's colour inside the thing stays."""
    im = im.copy()
    floor = {p[:3] for f in floors for p in f.get_flattened_data()} | set(extra)
    w, h = im.size
    todo = [(x, y) for x in range(w) for y in range(h) if x in (0, w - 1) or y in (0, h - 1)]
    seen = set()
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or not (0 <= x < w and 0 <= y < h):
            continue
        if im.getpixel((x, y))[3] and im.getpixel((x, y))[:3] not in floor:
            continue
        seen.add((x, y))
        im.putpixel((x, y), NOTHING)
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return im


# ------------------------------------------------------------------ walls
class Walls:
    """Walls one cell thick, seen as FireRed sees them: the top of the wall, and its face where floor is below."""

    def __init__(self, cap, cap_shade, ink, face, inset=2):
        self.cap, self.shade, self.ink, self.face, self.inset = cap, cap_shade, ink, face, inset

    def top_of(self, d, x0, x1, y0, y1, mask, sides=(True, True, True, True)):
        """A piece of the wall's upper side, with its outline on the sides that end."""
        n, e, s, w = sides
        d.rectangle([x0, y0, x1, y1], fill=rgba(self.cap))
        if w:
            d.line([x0, y0, x0, y1], fill=rgba(self.ink))
            d.line([x0 + 1, y0, x0 + 1, y1], fill=rgba(self.shade))
        if e:
            d.line([x1, y0, x1, y1], fill=rgba(self.ink))
            d.line([x1 - 2, y0, x1 - 1, y1], fill=rgba(self.shade))
            d.rectangle([x1 - 2, y0, x1 - 1, y1], fill=rgba(self.shade))
        if n:
            d.line([x0, y0, x1, y0], fill=rgba(self.shade))
        if s:
            d.line([x0, y1, x1, y1], fill=rgba(self.shade))

    def low(self, mask):
        """A whole wall in one cell."""
        n, e, s, w = (bool(mask & b) for b in (1, 2, 4, 8))
        im = Image.new("RGBA", (16, 16), NOTHING)
        d = ImageDraw.Draw(im)
        x0, x1 = (0 if w else self.inset), (15 if e else 15 - self.inset)
        flat = e or w or not (n or s)
        if s:   # it goes on to the south: a strip seen from above
            self.top_of(d, self.inset, 15 - self.inset, 0, 15, mask, (not n, True, False, True))
            for arm, xa, xb in ((w, 0, self.inset), (e, 15 - self.inset, 15)):
                if arm:
                    d.rectangle([xa, 0, xb, 6], fill=rgba(self.cap))
                    if not n:
                        d.line([xa, 0, xb, 0], fill=rgba(self.shade))
                    im.paste(self.face.crop((xa, 7, xb + 1, 16)), (xa, 7))
                    d.line([xa, 6, xb, 6], fill=rgba(self.shade))
            return im
        if flat or n:
            im.paste(self.face.crop((x0, 7, x1 + 1, 16)), (x0, 7))
            if not flat:
                x0, x1 = self.inset, 15 - self.inset
            self.top_of(d, x0, x1, 0, 6, mask, (not n, not e, True, not w))
            if not w:
                d.line([x0, 7, x0, 14], fill=rgba(self.ink))
            if not e:
                d.line([x1, 7, x1, 14], fill=rgba(self.ink))
        return im

    def top(self, mask):
        n, e, s, w = (bool(mask & b) for b in (1, 2, 4, 8))
        im = Image.new("RGBA", (16, 16), NOTHING)
        self.top_of(ImageDraw.Draw(im), 0, 15, 0, 15, mask, (not n, not e, not s, not w))
        return im

    def front(self, mask):
        e, w = bool(mask & 2), bool(mask & 8)
        im = self.face.copy()
        d = ImageDraw.Draw(im)
        if not w:
            d.line([0, 0, 0, 14], fill=rgba(self.ink))
        if not e:
            d.line([15, 0, 15, 14], fill=rgba(self.ink))
        return im

    def edge(self, mask, east):
        """A wall on the map's side edge: black beyond, as FireRed's rooms end."""
        n, e, s, w = (bool(mask & b) for b in (1, 2, 4, 8))
        inward = w if east else e
        im = Image.new("RGBA", (16, 16), BLACK)
        d = ImageDraw.Draw(im)
        a, b = (0, 7) if east else (8, 15)
        if s:
            d.rectangle([a, 0, b, 15], fill=rgba(self.cap))
        else:
            d.rectangle([a, 0, b, 6], fill=rgba(self.cap))
            im.paste(self.face.crop((a, 7, b + 1, 16)), (a, 7))
        xo = b if east else a  # the black side
        d.line([xo, 0, xo, 15 if s else 6], fill=rgba(self.shade))
        if inward:
            ia, ib = (0, 0) if not east else (0, 0)
            d.rectangle([a, 0, b, 6], fill=rgba(self.cap))
            if not s:
                d.line([a, 6, b, 6], fill=rgba(self.shade))
        else:
            xi = a if east else b
            d.line([xi, 0, xi, 15], fill=rgba(self.ink))
        return im

    def south(self, mask):
        n, e, s, w = (bool(mask & b) for b in (1, 2, 4, 8))
        im = Image.new("RGBA", (16, 16), BLACK)
        d = ImageDraw.Draw(im)
        x0, x1 = (0 if w else 8), (15 if e else 7)
        if not w and not e:
            x0, x1 = (8, 15) if not n else (self.inset, 15 - self.inset)
        d.rectangle([x0, 0, x1, 6], fill=rgba(self.cap))
        d.line([x0, 7, x1, 7], fill=rgba(self.shade))
        if not n:
            d.line([x0, 0, x1, 0], fill=rgba(self.shade))
        return im

    def sheet(self, name):
        out = Image.new("RGBA", (16 * 16, 16 * 6), NOTHING)
        for mask in range(16):
            for row, im in enumerate((self.low(mask), self.top(mask), self.front(mask), self.edge(mask, False),
                                      self.edge(mask, True), self.south(mask))):
                out.paste(im, (mask * 16, row * 16))
        out.save(ART / f"{name}.png")


WHITE, PANEL, TEAL, SHADE, INK, GREY = (255, 255, 255), (198, 206, 214), (107, 165, 173), (181, 181, 165), (82, 82, 107), (123, 123, 123)

# the Rocket Hideout's wall: a panel over a teal skirting (SilphCo:289 and 291)
face = Image.new("RGBA", (16, 16), rgba(PANEL))
d = ImageDraw.Draw(face)
d.line([8, 0, 8, 9], fill=rgba(TEAL))
d.line([0, 7, 15, 7], fill=rgba(SHADE))
d.line([6, 10, 10, 10], fill=rgba(TEAL))
d.rectangle([0, 11, 15, 13], fill=rgba(TEAL))
d.line([0, 14, 15, 14], fill=rgba(INK))
d.line([0, 15, 15, 15], fill=rgba(GREY))
HIDE = Walls(WHITE, SHADE, INK, face)
HIDE.sheet("under_hide")

# Tanoby's wall: cream stone over a course of brick (TanobyRuins:281 over 287)
CREAM, SPECK = (247, 247, 222), (231, 222, 165)
brick = Image.new("RGBA", (16, 16), rgba(CREAM))
brick.paste(src("TanobyRuins:287").crop((0, 5, 16, 16)), (0, 5))
RUIN = Walls(CREAM, SPECK, INK, brick, inset=0)
RUIN.sheet("under_ruin")

# the tunnel's stone (UndergroundPath:28D and 293)
stone = src("UndergroundPath:28D")
TUN = Walls((173, 173, 165), (198, 198, 189), INK, stone, inset=2)
TUN.sheet("under_tun")

# ------------------------------------------------------------------ doors and shutters of the hideout
doors = Image.new("RGBA", (16 * 5, 16), NOTHING)
for side in (0, 1):  # a locked sliding door two cells wide
    im = Image.new("RGBA", (16, 16), rgba(GREY))
    d = ImageDraw.Draw(im)
    d.rectangle([0, 0, 15, 2], fill=rgba(WHITE))
    d.line([0, 3, 15, 3], fill=rgba(INK))
    d.rectangle([0, 4, 15, 14], fill=(165, 173, 189, 255))
    d.line([0, 5, 15, 5], fill=rgba(PANEL))
    d.rectangle([0, 11, 15, 12], fill=(231, 206, 99, 255))
    for x in range(1, 16, 4):
        d.line([x + 1, 11, x, 12], fill=rgba(INK))
    d.line([0, 14, 15, 14], fill=rgba(INK))
    d.line([0, 15, 15, 15], fill=rgba(GREY))
    edge, seam = (0, 15) if side == 0 else (15, 0)
    d.line([edge, 0, edge, 15], fill=rgba(INK))
    d.line([seam, 3, seam, 14], fill=rgba(INK))
    lamp = 10 if side == 0 else 3
    d.rectangle([lamp, 7, lamp + 2, 9], fill=rgba(INK))
    d.point((lamp + 1, 8), fill=(239, 99, 82, 255))
    doors.paste(im, (side * 16, 0))


def slats(d, x0, x1, y0, y1):
    d.rectangle([x0, y0, x1, y1], fill=(165, 173, 189, 255))
    for y in range(y0 + 1, y1, 3):
        d.line([x0, y, x1, y], fill=rgba(PANEL))
        d.line([x0, y + 1, x1, y + 1], fill=rgba(GREY))
    d.rectangle([x0, y0, x1, y1], outline=rgba(INK))


im = Image.new("RGBA", (16, 16), rgba(GREY))  # a shutter across a passage, under the wall's top
d = ImageDraw.Draw(im)
slats(d, 0, 15, 0, 14)
d.rectangle([1, 11, 14, 13], fill=(231, 206, 99, 255))
for x in range(2, 15, 4):
    d.line([x + 1, 11, x, 13], fill=rgba(INK))
doors.paste(im, (32, 0))
im = Image.new("RGBA", (16, 16), NOTHING)  # a shutter seen from above, running north to south
d = ImageDraw.Draw(im)
d.rectangle([2, 0, 13, 15], fill=(165, 173, 189, 255))
for y in range(1, 16, 4):
    d.line([3, y, 12, y], fill=rgba(PANEL))
    d.line([3, y + 1, 12, y + 1], fill=rgba(GREY))
d.rectangle([9, 0, 12, 15], fill=(231, 206, 99, 255))  # the same warning stripes, down its side
for y in range(0, 16, 4):
    d.line([9, y + 3, 12, y], fill=rgba(INK))
d.line([8, 0, 8, 15], fill=rgba(INK))
d.line([2, 0, 2, 15], fill=rgba(INK))
d.line([13, 0, 13, 15], fill=rgba(INK))
d.line([14, 0, 14, 15], fill=rgba(GREY))
doors.paste(im, (48, 0))
sw = HIDE.front(10)  # a switch on the wall
d = ImageDraw.Draw(sw)
d.rectangle([4, 2, 11, 9], fill=rgba(SHADE), outline=rgba(INK))
d.rectangle([6, 4, 9, 7], fill=(239, 99, 82, 255), outline=rgba(INK))
d.point((6, 4), fill=rgba(WHITE))
doors.paste(sw, (64, 0))
doors.save(ART / "under_doors.png")

# ------------------------------------------------------------------ things on the floor
ground = Image.new("RGBA", (16 * 9, 16), NOTHING)
plate = src("SilphCo:281")  # the trapped floor: darker plates with bolts
colours = {(198, 198, 156): (165, 165, 99), (165, 165, 99): (132, 132, 82), (132, 132, 82): (123, 123, 123)}
plate.putdata([rgba(colours.get(p[:3], p[:3])) for p in plate.get_flattened_data()])
d = ImageDraw.Draw(plate)
for x, y in ((2, 2), (12, 2), (2, 12), (12, 12)):
    d.rectangle([x, y, x + 1, y + 1], fill=rgba(INK))
    d.point((x, y), fill=rgba(SHADE))
ground.paste(plate, (0, 0))
cable = Image.new("RGBA", (16, 16), NOTHING)  # the electrodes' cables to the transmitter
d = ImageDraw.Draw(cable)
for y in (2, 9):
    d.rectangle([0, y, 15, y + 4], fill=(206, 82, 66, 255))
    d.line([0, y, 15, y], fill=rgba(INK))
    d.line([0, y + 4, 15, y + 4], fill=rgba(INK))
    d.line([0, y + 1, 15, y + 1], fill=(239, 140, 123, 255))
    for x in (3, 11):
        d.rectangle([x, y, x + 1, y + 4], fill=rgba(INK))
ground.paste(cable, (16, 0))
# a rubber mat of yellow squares, before the way out of the hideout
ground.paste(src("SilphCo:28F"), (32, 0))
ground.save(ART / "under_ground.png")

# ------------------------------------------------------------------ furniture
lawn = [src("PokemonMansion:284"), src("PokemonMansion:285"), src("PokemonMansion:295")]
statue = Image.new("RGBA", (16, 32), NOTHING)
head = cut(src("PokemonMansion:314"), *lawn)
body = cut(src("PokemonMansion:31C"), *lawn)
statue.paste(head, (0, 0))
statue.paste(body, (0, 16))
olive = [src("SilphCo:281"), src("SilphCo:282")]
plant = Image.new("RGBA", (16, 32), NOTHING)
plant.paste(cut(block([["SilphCo:301"], ["SilphCo:309"]]), *olive), (0, 0))
stool = cut(src("SilphCo:2E3"), *olive)
teal = [src("SilphCo:334"), src("SilphCo:335"), src("SilphCo:336")]
pot = cut(src("SilphCo:355"), *teal)
things = Image.new("RGBA", (16 * 4, 32), NOTHING)
things.paste(statue, (0, 0))
things.paste(plant, (16, 0))
things.paste(stool, (32, 16))
things.paste(pot, (48, 16))
things.save(ART / "under_things.png")


# machines: the Power Plant's generator and coils, the hideout's consoles, each without what is round it
def corners(im, tones):
    """Takes away what lies outside a thing's outline, from the corners of the picture inwards."""
    im = im.copy()
    todo = [(x, y) for x in (0, im.width - 1) for y in (0, im.height - 1)]
    todo += [(x, 0) for x in range(im.width)] + [(x, y) for x in (0, im.width - 1) for y in range(im.height)]
    while todo:
        x, y = todo.pop()
        if 0 <= x < im.width and 0 <= y < im.height and im.getpixel((x, y))[3] and im.getpixel((x, y))[:3] in tones:
            im.putpixel((x, y), NOTHING)
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return im


def tones(*tiles):
    return {p[:3] for t in tiles for p in src(t).get_flattened_data()}


machines = Image.new("RGBA", (16 * 10, 32), NOTHING)
gen = block([["PowerPlant:2F0", "PowerPlant:2F1", "PowerPlant:2F2"], ["PowerPlant:2F8", "PowerPlant:2F9", "PowerPlant:2FA"]])
top = gen.getpixel((0, 0))[:3]
gen = corners(gen, {top, gen.getpixel((0, 20))[:3]})
d = ImageDraw.Draw(gen)
d.line([0, 31, 47, 31], fill=rgba(INK))
machines.paste(gen, (0, 0))                                                     # columns 0-2: a generator
coil = src("PowerPlant:2D9")
machines.paste(corners(coil, tones("PowerPlant:29D") | {coil.getpixel((0, 0))[:3]}), (48, 16))   # 3: a coil
behind = tones("SilphCo:291", "SilphCo:282") - {(82, 82, 107), (123, 123, 123)}
for n, t in enumerate((("305", "30D"), ("306", "30E"), ("307", "30F"))):        # 4-6: consoles two cells high
    machines.paste(corners(src(f"SilphCo:{t[0]}"), behind | {(181, 181, 165)}), (64 + n * 16, 0))
    machines.paste(src(f"SilphCo:{t[1]}"), (64 + n * 16, 16))
d = ImageDraw.Draw(machines)
for cx, side in ((7, 0), (8, 1)):                                               # 7,8: a dark way through a wall
    x0, x1 = (cx * 16 + 3, cx * 16 + 15) if side == 0 else (cx * 16, cx * 16 + 12)
    d.rectangle([x0, 0, x1, 15], fill=(41, 41, 57, 255))
    post = cx * 16 + (1 if side == 0 else 13)
    d.rectangle([post, 0, post + 1, 15], fill=rgba(SHADE))
    edge = cx * 16 + (0 if side == 0 else 15)
    d.line([edge, 0, edge, 15], fill=rgba(INK))
    d.line([x0, 0, x1, 0], fill=rgba(INK))
machines.save(ART / "under_machines.png")


def stonework(im, ramp):
    """A FireRed picture in another stone's colours, by how light each of its pixels is."""
    shades = sorted({p[:3] for p in im.get_flattened_data() if p[3]}, key=lambda c: 3 * c[0] + 6 * c[1] + c[2])
    table = {c: ramp[min(len(ramp) - 1, i * len(ramp) // len(shades))] for i, c in enumerate(shades)}
    out = im.copy()
    out.putdata([rgba(table[p[:3]]) if p[3] else NOTHING for p in im.get_flattened_data()])
    return out


# ------------------------------------------------------------------ the ruins
GOLD, TAN, OLIVE, MUD, DARK = (206, 198, 107), (189, 173, 90), (156, 148, 90), (123, 115, 115), (99, 107, 90)
SAND, SAND2, PALE = (206, 214, 156), (165, 173, 140), (140, 148, 140)
ruin = Image.new("RGBA", (16 * 16, 32), NOTHING)
ruin.paste(stonework(statue, [INK, MUD, PALE, SAND2, SAND, CREAM]), (0, 0))     # column 0: a replica of a Pokemon

d = ImageDraw.Draw(ruin)


def box(cx, cy, x0, y0, x1, y1, fill, outline=None):
    d.rectangle([cx * 16 + x0, cy * 16 + y0, cx * 16 + x1, cy * 16 + y1], fill=rgba(fill), outline=outline and rgba(outline))


for cx in (1, 2):  # columns 1,2: the sliding panels set in the wall, two cells wide
    x0, x1 = (1, 15) if cx == 1 else (0, 14)
    box(cx, 0, x0, 2, x1, 15, OLIVE)
    box(cx, 0, x0, 2, x1, 2, INK)
    box(cx, 0, x0, 15, x1, 15, INK)
    box(cx, 0, x0 if cx == 1 else x1, 2, x0 if cx == 1 else x1, 15, INK)
    for i in range(2):
        for j in range(2):
            ax = (3 if cx == 1 else 0) + i * 7
            ay = 4 + j * 6
            if (cx, i, j) == (2, 0, 1):  # the one empty place the others slide into
                box(cx, 0, ax, ay, ax + 5, ay + 4, (41, 41, 57), INK)
                continue
            box(cx, 0, ax, ay, ax + 5, ay + 4, GOLD, INK)
            box(cx, 0, ax + 1, ay + 1, ax + 4, ay + 1, CREAM)
            # a scrap of the picture on each stone
            for x, y in {0: ((2, 2), (3, 3)), 1: ((2, 3), (3, 2), (4, 3)), 2: ((3, 2), (3, 3))}[(cx + 2 * i + j) % 3]:
                box(cx, 0, ax + x, ay + y, ax + x, ay + y, MUD)
# column 3: a floor stone that will fall away; column 4: the pit it leaves
box(3, 0, 0, 0, 15, 15, SAND)
box(3, 0, 1, 1, 14, 14, SAND, SAND2)
box(3, 0, 3, 3, 12, 12, SAND, OLIVE)
for x, y in ((5, 6), (10, 9), (7, 10)):
    box(3, 0, x, y, x, y, SAND2)
box(4, 0, 0, 0, 15, 15, SAND)
HOLE = [(3, 1), (7, 2), (11, 1), (14, 4), (13, 8), (15, 11), (12, 14), (8, 13), (4, 15), (1, 12), (2, 8), (0, 5)]
d.polygon([(64 + x, y) for x, y in HOLE], fill=rgba(DARK), outline=rgba(INK))
d.polygon([(64 + x, y) for x, y in ((3, 5), (7, 6), (11, 5), (12, 8), (13, 11), (11, 13), (8, 12), (4, 13), (3, 11), (4, 8))],
          fill=rgba((41, 41, 57)))
for x, y in ((1, 2), (13, 2), (1, 14), (14, 13), (9, 0)):  # chips of stone round it
    box(4, 0, x, y, x + 1, y, SAND2)
# columns 5,6,7: the front edge of a raised floor (left end, middle, right end)
for cx in (5, 6, 7):
    box(cx, 0, 0, 0, 15, 7, SAND)
    box(cx, 0, 0, 8, 15, 8, CREAM)
    box(cx, 0, 0, 9, 15, 13, TAN)
    box(cx, 0, 0, 11, 15, 11, OLIVE)
    for x in (3, 11):
        box(cx, 0, x, 9, x, 10, OLIVE)
        box(cx, 0, x + 4, 12, x + 4, 13, OLIVE)
    box(cx, 0, 0, 14, 15, 14, INK)
    box(cx, 0, 0, 15, 15, 15, SAND2)
box(5, 0, 0, 0, 0, 15, SAND)
box(5, 0, 1, 8, 1, 14, INK)
box(7, 0, 15, 0, 15, 15, SAND)
box(7, 0, 14, 8, 14, 14, INK)
# column 8: a stone pedestal
box(8, 0, 1, 12, 15, 15, SAND2)
box(8, 0, 2, 3, 13, 14, INK)
box(8, 0, 3, 4, 12, 13, TAN)
box(8, 0, 3, 4, 12, 7, GOLD)
box(8, 0, 3, 8, 12, 8, OLIVE)
box(8, 0, 4, 5, 11, 5, CREAM)
box(8, 0, 10, 9, 11, 13, OLIVE)
# column 9: stairs going down into the floor
box(9, 0, 0, 0, 15, 15, INK)
for n in range(5):
    box(9, 0, 1, 1 + n * 3, 14, 2 + n * 3, (CREAM, GOLD, TAN, OLIVE, MUD)[n])
    box(9, 0, 1, 3 + n * 3, 14, 3 + n * 3, INK)
# columns 10,11: a doorway two cells wide and two high, into the dark (top row, bottom row)
for cx, side in ((10, 0), (11, 1)):
    for cy in (0, 1):
        x0, x1 = (3, 15) if side == 0 else (0, 12)
        box(cx, cy, 0, 0, 15, 15, CREAM if cy == 0 else SAND)
        frame = x0 - 2 if side == 0 else x1 + 2
        box(cx, cy, min(frame, x0), 0 if cy else 4, max(frame, x1), 15, OLIVE)
        box(cx, cy, min(frame, x0) if side == 0 else x0, 0 if cy else 4, x1 if side == 0 else max(frame, x1), 0 if cy else 4, INK)
        box(cx, cy, x0, 0 if cy else 6, x1, 15, (41, 41, 57))
        edge = min(frame, x0) if side == 0 else max(frame, x1)
        box(cx, cy, edge, 0 if cy else 4, edge, 15, INK)
        if not cy:  # a lintel of two stones over the opening
            box(cx, cy, 0, 4, 15, 8, TAN)
            box(cx, cy, 0, 4, 15, 4, INK)
            box(cx, cy, 0, 5, 15, 5, CREAM)
            box(cx, cy, 0, 8, 15, 8, OLIVE)
            box(cx, cy, 0, 9, 15, 9, INK)
            box(cx, cy, 15 if side == 0 else 0, 5, 15 if side == 0 else 0, 8, OLIVE)
        if cy:
            box(cx, cy, x0, 13, x1, 15, MUD)
            box(cx, cy, x0, 14, x1, 14, TAN)
ruin.save(ART / "under_ruin_things.png")


def carve(face, glyph, ink, light):
    """Letters cut into stone: dark, with the light caught on their lower edge."""
    out = face.copy()
    for x, y in glyph:
        if x + 1 < 16 and y + 1 < 16 and (x + 1, y + 1) not in glyph:
            out.putpixel((x + 1, y + 1), rgba(light))
    for x, y in glyph:
        out.putpixel((x, y), rgba(ink))
    return out


def crystal_meta(c, ident):
    prim, sec = c.ts
    ts = prim if ident < 512 else sec
    im = Image.new("RGB", (16, 16))
    for n, e in enumerate(struct.unpack_from("<8H", ts.metatiles, ident % 512 * 16)):
        t = e & 0x3FF
        tile = prim.tile(t) if t < 512 else sec.tile(t - 512)
        if tile is None:
            continue
        pal = (prim if e >> 12 < 6 else sec).pals[e >> 12]
        for y in range(8):
            for x in range(8):
                k = tile[7 - y if e & 0x800 else y][7 - x if e & 0x400 else x]
                if k or n < 4:
                    im.putpixel((n % 2 * 8 + x, n % 4 // 2 * 8 + y), pal[k])
    return im


WORD_ROOMS = ("Aerodactyl", "HoOh", "Kabuto", "Omanyte")


def letters():
    """art/under_unown.png: column = Crystal's metatile, row = word room; the letter alone."""
    out = Image.new("RGBA", (16 * 40, 16 * len(WORD_ROOMS)), NOTHING)
    glyphs = []
    for row, name in enumerate(WORD_ROOMS):
        c = r.Crystal(f"RuinsOfAlph{name}WordRoom")
        for ident in sorted({c.id(x, y) for y in range(c.h) for x in range(c.w) if not c.solid(x, y)}):
            im = crystal_meta(c, ident)
            dark = lambda pic: {(x, y) for x in range(16) for y in range(16) if sum(pic.getpixel((x, y))) < 200}
            ink, grout = dark(im), dark(crystal_meta(c, 3))
            # the floor under a letter has its own dark dots (3 is the plain floor): keep those a stroke runs through
            glyph = ink - grout
            glyph |= {(x, y) for x, y in ink & grout if {(x + 1, y), (x - 1, y)} & glyph and {(x, y + 1), (x, y - 1)} & glyph}
            if not 12 < len(glyph) < 120:
                continue
            cell = carve(Image.new("RGBA", (16, 16), NOTHING), glyph, INK, CREAM)
            out.paste(cell, (ident * 16, row * 16))
            glyphs.append(frozenset(glyph))
    out.save(ART / "under_unown.png")
    return glyphs


glyphs = letters()
# the carved band round the ruins' walls: a tablet with a letter in the brick, and the wall pictures a chamber has
band = Image.new("RGBA", (16 * 11, 16), NOTHING)
picks = []
for g in glyphs:
    ys = [p[1] for p in g]
    if max(ys) - min(ys) >= 8 and all(len(g ^ o) > 20 for o in picks):
        picks.append(g)
for n, g in enumerate(picks[:8]):
    face = Image.new("RGBA", (16, 16), NOTHING)
    d = ImageDraw.Draw(face)
    d.rectangle([2, 7, 13, 14], fill=rgba(GOLD), outline=rgba(INK))
    d.line([3, 8, 12, 8], fill=rgba(CREAM))
    xs, ys = [p[0] for p in g], [p[1] for p in g]
    for x, y in g:
        sx = 4 + (x - min(xs)) * 8 // (max(xs) - min(xs) + 1)
        sy = 9 + (y - min(ys)) * 5 // (max(ys) - min(ys) + 1)
        face.putpixel((sx, sy), rgba(MUD))
    band.paste(face, (n * 16, 0))
face = Image.new("RGBA", (16, 16), NOTHING)  # 8: the patterns that appeared on the walls
d = ImageDraw.Draw(face)
d.rectangle([1, 3, 14, 15], fill=(214, 148, 74, 255), outline=rgba(INK))
d.rectangle([3, 5, 12, 13], outline=rgba(CREAM))
for line in ((5, 7, 10, 7), (10, 7, 5, 11), (5, 11, 10, 11)):
    d.line(line, fill=rgba(INK))
band.paste(face, (128, 0))
face = Image.new("RGBA", (16, 16), NOTHING)  # 9: a wall with a crack in it, that will break
d = ImageDraw.Draw(face)
d.line([9, 1, 6, 5, 9, 8, 7, 11, 9, 14], fill=rgba(INK))
d.line([6, 5, 3, 6], fill=rgba(INK))
d.line([9, 8, 12, 9], fill=rgba(INK))
band.paste(face, (144, 0))
face = Image.new("RGBA", (16, 16), NOTHING)  # 10: the big hole in it
d = ImageDraw.Draw(face)
d.polygon([(2, 15), (2, 7), (4, 6), (3, 4), (6, 3), (8, 4), (10, 2), (13, 4), (12, 6), (14, 8), (13, 11), (14, 15)],
          fill=(41, 41, 57, 255), outline=rgba(INK))
d.line([3, 15, 13, 15], fill=rgba(MUD))
for x, y in ((1, 14), (14, 13), (4, 14)):
    d.rectangle([x, y, x + 1, y + 1], fill=rgba(TAN))
band.paste(face, (160, 0))
band.save(ART / "under_band.png")

# ------------------------------------------------------------------ Goldenrod's stalls
WOOD, WOOD2, WOOD3 = (231, 198, 115), (198, 156, 82), (140, 107, 66)
stall = Image.new("RGBA", (16 * 4, 16 * 3), NOTHING)
d = ImageDraw.Draw(stall)
d.rectangle([1, 1, 14, 43], fill=rgba(WOOD), outline=rgba(INK))   # column 0: a counter three cells long
d.rectangle([2, 2, 13, 3], fill=rgba(CREAM))
d.rectangle([12, 2, 13, 42], fill=rgba(WOOD2))
d.rectangle([1, 43, 14, 47], fill=rgba(WOOD3), outline=rgba(INK))
d.line([15, 6, 15, 47], fill=rgba(GREY))
for y in (15, 30):
    d.line([2, y, 11, y], fill=rgba(WOOD2))
# goods: a ball, bottles, boxes
d.ellipse([4, 6, 10, 12], fill=(255, 255, 255, 255), outline=rgba(INK))
d.chord([4, 6, 10, 12], 180, 360, fill=(222, 82, 74, 255), outline=rgba(INK))
for x, col in ((3, (107, 165, 173)), (8, (148, 189, 99))):
    d.rectangle([x, 20, x + 3, 26], fill=rgba(col), outline=rgba(INK))
    d.rectangle([x + 1, 17, x + 2, 19], fill=rgba(INK))
d.rectangle([3, 33, 10, 39], fill=(214, 148, 74, 255), outline=rgba(INK))
d.line([3, 35, 10, 35], fill=rgba(CREAM))
# column 1: a pot plant, small (the lower half of the tall one)
stall.paste(plant.crop((0, 16, 16, 32)), (16, 32))
# column 2: a plate on the wall (the sign at the dead end); column 3: a closed basement door
sign = TUN.front(10)
d = ImageDraw.Draw(sign)
d.rectangle([2, 3, 13, 11], fill=(231, 206, 99, 255), outline=rgba(INK))
d.rectangle([7, 5, 8, 7], fill=rgba(INK))
d.rectangle([7, 9, 8, 9], fill=rgba(INK))
stall.paste(sign, (32, 0))
for row, shut in ((0, True), (1, False)):
    door = TUN.front(10)
    d = ImageDraw.Draw(door)
    d.rectangle([2, 1, 13, 15], fill=(165, 173, 189, 255), outline=rgba(INK))
    if shut:
        d.line([3, 2, 12, 2], fill=rgba(PANEL))
        d.rectangle([4, 4, 11, 8], outline=rgba(GREY))
        d.rectangle([10, 9, 11, 10], fill=(231, 206, 99, 255))
        d.rectangle([4, 11, 11, 13], outline=rgba(GREY))
    else:
        d.rectangle([3, 2, 12, 15], fill=(41, 41, 57, 255))
    stall.paste(door, (48, row * 16))
stall.save(ART / "under_stall.png")

# the Dragon Shrine seen from outside: the old house of Violet and Ecruteak under a teal roof, and its shrubs
roof = {(198, 156, 115): (156, 214, 198), (165, 115, 82): (99, 165, 156), (140, 90, 66): (74, 132, 132),
        (107, 66, 57): (57, 99, 107)}
house = Image.open(ART / "trad_house_low.png").convert("RGBA")
# only the roof: the door and the timbers below the eave keep their own browns
EAVE = 27
house.putdata([rgba(roof[p[:3]]) if p[3] and p[:3] in roof and i // house.width <= EAVE else p
               for i, p in enumerate(house.get_flattened_data())])
shrine = Image.new("RGBA", (80, 48), NOTHING)
shrine.paste(house, (0, 0))
shrine.paste(cut(src("G:005"), src("G:001")), (64, 0))                          # column 4: a shrub
shrine.save(ART / "under_shrine.png")


names = ["# Made by make_under_art.py: Team Rocket's hideout, Goldenrod's tunnel, the ruins."]
for n, a in enumerate(("door_l", "door_r", "shutter", "vshutter", "switch")):
    names.append(f"alias {a} = art:under_doors@{n},0")
names += ["alias trapfloor = art:under_ground@0,0", "alias cable = art:under_ground@1,0",
          "alias statue1 = art:under_things@0,0", "alias statue2 = art:under_things@0,1",
          "alias plant1 = art:under_things@1,0", "alias plant2 = art:under_things@1,1",
          "alias stool = art:under_things@2,1", "alias pot = art:under_things@3,1",
          "alias idol1 = art:under_ruin_things@0,0", "alias idol2 = art:under_ruin_things@0,1",
          "alias panel_l = art:under_ruin_things@1,0", "alias panel_r = art:under_ruin_things@2,0",
          "alias slab = art:under_ruin_things@3,0", "alias pit = art:under_ruin_things@4,0",
          "alias step_l = art:under_ruin_things@5,0", "alias step = art:under_ruin_things@6,0",
          "alias step_r = art:under_ruin_things@7,0", "alias pedestal = art:under_ruin_things@8,0",
          "alias stonestair = art:under_ruin_things@9,0",
          "alias arch_l1 = art:under_ruin_things@10,0", "alias arch_r1 = art:under_ruin_things@11,0",
          "alias arch_l2 = art:under_ruin_things@10,1", "alias arch_r2 = art:under_ruin_things@11,1",
          "alias pattern = art:under_band@8,0", "alias cracked = art:under_band@9,0",
          "alias wallhole = art:under_band@10,0",
          "alias counter1 = art:under_stall@0,0", "alias counter2 = art:under_stall@0,1",
          "alias counter3 = art:under_stall@0,2", "alias smallplant = art:under_stall@1,2",
          "alias plate = art:under_stall@2,0", "alias basement = art:under_stall@3,0",
          "alias basement_open = art:under_stall@3,1"]
for row, part in enumerate(("1", "2")):
    names += [f"alias gen_{c}{part} = art:under_machines@{n},{row}" for n, c in enumerate("lmr")]
names += ["alias coil = art:under_machines@3,1",
          "alias con1a = art:under_machines@4,0", "alias con1b = art:under_machines@4,1",
          "alias con2a = art:under_machines@5,0", "alias con2b = art:under_machines@5,1",
          "alias con3a = art:under_machines@6,0", "alias con3b = art:under_machines@6,1",
          "alias gap_l = art:under_machines@7,0", "alias gap_r = art:under_machines@8,0"]
names += ["alias shrub = art:under_shrine@4,0", "", "stamp dragon_shrine"]
names.append(" ".join(f"+art:under_shrine@{x},0/o" for x in range(4)))
names += [" ".join(f"+art:under_shrine@{x},{y}" for x in range(4)) for y in (1, 2)]
(HERE / "under.inc").write_text("\n".join(names) + "\n")
