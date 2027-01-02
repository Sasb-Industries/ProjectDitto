#!/usr/bin/env python3
"""Johto's towers and wooden halls, drawn in FireRed's manner: the Fighting Dojo's planks (two seams a cell),
thick railings with a lit top like the Museum's counters, its slate outline, light from the top left.

Every cell of these maps is one whole picture, chosen by what stands there and what is round it ('key'); this
script draws each picture once, into art/tower_<theme>.png with its places in art/tower_<theme>.json, and
rules_tower.py puts them on the map. Run it again after changing a look or a Crystal grid.

Themes, one family:
  sprout  Sprout Tower: pale planks and bare timber
  tin     Tin Tower and its entrance: honey planks, vermilion lacquer and gold, and the roof
  burned  Burned Tower: the same timber charred, ash, fallen beams and holes
  dojo    Cianwood's fighting hall: the Dojo's planks, red-brown timber and boulders
  spirit  Ecruteak's gym: dark violet planks round a pit of darkness
"""
import math
import json
import zlib
from pathlib import Path

from PIL import Image

HERE = Path(__file__).resolve().parent
ART = HERE / "art"

OUT = (66, 57, 74)          # FireRed's slate outline
GREY = (123, 123, 123)
WHITE = (247, 247, 239)
BLACK = (0, 0, 0)
GOLD = ((255, 231, 132), (231, 181, 66), (165, 115, 33))
STONE = ((222, 222, 222), (172, 172, 164), (123, 123, 139), (82, 82, 107))
LEAF = ((156, 197, 99), (99, 148, 66))

THEMES = {
    # floor, floor's seams, shaded floor, shaded seams; timber from light to dark; pit from floor-far-below to black
    "sprout": dict(floor=(222, 214, 140), seam=(181, 173, 99), shade=(181, 173, 99), shseam=(156, 148, 82),
                   wood=((230, 197, 140), (189, 140, 90), (148, 99, 66), (99, 66, 49)),
                   post=((230, 197, 140), (189, 140, 90), (148, 99, 66), (99, 66, 49)),
                   plaster=((247, 239, 206), (222, 206, 165)), pit=((33, 25, 33), (74, 57, 41)), cap=None),
    "tin": dict(floor=(231, 181, 99), seam=(189, 132, 66), shade=(189, 132, 66), shseam=(156, 99, 57),
                wood=((247, 156, 115), (214, 90, 66), (165, 49, 49), (99, 33, 41)),
                post=((247, 156, 115), (214, 90, 66), (165, 49, 49), (99, 33, 41)),
                plaster=((247, 239, 206), (231, 206, 140)), pit=((33, 25, 33), (82, 49, 41)), cap=GOLD),
    "burned": dict(floor=(156, 140, 123), seam=(123, 107, 99), shade=(123, 107, 99), shseam=(99, 82, 82),
                   wood=((140, 123, 123), (99, 82, 90), (74, 57, 66), (49, 41, 49)),
                   post=((140, 123, 123), (99, 82, 90), (74, 57, 66), (49, 41, 49)),
                   plaster=((189, 181, 173), (148, 140, 140)), pit=((25, 21, 29), (57, 49, 49)), cap=None),
    "dojo": dict(floor=(222, 214, 140), seam=(181, 173, 99), shade=(181, 173, 99), shseam=(156, 148, 82),
                 wood=((238, 164, 139), (181, 90, 66), (156, 74, 41), (99, 49, 41)),
                 post=((238, 164, 139), (181, 90, 66), (156, 74, 41), (99, 49, 41)),
                 plaster=((247, 239, 206), (222, 206, 165)), pit=((33, 25, 33), (74, 57, 41)), cap=None),
    "spirit": dict(floor=(156, 132, 156), seam=(123, 99, 132), shade=(123, 99, 132), shseam=(99, 74, 115),
                   wood=((172, 148, 189), (123, 99, 156), (90, 66, 123), (57, 41, 90)),
                   post=((172, 148, 189), (123, 99, 156), (90, 66, 123), (57, 41, 90)),
                   plaster=((139, 123, 172), (115, 99, 148)), pit=((25, 16, 41), (41, 25, 57)), cap=None),
}

# which layouts are drawn in which theme
MAPS = {
    "SproutTower1F": "sprout", "SproutTower2F": "sprout", "SproutTower3F": "sprout",
    **{f"TinTower{n}F": "tin" for n in range(1, 10)}, "TinTowerRoof": "tin", "EcruteakTinTowerEntrance": "tin",
    "BurnedTower1F": "burned", "CianwoodGym": "dojo", "EcruteakGym": "spirit",
}
# pictures that scripts put on the map: they stand first in their sheet, so that their places never move
FIXED = {"burned": ["floor:", "hole"], "tin": ["floor:", "ladderup:"]}

PITS = {0x007, 0x008, 0x009, 0x00A, 0x013, 0x025, 0x027, 0x032, 0x033, 0x034, 0x035}
WALLS = {0x004, 0x005, 0x006, 0x014, 0x01B, 0x029, 0x02B, 0x02D}   # what a railing joins
PILLAR = {0x00B: (0, 0), 0x00D: (1, 0), 0x00C: (0, 1), 0x00E: (1, 1), 0x011: (0, 2), 0x012: (1, 2)}


def chance(*what):
    return zlib.crc32(repr(what).encode()) % 100


# ------------------------------------------------------------------ what a cell is
def key(c, x, y):
    """The name of the picture of cell (x, y) of Crystal map c."""
    def at(x, y):
        return c.id(x, y) if 0 <= x < c.w and 0 <= y < c.h else 0

    ident = at(x, y)
    spirit = c.name == "EcruteakGym"
    dark = {0x000, 0x02E} if spirit else PITS | {0x020}

    def solid_above():
        """Whether the floor here lies in the shadow of what is over it."""
        if y == 0:
            return False
        up = at(x, y - 1)
        return up in WALLS or up in (0x01F, 0x00F, 0x010, 0x02A, 0x02C) or up in PILLAR

    def shade():
        s = "T" if solid_above() else ""
        if x and (at(x - 1, y) == 0x006 or at(x - 1, y) == 0x004 and y and at(x - 1, y - 1) in (0x004, 0x006)):
            s += "L"
        return s

    if c.name == "TinTowerRoof":
        if ident == 0x000:
            return f"sky:{cloud(x, y, c)}"
        if ident in (0x017, 0x018, 0x01C, 0x01D):
            side = "l" if ident < 0x01C else "r"
            edge = "e" if at(x + (-1 if side == "l" else 1), y) == 0 else ""
            return f"tile:{side}:{x % 2}{edge}"
        if ident == 0x016:
            return "ridge:" + ("e" if x == 8 else "w")
        if ident == 0x028:
            return "ridgeend:" + ("e" if x == 8 else "w")
        if ident == 0x002:
            return "roofhatch"
        return "roofwalk:" + ("e" if x == 8 else "w") + ("T" if at(x, y - 1) == 0x028 else "")
    if ident in dark:
        sides = "".join(n for n, (dx, dy) in (("N", (0, -1)), ("E", (1, 0)), ("S", (0, 1)), ("W", (-1, 0)))
                        if at(x + dx, y + dy) not in dark | {0x000})
        corners = "".join(n for n, (dx, dy) in (("q", (-1, -1)), ("p", (1, -1)))
                          if at(x + dx, y + dy) not in dark | {0x000}
                          and "N" not in sides and ("W" if dx < 0 else "E") not in sides)
        if ident == 0x020:
            return "hole"
        if spirit:
            return f"dark:{sides}{corners}"
        extra = {0x033: "R", 0x034: "L", 0x035: "B"}.get(ident, "")
        return f"pit:{sides}{corners}:{extra}"
    if ident == 0x000:
        return "void"
    if y == 0 and (ident in (0x004, 0x005, 0x014, 0x029, 0x02A, 0x02C, 0x01F)):
        end = "w" if at(x - 1, y) == 0 else "e" if at(x + 1, y) == 0 else ""
        if ident == 0x01F:
            return f"brokenwall:{chance(c.name, x) % 2}"
        if ident == 0x02A:
            return "painting:0"
        if ident == 0x02C:
            return "painting:1"
        if ident == 0x014:
            return f"statuetop:bird:W{end}"
        if ident == 0x029:
            return f"statuetop:sprout:W{end}"
        post = "p" if ident == 0x004 or x % 4 == 2 else ""
        return f"backwall:{end}{post}"
    if ident in (0x004, 0x005, 0x006):
        join = "".join(n for n, (dx, dy) in (("N", (0, -1)), ("E", (1, 0)), ("S", (0, 1)), ("W", (-1, 0)))
                       if at(x + dx, y + dy) in WALLS and joins(ident, at(x + dx, y + dy), dx, dy))
        if ident == 0x006:
            join = "".join(sorted(set(join) | {"N", "S"}, key="NESW".index)) if y else join
        return f"rail:{join}"
    if ident == 0x014:
        return f"statuetop:bird:{'T' if solid_above() else ''}"
    if ident in (0x029, 0x02D):
        return f"statuetop:sprout:{'T' if solid_above() else ''}"
    if ident == 0x01B:
        return "statuebase:bird"
    if ident == 0x02B:
        return "statuebase:sprout"
    if ident == 0x00F:
        return f"gymstatue:0{shade()}"
    if ident == 0x010:
        return "gymstatue:1"
    if ident in PILLAR:
        return "pillar:%d%d" % PILLAR[ident]
    if ident == 0x01F:
        if c.name == "CianwoodGym":
            return f"boulder:{shade()}"
        return f"rubble:{chance(c.name, x, y) % 4}{shade()}"
    if ident == 0x003:
        return f"ladderup:{shade()}"
    if ident == 0x002:
        return f"ladderdown:{shade()}"
    if ident == 0x02F:
        return "burntladder"
    if ident == 0x01E:
        return f"pad:{shade()}"
    if ident == 0x019:
        return f"mat:0{shade()}"
    if ident == 0x01A:
        return f"mat:1{shade()}"
    if ident == 0x030:
        return f"boards:{shade()}"
    knot = ""
    if not shade() and chance(c.name, x, y) < 9:
        knot = "k" if chance(x, y) % 2 else "j"
    return f"floor:{shade()}{knot}"


def joins(ident, other, dx, dy):
    """A railing running across (005) does not take hold of one that passes above or below it unless that one
    comes towards it (006, 004 or a statue)."""
    if dy and ident == 0x005 and other == 0x005:
        return False
    return True


def cloud(x, y, c):
    """Which part of a cloud (3 by 2 cells) is here; none that the map's edge would cut."""
    part, row = (x + 3 * (y // 3)) % 7, y % 3
    left, top = x - part, y - row
    return f"{part}{row}" if part < 3 and row < 2 and left >= 0 and left + 3 <= c.w and top + 2 <= c.h else "--"


# ------------------------------------------------------------------ drawing
class Cell:
    def __init__(self, fill=None):
        self.im = Image.new("RGBA", (16, 16), (0, 0, 0, 0) if fill is None else fill + (255,))
        self.px = self.im.load()

    def dot(self, x, y, c):
        if 0 <= x < 16 and 0 <= y < 16:
            self.px[x, y] = c + (255,)

    def box(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.dot(x, y, c)

    def frame(self, x0, y0, x1, y1, c):
        self.box(x0, y0, x1, y0, c)
        self.box(x0, y1, x1, y1, c)
        self.box(x0, y0, x0, y1, c)
        self.box(x1, y0, x1, y1, c)

    def shadow(self, x0, y0, x1, y1, T):
        """Darkens the floor that is there."""
        swap = {T["floor"] + (255,): T["shade"], T["seam"] + (255,): T["shseam"]}
        for y in range(max(0, y0), min(15, y1) + 1):
            for x in range(max(0, x0), min(15, x1) + 1):
                if self.px[x, y] in swap:
                    self.dot(x, y, swap[self.px[x, y]])

    def art(self, rows, colours, x0=0, y0=0):
        for y, row in enumerate(rows):
            for x, ch in enumerate(row):
                if ch != ".":
                    self.dot(x0 + x, y0 + y, colours[ch])


def floor(T, shade="", knot=""):
    p = Cell(T["floor"])
    for y in (3, 4, 11, 12):
        p.box(0, y, 15, y, T["seam"])
    if knot == "k":
        p.art(["x...", ".x..", ".x..", "x...", ".x..", "x..."], {"x": T["seam"]}, 3, 5)
    if knot == "j":  # where two boards meet
        p.box(10, 0, 10, 2, T["seam"])
        p.box(5, 5, 5, 10, T["seam"])
        p.box(12, 13, 12, 15, T["seam"])
    if "T" in shade:
        p.shadow(0, 0, 15, 5, T)
    if "L" in shade:
        p.shadow(0, 0, 3, 15, T)
    return p


def boards(T, shade):
    """Boards laid the other way."""
    p = Cell(T["floor"])
    for x in (3, 4, 11, 12):
        p.box(x, 0, x, 15, T["seam"])
    p.box(0, 7, 2, 7, T["seam"])
    p.box(13, 7, 15, 7, T["seam"])
    if "T" in shade:
        p.shadow(0, 0, 15, 5, T)
    return p


def backwall(T, end, post):
    p = Cell(T["plaster"][0])
    light, mid, dark, deep = T["post"]
    p.box(0, 0, 15, 1, WHITE)
    p.box(0, 2, 15, 2, GREY)
    p.box(0, 3, 15, 3, mid)
    p.box(0, 4, 15, 4, dark)
    p.box(0, 5, 15, 5, T["plaster"][1])
    p.box(0, 11, 15, 11, dark)
    p.box(0, 12, 15, 12, light)
    p.box(0, 13, 15, 13, mid)
    p.box(0, 14, 15, 14, dark)
    p.box(0, 15, 15, 15, OUT)
    if T is THEMES["burned"]:
        p.art(["x....", ".x...", ".xx..", "...x.", "...x."], {"x": dark}, 7, 5)
    if "p" in post or end:
        x0 = 0 if end == "w" else 12 if end == "e" else 6
        p.box(x0, 2, x0 + 3, 14, mid)
        p.box(x0, 2, x0, 14, light)
        p.box(x0 + 3, 2, x0 + 3, 14, deep)
        if T["cap"]:
            p.box(x0, 7, x0 + 3, 8, T["cap"][1])
            p.box(x0, 7, x0 + 3, 7, T["cap"][0])
        if end == "w":
            p.box(0, 0, 0, 15, OUT)
        if end == "e":
            p.box(15, 0, 15, 15, OUT)
    return p


def rail(T, join):
    """A thick wooden railing: a lit top, a panelled front where it runs across, square posts at its ends,
    corners and crossings."""
    p = floor(T)
    light, mid, dark, deep = T["wood"]
    n, e, s, w = (d in join for d in "NESW")
    across = e or w
    # shadows on the floor, below a run across and to the right of a run down
    if across:
        p.shadow(0 if w else 4, 14, 15 if e else 11, 15, T)
    if s or n:
        p.shadow(12, 0 if n else 4, 14, 15, T)
    if n:
        p.box(4, 0, 11, 7, mid)
        p.box(3, 0, 3, 7, OUT)
        p.box(12, 0, 12, 7, OUT)
        p.box(4, 0, 5, 7, light)
        p.box(11, 0, 11, 7, dark)
    if s:
        p.box(4, 7, 11, 15, mid)
        p.box(3, 7, 3, 15, OUT)
        p.box(12, 7, 12, 15, OUT)
        p.box(4, 7, 5, 15, light)
        p.box(11, 7, 11, 15, dark)
    if across:
        x0, x1 = 0 if w else 3, 15 if e else 12
        p.box(x0, 2, x1, 2, OUT)
        p.box(x0, 3, x1, 5, light)
        p.box(x0, 6, x1, 7, mid)
        p.box(x0, 8, x1, 8, deep)
        p.box(x0, 9, x1, 12, dark)
        p.box(x0, 9, x1, 9, mid)
        p.box(x0, 13, x1, 13, OUT)
        for x in (3, 4, 11, 12):    # balusters
            if x0 <= x <= x1:
                p.box(x, 9, x, 12, mid if x in (3, 11) else deep)
        if not w:
            p.box(x0, 2, x0, 13, OUT)
        if not e:
            p.box(x1, 2, x1, 13, OUT)
    # a post where it does not simply run on
    if join not in ("NS", "EW"):
        p.box(3, 1, 12, 13, OUT)
        p.box(4, 2, 11, 7, light)
        p.box(5, 3, 10, 6, mid)
        p.box(5, 3, 9, 3, light)
        p.box(4, 8, 11, 12, dark)
        p.box(4, 8, 5, 12, mid)
        p.box(11, 8, 11, 12, deep)
        if T["cap"]:
            p.box(5, 3, 10, 6, T["cap"][1])
            p.box(5, 3, 9, 3, T["cap"][0])
            p.box(6, 4, 7, 4, T["cap"][0])
            p.box(6, 6, 10, 6, T["cap"][2])
        p.shadow(4, 14, 13, 15, T)
    elif join == "NS":
        p.box(4, 7, 11, 7, dark)    # a joint in the beam
    return p


def onto(T, under, shade=""):
    if under == "W":
        return backwall(T, shade, "")
    return floor(T, under if under == "T" else shade)


# The tower's guardian bird, its wings folded, on a plinth: two cells.
BIRD = [
    "......oo......",
    ".....oaao.....",
    "....oaaaao....",
    "..o.oakbkao.o.",
    ".oaooabbbaooao",
    ".oaaoaccaaoaao",
    ".oabaoaaaoabao",
    "..oabaaaaabao.",
    "..oabbaaabbao.",
    "...oacabacao..",
    "...oacabacao..",
    "....oacacao...",
    "....obbobbo...",
]
SPROUT = [
    ".....oooo.....",
    "...ooaaaaoo...",
    "..oaaaaaaaao..",
    ".oaakaaaakaao.",
    ".oaakaaaakaao.",
    ".oaaaccccaaao.",
    ".obaccccccabo.",
    "..obbccccbbo..",
    "...oobbbboo...",
    ".oo..obbo..oo.",
    "obaooobboooabo",
    "obbbaobboabbbo",
    ".obbbbbbbbbbo.",
    "..ooobbbbooo..",
    ".....obbo.....",
    ".....obbo.....",
]


def statue_top(T, kind, under):
    p = onto(T, under.rstrip("we") if under.startswith("W") else under, under[1:] if under.startswith("W") else "")
    if kind == "bird":
        gold = T is THEMES["tin"]
        broken = T is THEMES["burned"]
        cols = {"o": OUT, "a": GOLD[0] if gold else STONE[0] if not broken else STONE[1],
                "b": GOLD[1] if gold else STONE[1] if not broken else STONE[2],
                "c": GOLD[2] if gold else STONE[2] if not broken else STONE[3], "k": OUT}
        rows = BIRD
        if broken:  # its head and a wing are gone
            rows = [r if y > 5 else "." * 14 for y, r in enumerate(BIRD)]
            rows = [r if y > 8 else r[:9] + "." * 5 for y, r in enumerate(rows)]
        p.art(rows, cols, 1, 3)
    else:
        p.art(SPROUT, {"o": OUT, "a": (231, 197, 115), "b": (189, 148, 74), "c": (165, 90, 66), "k": OUT}, 1, 0)
    return p


def statue_base(T, kind):
    p = floor(T)
    p.shadow(3, 12, 15, 15, T)
    p.box(1, 0, 14, 13, OUT)
    p.box(2, 0, 13, 2, STONE[0])
    p.box(2, 3, 13, 3, STONE[2])
    p.box(3, 4, 12, 10, STONE[1])
    p.box(3, 4, 3, 10, STONE[0])
    p.box(12, 4, 12, 10, STONE[2])
    p.box(5, 5, 10, 8, STONE[2])
    p.box(6, 6, 9, 6, STONE[0])
    p.box(6, 7, 8, 7, STONE[0])
    p.box(2, 11, 13, 11, STONE[0])
    p.box(2, 12, 13, 12, STONE[2])
    if kind == "bird":  # its feet stand on the top
        p.box(4, 0, 6, 0, OUT)
        p.box(9, 0, 11, 0, OUT)
    return p


def gym_statue(T, part, shade):
    """FireRed's own gym statue, off its floor."""
    import retile_johto as r
    g = r.source("PewterGym")
    im = r.paint([g.pic(0x2AF), g.pic(0x2B2)], 1, 2).convert("RGB")
    ground = {c for i in (0x2A9, 0x2A1, 0x2AA, 0x2B0, 0x294, 0x293, 0x29C)
              for c in r.paint([g.pic(i)], 1, 1).convert("RGB").get_flattened_data()}
    # only what touches the edge: the statue may use the floor's colours inside itself
    px = im.load()
    out, todo = set(), [(x, y) for x in range(16) for y in range(32) if x in (0, 15) or y in (0, 31)]
    while todo:
        x, y = todo.pop()
        if (x, y) in out or not (0 <= x < 16 and 0 <= y < 32) or px[x, y] not in ground:
            continue
        out.add((x, y))
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    p = floor(T, shade)
    if part == 1:
        p.shadow(3, 12, 15, 15, T)
    for x in range(16):
        for y in range(16):
            if (x, y + 16 * part) not in out:
                p.dot(x, y, px[x, y + 16 * part])
    return p


def painting(T, half):
    """A hanging scroll of a Bellsprout, two cells wide."""
    p = backwall(T, "", "")
    full = Image.new("RGBA", (32, 16), (0, 0, 0, 0))
    q = full.load()

    def box(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                q[x, y] = c + (255,)

    box(4, 1, 27, 14, OUT)
    box(5, 2, 26, 13, WHITE)
    box(5, 2, 26, 2, T["wood"][2])
    box(5, 13, 26, 13, T["wood"][2])
    box(3, 1, 3, 2, T["wood"][0])
    box(28, 1, 28, 2, T["wood"][0])
    for y, row in enumerate(["...dddd...", "..dLLLLd..", "..dLdLdd..", "...dddd...", ".....d....", ".dd..d.dd.",
                             "dLLd.ddLLd", ".dddddddd.", "....dd...."]):
        for x, ch in enumerate(row):
            if ch != ".":
                q[11 + x, 3 + y] = (LEAF[0] if ch == "L" else LEAF[1]) + (255,)
    for y in (4, 5, 7, 8):
        q[23, y] = q[8, y + 2] = GREY + (255,)
    p.im.alpha_composite(full.crop((half * 16, 0, half * 16 + 16, 16)))
    return p


def pillar(T, col, row, bend=0):
    """The great pillar in the middle of a tower: 32 by 48, from the ceiling to its stone foot.
    `bend`: how far its middle leans as it sways (-2 to 2); the collar and the foot stay."""
    big = Image.new("RGBA", (32, 48), (0, 0, 0, 0))
    for y in range(3):
        for x in range(2):
            big.paste(floor(T, "T" if y == 0 and False else "").im, (x * 16, y * 16))
    q = big.load()
    light, mid, dark, deep = T["wood"]

    def box(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                q[x, y] = c + (255,)

    swap = {T["floor"] + (255,): T["shade"] + (255,), T["seam"] + (255,): T["shseam"] + (255,)}
    for y in range(36, 48):         # its shadow
        for x in range(26, 32):
            q[x, y] = swap.get(q[x, y], q[x, y])
    for x in range(6, 32):
        q[x, 47] = swap.get(q[x, 47], q[x, 47])
    box(2, 0, 29, 42, OUT)          # the shaft
    box(3, 0, 28, 41, mid)
    box(3, 0, 4, 41, dark)
    box(5, 0, 10, 41, light)
    box(20, 0, 24, 41, dark)
    box(25, 0, 28, 41, deep)
    for x, y0, y1 in ((13, 7, 19), (17, 20, 33), (12, 27, 36), (18, 7, 12), (22, 22, 30), (7, 14, 18)):
        box(x, y0, x, y1, dark)     # grain
    if bend:
        straight = big.copy().load()
        for y in range(7, 37):
            by = round(bend * math.sin(math.pi * (y - 6) / 31))
            for x in range(2, 30):  # the floor it leaves on one side, as its own row has it at the edge
                q[x, y] = straight[0 if x < 16 else 31, y]
            for x in range(2, 30):
                q[x + by, y] = straight[x, y]
    box(0, 0, 31, 6, OUT)           # the collar under the ceiling
    box(1, 0, 30, 1, deep)
    box(1, 2, 30, 4, light)
    box(1, 5, 30, 5, dark)
    box(22, 2, 30, 4, mid)
    if T["cap"]:
        for y in (10, 33):
            box(2, y - 1, 29, y + 2, OUT)
            box(3, y, 28, y, T["cap"][0])
            box(3, y + 1, 28, y + 1, T["cap"][1])
            box(23, y, 28, y, T["cap"][1])
            box(23, y + 1, 28, y + 1, T["cap"][2])
    box(0, 37, 31, 47, OUT)         # the stone foot
    box(1, 38, 30, 39, STONE[0])
    box(1, 40, 30, 40, STONE[2])
    box(1, 41, 30, 46, STONE[1])
    box(25, 41, 30, 46, STONE[2])
    for x in (9, 20):
        box(x, 41, x, 46, STONE[2])
    p = Cell()
    p.im.paste(big.crop((col * 16, row * 16, col * 16 + 16, row * 16 + 16)), (0, 0))
    p.px = p.im.load()
    return p


def ladder(T, up, shade):
    p = floor(T, shade)
    light, mid, dark, deep = T["wood"]
    if up:  # a ladder leaning up into a hatch overhead
        p.shadow(2, 13, 15, 15, T)
        p.box(0, 0, 15, 5, OUT)
        p.box(1, 1, 14, 4, BLACK)
        p.box(1, 1, 14, 1, deep)
        for x in (2, 11):
            p.box(x - 1, 2, x + 3, 15, OUT)
            p.box(x, 2, x, 14, light)
            p.box(x + 1, 2, x + 1, 14, mid)
            p.box(x + 2, 2, x + 2, 14, dark)
        for y in (4, 8, 12):
            p.box(5, y - 1, 10, y + 2, OUT)
            p.box(5, y, 10, y, light)
            p.box(5, y + 1, 10, y + 1, mid)
    else:   # a hatch in the floor with the ladder's head standing out of it
        p.box(0, 4, 15, 15, OUT)
        p.box(1, 5, 14, 14, light)      # the frame round the hatch
        p.box(14, 5, 14, 14, mid)
        p.box(1, 14, 14, 14, mid)
        p.box(2, 6, 13, 13, OUT)
        p.box(3, 7, 12, 13, BLACK)
        for x in (3, 11):
            p.box(x - 1, 0, x + 2, 11, OUT)
            p.box(x, 1, x, 10, light)
            p.box(x + 1, 1, x + 1, 10, mid)
        for y, c in ((2, light), (6, light), (10, mid)):
            p.box(5, y - 1, 10, y + 1, OUT)
            p.box(5, y, 10, y, c)
    return p


def pad(T, shade):
    """A floor panel that sends whoever steps on it elsewhere: gold round red, with a ring."""
    p = floor(T, shade)
    red, deep = (222, 82, 66), (156, 41, 49)
    p.box(1, 1, 14, 14, OUT)
    p.box(2, 2, 13, 13, GOLD[1])
    p.box(2, 2, 13, 2, GOLD[0])
    p.box(2, 2, 2, 13, GOLD[0])
    p.box(2, 13, 13, 13, GOLD[2])
    p.box(13, 2, 13, 13, GOLD[2])
    p.box(3, 3, 12, 12, deep)
    p.box(4, 4, 12, 12, red)
    p.art(["..xxxx..", ".x....x.", "x..yy..x", "x.y..y.x", "x.y..y.x", "x..yy..x", ".x....x.", "..xxxx.."],
          {"x": GOLD[0], "y": WHITE}, 4, 4)
    return p


def mat(T, half, shade):
    """The doormat, two cells wide (art/rooms.png)."""
    p = floor(T, shade)
    p.im.alpha_composite(Image.open(ART / "rooms.png").convert("RGBA").crop((half * 16, 0, half * 16 + 16, 16)))
    p.px = p.im.load()
    return p


def pit(T, sides, extra):
    """A gap in the floor: the floor's edge round it, and the storey below far down."""
    low, beam = T["pit"]
    light, mid, dark, deep = T["wood"]
    p = Cell(low)
    for y in (3, 11):       # the boards of the storey below, dim and small
        p.box(0, y, 15, y, beam)
    if extra == "B":        # a tie beam across
        p.box(0, 6, 15, 6, dark)
        p.box(0, 7, 15, 7, deep)
    if extra in "RL" and extra:     # the head of a post from below
        x = 11 if extra == "R" else 1
        p.box(x, 4, x + 3, 15, deep)
        p.box(x, 2, x + 3, 3, mid)
        p.box(x, 4, x, 15, dark)
    if "W" in sides:
        p.box(0, 0, 1, 15, deep)
        p.box(2, 0, 2, 15, OUT)
    if "E" in sides:
        p.box(14, 0, 15, 15, deep)
        p.box(13, 0, 13, 15, OUT)
    if "q" in sides:
        p.box(0, 0, 1, 5, deep)
        p.box(2, 0, 2, 5, OUT)
    if "p" in sides:
        p.box(14, 0, 15, 5, deep)
        p.box(13, 0, 13, 5, OUT)
    if "N" in sides:        # the floor above shows its thickness
        p.box(0, 0, 15, 0, T["seam"])
        p.box(0, 1, 15, 3, dark)
        p.box(0, 1, 15, 1, mid)
        p.box(0, 4, 15, 4, deep)
        p.box(0, 5, 15, 5, OUT)
        for x in (3, 11):
            p.box(x, 1, x + 1, 5, deep)
    if "S" in sides:
        p.box(0, 13, 15, 13, OUT)
        p.box(0, 14, 15, 14, light)
        p.box(0, 15, 15, 15, T["seam"])
    return p


def dark(T, sides):
    """Ecruteak's darkness. Every cell of it looks the same away from the walls: the path cannot be seen."""
    low, glow = T["pit"]
    light, mid, darkw, deep = T["wood"]
    p = Cell(low)
    if "W" in sides:
        p.box(0, 0, 0, 15, deep)
        p.box(1, 0, 1, 15, glow)
    if "E" in sides:
        p.box(15, 0, 15, 15, deep)
        p.box(14, 0, 14, 15, glow)
    if "N" in sides:
        p.box(0, 0, 15, 0, T["seam"])
        p.box(0, 1, 15, 3, darkw)
        p.box(0, 4, 15, 5, deep)
        p.box(0, 6, 15, 7, glow)
        for x in (3, 11):
            p.box(x, 1, x + 1, 5, deep)
    if "S" in sides:
        p.box(0, 13, 15, 13, glow)
        p.box(0, 14, 15, 14, light)
        p.box(0, 15, 15, 15, T["seam"])
    return p


def debris(T, which, shade):
    """Burned Tower: what has come down from above, heaped."""
    p = floor(T, shade)
    light, mid, darkw, deep = T["wood"]
    ash = T["plaster"][0]
    cols = {"o": OUT, "a": ash, "b": light, "c": mid, "d": darkw, "w": ash}
    heaps = [
        ["................", "........oo......", ".......oabo.....", "..oo..oabco.....", ".oaao.obbco.oo..",
         ".oabbooabco.oao.", "..obbcobbcooabo.", "..oabccoccoabco.", ".oabbccdddabbco.", "oaabbcoabbccccdo",
         "oabbcdoabbcddddo", "obccddobccdwodo.", ".oddddooddddooo.", "..oooo..oooo...."],
        [".ooo............", ".oaboo..........", "..obbboo....oo..", "...occbbboooabo.", "....ooccbbbabco.",
         "......oocccbco..", "...oooooabcco...", "..oabbbabccooo..", ".oabccccccbbbbo.", "oabccddddccccbbo",
         "obccdo.oddddccco", ".oddo...oooddddo", "..oo.......oooo.", "................"],
        ["................", "....oo..........", "...owwo...ooo...", "..oaawo..oaabo..", ".oaabbooobabbco.",
         ".oabbcoabbbbcco.", "oabbccabbcccccdo", "obbccdbbccddddwo", "occddobccdoooddo", "oddoooccddoabooo",
         ".oo.oabbcdobbco.", "....obccddoccdo.", "....odddoooddo..", ".....ooo...oo..."],
        ["..........ooo...", ".........oabco..", "........oabco...", ".......oabco....", "..oo..oabcooo...",
         ".oaaooabcoaabo..", ".oabboabcoabbco.", "oabbcoabcobbcco.", "obbccoabcoccddoo", "occddoobcodddoab",
         ".odddoodddooobco", "..ooo.ooo...odo.", "............oo..", "................"],
    ]
    p.shadow(1, 13, 15, 15, T)
    p.art(heaps[which], cols, 0, 1)
    return p


def brokenwall(T, which):
    """The back wall burnt down to its boards, each broken off at its own height against the dark."""
    light, mid, darkw, deep = T["wood"]
    p = Cell(T["pit"][0])
    boards = [[(0, 4, 5), (5, 3, 2), (9, 4, 9), (14, 2, 7)], [(0, 3, 8), (4, 4, 4), (9, 3, 11), (13, 3, 3)]]
    for x, w, top in boards[which]:
        tips = [1, 0, 2, 1]     # splintered
        for i in range(w):
            y = top + tips[(i + x) % 4]
            p.box(x + i, y, x + i, 13, light if i == 0 else darkw if i == w - 1 else mid)
            p.dot(x + i, y, OUT)
            p.dot(x + i, y + 1, T["plaster"][0] if i < w - 1 else light)
    p.box(0, 12, 15, 12, light)     # the sill that is left
    p.box(0, 13, 15, 13, mid)
    p.box(0, 14, 15, 14, darkw)
    p.box(0, 15, 15, 15, OUT)
    return p


def boulder(T, shade):
    p = floor(T, shade)
    rocks = Image.open(ART / "cave_rocks.png").convert("RGBA")
    rock = rocks.crop((32, 0, 48, 16))
    tones = [OUT, (115, 99, 99), (148, 132, 123), (181, 165, 148), (214, 206, 189)]
    shades = sorted({c for c in rock.get_flattened_data() if c[3]}, key=lambda c: c[0] * 3 + c[1] * 6 + c[2])
    swap = {c: tones[n * len(tones) // len(shades)] + (255,) for n, c in enumerate(shades)}
    rock.putdata([swap.get(c, (0, 0, 0, 0)) for c in rock.get_flattened_data()])
    p.shadow(4, 11, 15, 15, T)
    # the dojo's training stone: the cave's big loose rock
    p.im.alpha_composite(rock)
    p.px = p.im.load()
    return p


def hole(T):
    """Where the floor has fallen in: boards broken off at odd lengths round the dark."""
    p = floor(T)
    light, mid, darkw, deep = T["wood"]
    ash = T["plaster"][0]
    rows = [(6, 8), (4, 11), (2, 10), (3, 13), (3, 14), (1, 12), (2, 11), (4, 14), (1, 13), (2, 12), (3, 14),
            (5, 9), (6, 7)]
    inside = {(x, y + 2) for y, (a, b) in enumerate(rows) for x in range(a, b + 1)}
    for x, y in inside:
        p.dot(x, y, T["pit"][0])
    for x, y in inside:
        if (x, y - 1) not in inside:    # the broken ends of the boards catch the light
            p.dot(x, y - 1, OUT)
        if (x, y + 1) not in inside:
            p.dot(x, y + 1, ash)
        if (x - 1, y) not in inside:
            p.dot(x - 1, y, OUT)
        if (x + 1, y) not in inside:
            p.dot(x + 1, y, ash)
    for x, y in inside:
        if (x, y - 1) not in inside or (x, y - 2) not in inside:
            p.dot(x, y, deep)
    p.box(9, 8, 10, 13, darkw)          # a joist left across the gap
    p.box(9, 8, 9, 13, mid)
    p.box(3, 10, 5, 11, T["pit"][1])
    return p


def burntladder(T):
    p = hole(T)
    light, mid = STONE[0], STONE[2]
    for x in (4, 10):
        p.box(x - 1, 0, x + 2, 13, OUT)
        p.box(x, 1, x, 12, light)
        p.box(x + 1, 1, x + 1, 12, mid)
    for y in (3, 7, 11):
        p.box(6, y - 1, 9, y + 1, OUT)
        p.box(6, y, 9, y, light)
    return p


# ------------------------------------------------------------------ the roof
TILE = ((255, 231, 132), (231, 181, 66), (165, 115, 33), (99, 66, 41))
SHADE_TILE = ((231, 181, 66), (189, 140, 49), (132, 90, 41), (82, 57, 41))
SKY = ((164, 213, 255), (213, 238, 255), (247, 247, 239))


def rooftile(side, col, edge):
    t = TILE if side == "l" else SHADE_TILE
    p = Cell(t[1])
    for x0 in (0, 8):       # rounded tiles running down the slope
        p.box(x0, 0, x0 + 1, 15, t[0])
        p.box(x0 + 5, 0, x0 + 6, 15, t[2])
        p.box(x0 + 7, 0, x0 + 7, 15, t[3])
        for y in (6, 14):
            p.box(x0, y, x0 + 6, y, t[2])
            p.box(x0 + 1, y + 1, x0 + 5, y + 1, t[0])
            p.dot(x0, y - 1, t[2])
            p.dot(x0 + 6, y - 1, t[3])
    if edge:
        red = THEMES["tin"]["wood"]
        x0 = 0 if side == "l" else 10
        p.box(x0, 0, x0 + 5, 15, OUT)
        p.box(x0 + 1, 0, x0 + 4, 15, red[1])
        p.box(x0 + 1, 0, x0 + 1, 15, red[0])
        p.box(x0 + 4, 0, x0 + 4, 15, red[2])
        for y in (3, 11):
            p.box(x0 + 1, y, x0 + 4, y + 2, TILE[1])
            p.box(x0 + 1, y, x0 + 4, y, TILE[0])
    return p


def roofwalk(half, shaded):
    T = THEMES["tin"]
    p = floor(T, "T" if shaded else "")
    red = T["wood"]
    x0 = 0 if half == "e" else 12       # "e" is the western cell of the walk (x = 8)
    p.box(x0, 0, x0 + 3, 15, OUT)
    inner = 1 if half == "e" else 0
    p.box(x0 + inner, 0, x0 + inner + 2, 15, red[1])
    p.box(x0 + inner, 0, x0 + inner, 15, red[0])
    p.box(x0 + inner + 2, 0, x0 + inner + 2, 15, red[2])
    p.box(x0 + inner, 7, x0 + inner + 2, 8, GOLD[0])
    return p


def ridge(half):
    """The beam along the top of the roof."""
    red = THEMES["tin"]["wood"]
    p = Cell(red[1])
    p.box(0, 0, 15, 15, red[1])
    x0 = 0 if half == "e" else 15
    p.box(x0, 0, x0, 15, OUT)
    a, b = (1, 4) if half == "e" else (11, 14)
    p.box(a, 0, b, 15, red[0] if half == "e" else red[2])
    if half == "e":
        p.box(9, 0, 15, 15, red[2])
        p.box(13, 0, 15, 15, GOLD[1])
        p.box(13, 0, 13, 15, GOLD[0])
        p.box(15, 0, 15, 15, GOLD[2])
    else:
        p.box(0, 0, 2, 15, GOLD[1])
        p.box(0, 0, 0, 15, GOLD[0])
        p.box(2, 0, 2, 15, GOLD[2])
    for y in (3, 11):
        p.box(0, y, 15, y, OUT)
        p.box(0, y + 1, 15, y + 1, GOLD[1])
    return p


def ridgeend(half):
    """The golden crest where the ridge beam stops: a great round tile with a boss and two horns."""
    p = ridge(half)
    big = Image.new("RGBA", (32, 16), (0, 0, 0, 0))
    q = big.load()

    def disc(cx, cy, rx, ry, rim):
        for y in range(16):
            for x in range(32):
                dx, dy = (x - cx) / rx, (y - cy) / ry
                d = dx * dx + dy * dy
                if d <= 1:
                    c = OUT if d > rim else GOLD[0] if dx + dy < -0.45 else GOLD[2] if dx + dy > 0.6 else GOLD[1]
                    q[x, y] = c + (255,)

    disc(5.5, 5, 4, 5.5, 0.55)
    disc(25.5, 5, 4, 5.5, 0.55)
    disc(15.5, 8.5, 10, 8, 0.72)
    disc(15.5, 9, 5, 4.5, 0.6)
    for x, y in ((15, 8), (14, 9), (15, 9), (16, 9)):
        q[x, y] = WHITE + (255,)
    p.im.alpha_composite(big.crop((0, 0, 16, 16) if half == "e" else (16, 0, 32, 16)))
    p.px = p.im.load()
    return p


def roofhatch():
    p = ladder(THEMES["tin"], False, "")
    return p


def sky(which):
    p = Cell(SKY[0])
    if which != "--":
        big = Image.new("RGBA", (48, 32), (0, 0, 0, 0))
        q = big.load()
        for cx, cy, rx, ry in ((14, 17, 11, 7), (26, 13, 12, 9), (35, 18, 10, 7)):
            for y in range(32):
                for x in range(48):
                    if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1:
                        q[x, y] = (SKY[2] if y < cy else SKY[1]) + (255,)
        i, j = int(which[0]), int(which[1])
        p.im.alpha_composite(big.crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16)))
        p.px = p.im.load()
    return p


def draw(theme, name):
    T = THEMES[theme]
    kind, _, rest = name.partition(":")
    parts = rest.split(":")
    if kind == "floor":
        knot = rest[-1] if rest[-1:] in ("k", "j") else ""
        return floor(T, rest.rstrip("kj"), knot)
    if kind == "boards":
        return boards(T, rest)
    if kind == "void":
        return Cell(BLACK)
    if kind == "backwall":
        return backwall(T, "w" if "w" in rest else "e" if "e" in rest else "", "p" if "p" in rest else "")
    if kind == "brokenwall":
        return brokenwall(T, int(rest))
    if kind == "rail":
        return rail(T, rest)
    if kind == "statuetop":
        return statue_top(T, parts[0], parts[1])
    if kind == "statuebase":
        return statue_base(T, rest)
    if kind == "gymstatue":
        return gym_statue(T, int(rest[0]), rest[1:])
    if kind == "painting":
        return painting(T, int(rest))
    if kind == "pillar":
        return pillar(T, int(rest[0]), int(rest[1]), int(rest[2:] or 0))
    if kind in ("ladderup", "ladderdown"):
        return ladder(T, kind == "ladderup", rest)
    if kind == "burntladder":
        return burntladder(T)
    if kind == "pad":
        return pad(T, rest)
    if kind == "mat":
        return mat(T, int(rest[0]), rest[1:])
    if kind == "pit":
        return pit(T, parts[0], parts[1])
    if kind == "dark":
        return dark(T, rest)
    if kind == "hole":
        return hole(T)
    if kind == "rubble":
        return debris(T, int(rest[0]), rest[1:])
    if kind == "boulder":
        return boulder(T, rest)
    if kind == "sky":
        return sky(rest)
    if kind == "tile":
        return rooftile(parts[0], int(parts[1][0]), parts[1][1:])
    if kind == "ridge":
        return ridge(rest)
    if kind == "ridgeend":
        return ridgeend(rest)
    if kind == "roofwalk":
        return roofwalk(rest[0], "T" in rest)
    if kind == "roofhatch":
        return roofhatch()
    raise SystemExit(f"make_tower_art: no picture for {name}")


def main():
    import sys
    sys.path.insert(0, str(HERE.parent))
    import retile_johto as r
    keys = {theme: list(FIXED.get(theme, [])) for theme in THEMES}
    for layout, theme in MAPS.items():
        c = r.Crystal(layout)
        for y in range(c.h):
            for x in range(c.w):
                k = key(c, x, y)
                if k not in keys[theme]:
                    keys[theme].append(k)
    for theme, names in keys.items():
        if "void" not in names:     # every map's border
            names.append("void")
        names += [f"{n}{bend:+d}" for n in names if n.startswith("pillar:") for bend in (-2, -1, 1, 2)]
        sheet = Image.new("RGBA", (16 * 16, 16 * ((len(names) + 15) // 16)), (0, 0, 0, 0))
        places = {}
        for n, name in enumerate(names):
            places[name] = [n % 16, n // 16]
            sheet.paste(draw(theme, name).im, (n % 16 * 16, n // 16 * 16))
        sheet.save(ART / f"tower_{theme}.png")
        (ART / f"tower_{theme}.json").write_text(json.dumps(places, indent=0) + "\n")
        print(theme, len(names), "pictures")


if __name__ == "__main__":
    main()
