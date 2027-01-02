#!/usr/bin/env python3
"""The insides of Johto's traditional houses, in FireRed's manner: its slate outline, light from the top left,
the Fighting Dojo's planks and timber, tatami in its muted greens. The family of make_tower_art.py.

As there, every cell is one whole picture chosen by what stands there and what is round it ('key'); this draws
each once into art/tradroom.png with its places in art/tradroom.json, and rules_tradroom.py puts them on the map.
"""
import json
from pathlib import Path

from PIL import Image

import make_tower_art as t

HERE = Path(__file__).resolve().parent
ART = HERE / "art"
Cell, OUT, GREY, WHITE, BLACK, GOLD, STONE, LEAF = t.Cell, t.OUT, t.GREY, t.WHITE, t.BLACK, t.GOLD, t.STONE, t.LEAF

MAPS = ["DanceTheater", "EcruteakItemfinderHouse", "KurtsHouse", "MahoganyMart1F", "Route39Barn", "WiseTriosRoom"]
# pictures that scripts put on the map: they stand first in the sheet, so that their places never move
FIXED = ["tatami:0", "stairwell", "stairs", "tatami:1"]

WOOD = ((230, 181, 115), (181, 132, 82), (140, 90, 57), (99, 66, 49))       # light to dark
BOARDS = dict(floor=WOOD[0], seam=WOOD[1], shade=WOOD[1], shseam=WOOD[2], wood=WOOD, cap=None)
PLASTER, PLASTER2 = (247, 239, 206), (222, 206, 165)
TATAMI, WEAVE, CLOTH, TATAMISH = (197, 214, 140), (172, 189, 115), (99, 123, 82), (148, 165, 99)
EARTH, SPECK, PALE = (181, 165, 140), (156, 140, 123), (205, 189, 165)
STRAW = ((247, 222, 132), (214, 181, 90), (165, 132, 66))
BLUE = ((156, 173, 231), (99, 115, 189), (66, 74, 140))
RED = ((231, 115, 90), (181, 66, 57), (99, 66, 49))

SHELVES = {0x004, 0x005, 0x006, 0x007}
BENCH = {0x00D, 0x00E, 0x014, 0x032, 0x033, 0x034, 0x035, 0x036, 0x037, 0x038, 0x039}
TABLE = {0x00F: (0, 0), 0x012: (1, 0), 0x011: (0, 1), 0x013: (1, 1)}
TATAMI_IDS = {0x008, 0x009, 0x010, 0x015, 0x017, 0x024}


def key(c, x, y):
    def at(x, y):
        return c.id(x, y) if 0 <= x < c.w and 0 <= y < c.h else -1

    ident = at(x, y)
    barn, wise = c.name == "Route39Barn", c.name == "WiseTriosRoom"
    parity = (x + y) % 2
    if ident == 0x001:
        if barn:
            return "barnwall:" + ("w" if x in (1, 6) else "")
        return "wall:" + ("p" if x % 4 == 0 else "r" if x == c.w - 1 else "")
    if ident in (0x008, 0x009):
        shade = "T" if y and (at(x, y - 1) in BENCH | SHELVES | {0x019, 0x01A, 0x03C}) else ""
        return f"tatami:{parity}{shade}"
    if ident in (0x015, 0x017):
        return f"tatami:{parity}{'S' if ident == 0x017 else 'R'}"
    if ident == 0x016:
        return f"tatami:{parity}B"
    if ident == 0x010:
        return f"cushion:{parity}"
    if ident == 0x003:
        shade = "T" if y and at(x, y - 1) in (0x001, 0x02F) else ""
        return f"boards:{shade}"
    if ident in TABLE:
        return "table:%d%d" % TABLE[ident]
    if ident in BENCH:
        sides = "".join(n for n, (dx, dy) in (("N", (0, -1)), ("E", (1, 0)), ("S", (0, 1)), ("W", (-1, 0)))
                        if at(x + dx, y + dy) in BENCH)
        item = {0x032: "ball", 0x033: "apricorns", 0x034: "vice", 0x038: "hammer", 0x039: "bowl",
                0x00E: "apricorn"}.get(ident, "")
        return f"bench:{sides}:{item}:{parity if 'S' not in sides else ''}"
    if ident in SHELVES:
        end = "w" if at(x - 1, y) not in SHELVES else "e" if at(x + 1, y) not in SHELVES else ""
        return f"wares:{'top' if ident < 0x006 else 'foot'}:{end}:{x % 2}"
    if ident == 0x028:
        join = "".join(n for n, (dx, dy) in (("N", (0, -1)), ("E", (1, 0)), ("S", (0, 1)), ("W", (-1, 0)))
                       if at(x + dx, y + dy) == 0x028)
        if barn:
            return f"fence:{join}"
        return f"lattice:{join}"
    if ident == 0x00A:
        return "sill:"
    if ident in (0x02C, 0x02D, 0x02E):
        return "sill:" + {0x02C: "4", 0x02D: "l", 0x02E: "r"}[ident]
    if ident == 0x00B:
        if barn:
            return f"straw:{(x * 3 + y * y + x * y) % 5 % 4}{'T' if y == 1 else ''}"
        return f"earth:{t.chance(c.name, x, y) % 2}"
    if ident == 0x00C:
        left = at(x + 1, y) == 0x00C
        return f"mat:{0 if left else 1}{'s' if barn else ''}"
    if ident in (0x026, 0x027):
        return f"sidemat:{ident - 0x026}"
    if ident == 0x025:
        return "ladderstairs" if wise else "stairs"
    # what stands against a wall
    names = {0x002: "radio", 0x019: "counter:top", 0x01A: "counter:foot", 0x01B: "cupboard:top",
             0x01D: "cupboard:foot", 0x01C: "books:top", 0x023: "books:top2", 0x01E: "books:foot",
             0x029: "drawers:top", 0x02B: "drawers:foot", 0x02A: "vases:foot", 0x01F: "photo:0", 0x020: "photo:1",
             0x02F: "shoji:", 0x03C: "stagefront", 0x031: "steps", 0x021: "screen:0", 0x018: "screen:1"}
    if ident in names:
        k = names[ident]
        if k == "shoji:":
            k += str(x % 2)
        return k
    raise SystemExit(f"make_tradroom_art: {c.name} ({x},{y}): Crystal {ident:03X}?")


# ------------------------------------------------------------------ floors
def tatami(mark):
    """Half of a mat two cells wide; mats lie like bricks."""
    half = int(mark[0])
    p = Cell(TATAMI)
    for y in range(3, 16, 3):
        p.box(0, y, 15, y, WEAVE)
    p.box(0, 0, 15, 1, CLOTH)
    p.box(0, 1, 15, 1, TATAMISH)
    if half == 0:
        p.box(0, 0, 0, 15, CLOTH)
        p.box(1, 2, 1, 15, TATAMISH)
    extra = mark[1:]

    def dim(x0, y0, x1, y1):
        swap = {TATAMI + (255,): WEAVE, WEAVE + (255,): TATAMISH, TATAMISH + (255,): CLOTH}
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if p.px[x, y] in swap:
                    p.dot(x, y, swap[p.px[x, y]])

    if extra == "T":
        dim(0, 0, 15, 4)
    if extra == "S":     # in front of a table or a screen, its left end
        dim(3, 0, 15, 4)
    if extra == "R":
        dim(0, 0, 13, 4)
    if extra == "B":     # in front of the end of a work bench
        dim(0, 0, 13, 5)
    return p


def boards(shade):
    return t.floor(BOARDS, shade)


def earth(which):
    p = Cell(EARTH)
    for x, y in (((2, 3), (9, 1), (13, 7), (5, 10), (11, 13), (1, 14)),
                 ((6, 2), (14, 4), (3, 7), (10, 9), (7, 14), (13, 12)))[which]:
        p.dot(x, y, SPECK)
        p.dot(x + 1, y, SPECK)
        p.dot(x, y - 1, PALE)
    return p


def straw(which, shade):
    """Trodden earth with straw lying about in loose tufts: not every cell has one."""
    p = earth(which % 2)
    o = STRAW[2]
    tufts = [
        [".....a..........", "....aa...b......", "..aab...ab......", ".ab.baaab.......", "....ccbbaa......",
         "...cc..c.bb....."],
        ["..........a.....", "...b.....ab.....", "....ba..ab......", ".aaaabbab.......", "...bbccabaaa....",
         "......c..ccbb..."],
        ["......b.........", "......c....a....", "...........ab...", "............ac..", "................",
         "................"],
        ["................", "..a.............", "...ab...........", "....bc..........", "................",
         "................"],
    ]
    p.art(tufts[which], {"a": STRAW[0], "b": STRAW[1], "c": o}, (0, 1, 2, 5)[which], (3, 8, 2, 9)[which])
    if which < 2:
        p.art(["a.....", ".ab...", "...b.."], {"a": STRAW[1], "b": o}, 9 - which * 7, 12 - which * 11)
    if "T" in shade:
        swap = {EARTH + (255,): SPECK, PALE + (255,): EARTH}
        for y in range(4):
            for x in range(16):
                if p.px[x, y] in swap:
                    p.dot(x, y, swap[p.px[x, y]])
    return p


def sill(shoes):
    """The edge of the raised floor, and the earth of the entrance below it."""
    p = earth(0)
    light, mid, dark, deep = WOOD
    p.box(0, 0, 15, 2, light)
    p.box(0, 3, 15, 3, mid)
    p.box(0, 4, 15, 5, dark)
    p.box(0, 6, 15, 6, OUT)
    p.box(0, 7, 15, 7, SPECK)
    for x in {"4": (1, 9), "l": (1,), "r": (9,), "": ()}[shoes]:
        for dx in (0, 4):   # a pair of sandals with red thongs
            p.art([".o.", "oao", "aro", "rar", "oao", "obo", ".o."],
                  {"o": OUT, "a": WOOD[0], "b": WOOD[2], "r": RED[1]}, x + dx, 8)
    return p


def mat(half, barn):
    p = straw(0, "") if barn else earth(0)
    p.im.alpha_composite(Image.open(ART / "rooms.png").convert("RGBA").crop((half * 16, 0, half * 16 + 16, 16)))
    p.px = p.im.load()
    return p


def sidemat(which):
    p = boards("")
    bits = Image.open(ART / "bits.png").convert("RGBA")
    p.im.alpha_composite(bits.crop((0, which * 16, 16, which * 16 + 16)))
    p.px = p.im.load()
    return p


def cushion(half):
    p = tatami(str(half))
    p.box(3, 13, 14, 14, TATAMISH)
    p.box(2, 2, 13, 13, OUT)
    p.box(3, 1, 12, 1, OUT)
    p.box(3, 14, 12, 14, OUT)
    p.box(3, 2, 12, 13, BLUE[1])
    p.box(3, 2, 12, 2, BLUE[0])
    p.box(3, 2, 3, 12, BLUE[0])
    p.box(3, 13, 12, 13, BLUE[2])
    p.box(12, 3, 12, 13, BLUE[2])
    p.art(["..ww..", ".wwww.", "..ww..", "ww..ww", "ww..ww"], {"w": WHITE}, 5, 5)
    return p


# ------------------------------------------------------------------ walls
def wall(mark):
    p = Cell(PLASTER)
    light, mid, dark, deep = WOOD
    p.box(0, 0, 15, 0, OUT)
    p.box(0, 1, 15, 1, mid)
    p.box(0, 2, 15, 2, dark)
    p.box(0, 3, 15, 4, PLASTER2)
    p.box(0, 11, 15, 11, dark)
    p.box(0, 12, 15, 12, mid)
    p.box(0, 13, 15, 14, dark)
    p.box(0, 15, 15, 15, OUT)
    for x in (3, 11):
        p.box(x, 13, x, 14, deep)
    if mark:
        x0 = 13 if mark == "r" else 0
        p.box(x0, 1, x0 + 2, 14, dark)
        p.box(x0, 1, x0, 14, mid)
        p.box(x0 + 2, 1, x0 + 2, 14, deep)
    return p


def barnwall(window):
    light, mid, dark, deep = WOOD
    p = Cell(mid)
    for x in (0, 8):
        p.box(x, 0, x, 15, dark)
        p.box(x + 1, 0, x + 1, 15, light)
        p.box(x + 7, 0, x + 7, 15, dark)
    p.box(0, 0, 15, 0, OUT)
    p.box(0, 1, 15, 2, deep)
    p.box(0, 14, 15, 14, deep)
    p.box(0, 15, 15, 15, OUT)
    if window:
        p.box(2, 4, 13, 11, OUT)
        p.box(3, 5, 12, 10, (156, 206, 255))
        p.box(3, 5, 12, 6, (206, 231, 255))
        p.box(7, 5, 8, 10, light)
        p.box(3, 10, 12, 10, light)
    return p


def shoji(half):
    """The theatre's back: paper screens on a dark frame."""
    light, mid, dark, deep = WOOD
    p = Cell(WHITE)
    p.box(0, 0, 15, 0, OUT)
    p.box(0, 1, 15, 2, dark)
    p.box(0, 1, 15, 1, mid)
    for x in (5, 10):
        p.box(x, 3, x, 12, PLASTER2)
    for y in (6, 9):
        p.box(0, y, 15, y, PLASTER2)
    x = 0 if half == 0 else 14
    p.box(x, 3, x + 1, 12, dark)
    p.box(x if half == 0 else x + 1, 3, x if half == 0 else x + 1, 12, OUT)
    p.box(0, 13, 15, 13, mid)
    p.box(0, 14, 15, 14, dark)
    p.box(0, 15, 15, 15, OUT)
    return p


# ------------------------------------------------------------------ furniture
def stand():
    """The wooden floor of an alcove, in the shadow of what stands in it."""
    p = boards("T")
    p.shadow(2, 13, 15, 15, BOARDS)
    return p


def case(p, part, x0=1, x1=14):
    """The body of a tall piece of furniture two cells high."""
    light, mid, dark, deep = WOOD
    if part == "top":
        p.box(x0, 2, x1, 15, OUT)
        p.box(x0 + 1, 3, x1 - 1, 5, light)
        p.box(x0 + 1, 6, x1 - 1, 6, deep)
        p.box(x0 + 1, 7, x1 - 1, 15, dark)
        p.box(x0 + 1, 7, x0 + 1, 15, mid)
    else:
        p.box(x0, 0, x1, 14, OUT)
        p.box(x0 + 1, 0, x1 - 1, 12, dark)
        p.box(x0 + 1, 0, x0 + 1, 12, mid)
        p.box(x0 + 1, 13, x1 - 1, 13, deep)
    return p


def onwall():
    return wall("")


def books(part):
    p = case(onwall() if part != "foot" else stand(), "foot" if part == "foot" else "top")

    def row(y, colours, widths):
        x = 3
        for w, col in zip(widths, colours):
            if col is not None:
                p.box(x, y, x + w - 1, y + 4, col)
                p.box(x, y + 1, x + w - 1, y + 1, WHITE)
            x += w

    wells = {"top": [(8, [RED[1], BLUE[1], LEAF[1], None, PLASTER2, RED[0]], (2, 2, 2, 1, 2, 1))],
             "top2": [(8, [BLUE[0], PLASTER2, RED[1], LEAF[0], None, BLUE[1]], (2, 2, 1, 2, 1, 2))],
             "foot": [(1, [LEAF[1], RED[0], PLASTER2, BLUE[1], None, RED[1]], (2, 1, 2, 2, 1, 2)),
                      (7, [PLASTER2, None, BLUE[0], RED[1], LEAF[0], BLUE[1]], (2, 1, 2, 2, 1, 2))]}
    for y, colours, widths in wells[part]:
        p.box(2, y - 1 if y > 1 else 0, 13, y + 4, WOOD[3])
        row(y, colours, widths)
        p.box(2, y + 5, 13, y + 5, WOOD[0])
    return p


def cupboard(part):
    light, mid, dark, deep = WOOD
    p = case(onwall() if part == "top" else stand(), part)
    y0, y1 = (7, 15) if part == "top" else (0, 11)
    for x0 in (3, 8):
        p.box(x0, y0 + 1, x0 + 4, y1 - 1, mid)
        p.box(x0, y0 + 1, x0 + 4, y0 + 1, light)
        p.box(x0, y0 + 1, x0, y1 - 1, light)
        p.box(x0, y1 - 1, x0 + 4, y1 - 1, deep)
        for x in (x0 + 2,):
            p.box(x, y0 + 3, x, y1 - 3, dark)
    for x in (6, 9):
        p.box(x, (y0 + y1) // 2, x, (y0 + y1) // 2 + 1, GOLD[0])
    return p


def drawers(part):
    light, mid, dark, deep = WOOD
    p = case(onwall() if part == "top" else stand(), part)
    ys = (8, 12) if part == "top" else (1, 5, 9)
    for y in ys:
        p.box(3, y, 12, y + 2, mid)
        p.box(3, y, 12, y, light)
        p.box(3, y + 2, 12, y + 2, deep)
        p.box(7, y + 1, 8, y + 1, GOLD[0])
        p.dot(3, y + 1, OUT)
        p.dot(12, y + 1, OUT)
    return p


def vases(part):
    p = case(stand(), "foot")
    p.box(2, 0, 13, 11, WOOD[3])
    p.box(2, 6, 13, 6, WOOD[0])
    p.art([".oo.", "obbo", "obco", "obbo", ".oo."], {"o": OUT, "b": BLUE[0], "c": WHITE}, 3, 1)
    p.art(["oooo", "orro", "orco", "orro", "oooo"], {"o": OUT, "r": RED[0], "c": GOLD[0]}, 9, 1)
    p.art(["ooooooooo", "oppppppqo", "oooooooqo", "oppppppqo", "ooooooooo"],
          {"o": OUT, "p": PLASTER, "q": PLASTER2}, 3, 7)
    return p


def shrine(part):
    """Kurt's statue of the forest's protector, in its little wooden shrine."""
    light, mid, dark, deep = WOOD
    if part == "top":
        p = onwall()
        p.art([".......oo.......", ".....ooaaoo.....", "...ooaabbaaoo...", ".ooaabbbbbbaaoo.", "oaabbbbbbbbbbaao",
               "oooooooooooooooo"], {"o": OUT, "a": light, "b": mid}, 0, 2)
        p.box(2, 8, 13, 15, OUT)
        p.box(3, 8, 12, 15, deep)
        p.box(3, 8, 3, 15, mid)
        p.box(12, 8, 12, 15, mid)
        p.art(["...o....", "....o...", "..oooo..", ".oggggo.", ".ogkgko.", ".oggggo."],
              {"o": OUT, "g": LEAF[0], "k": OUT}, 4, 10)
    else:
        p = stand()
        p.box(2, 0, 13, 7, OUT)
        p.box(3, 0, 12, 6, deep)
        p.box(3, 0, 3, 6, mid)
        p.box(12, 0, 12, 6, mid)
        p.art(["..oggo..", ".oggggo.", "og.gg.go", "..ogGo..", "..oGGo..", "..o..o.."],
              {"o": OUT, "g": LEAF[0], "G": LEAF[1]}, 4, 0)
        p.box(1, 7, 14, 14, OUT)
        p.box(2, 8, 13, 9, light)
        p.box(2, 10, 13, 13, mid)
        p.box(2, 13, 13, 13, dark)
        p.box(5, 11, 10, 12, PLASTER)
    return p


def radio():
    p = stand()
    light, mid, dark, deep = WOOD
    p.box(1, 9, 14, 15, OUT)
    p.box(2, 10, 13, 11, light)
    p.box(3, 12, 4, 14, dark)
    p.box(11, 12, 12, 14, dark)
    for i in range(6):
        p.dot(11 + i // 2, 5 - i, OUT)
    p.box(2, 3, 13, 10, OUT)
    p.box(3, 4, 12, 9, STONE[1])
    p.box(3, 4, 12, 4, STONE[0])
    p.box(3, 9, 12, 9, STONE[2])
    p.box(4, 5, 7, 8, OUT)
    for x in (5, 7):
        p.box(x - 1, 6, x - 1, 7, STONE[2])
    p.box(9, 5, 11, 5, GOLD[0])
    p.box(9, 7, 9, 8, RED[1])
    p.box(11, 7, 11, 8, OUT)
    return p


def photo(half):
    """A framed photograph, two cells wide: a young man in a white coat."""
    p = wall("")
    big = Image.new("RGBA", (32, 16), (0, 0, 0, 0))
    q = big.load()

    def box(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                q[x, y] = c + (255,)

    box(6, 1, 25, 14, OUT)
    box(7, 2, 24, 13, GOLD[1])
    box(7, 2, 24, 2, GOLD[0])
    box(9, 4, 22, 11, PALE)
    box(9, 9, 22, 11, SPECK)
    box(13, 4, 18, 5, WOOD[2])
    box(14, 6, 17, 7, PLASTER)
    box(12, 8, 19, 11, WHITE)
    box(15, 8, 16, 11, BLUE[1])
    p.im.alpha_composite(big.crop((half * 16, 0, half * 16 + 16, 16)))
    p.px = p.im.load()
    return p


def table(col, row):
    """A low table two cells square."""
    base = [[tatami("0"), tatami("1")], [tatami("1"), tatami("0")]]
    big = Image.new("RGBA", (32, 32))
    for j in range(2):
        for i in range(2):
            big.paste(base[j][i].im, (i * 16, j * 16))
    q = big.load()
    light, mid, dark, deep = WOOD

    def box(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                q[x, y] = c + (255,)

    box(3, 30, 30, 31, TATAMISH)
    box(29, 6, 30, 31, TATAMISH)
    box(1, 2, 28, 26, OUT)
    box(2, 3, 27, 22, mid)
    box(2, 3, 27, 4, light)
    box(2, 3, 3, 22, light)
    box(26, 5, 27, 22, dark)
    for y in (9, 15):
        box(5, y, 24, y, dark)
    box(2, 23, 27, 25, dark)
    box(2, 23, 27, 23, deep)
    for x in (2, 24):
        box(x, 26, x + 3, 30, OUT)
        box(x + 1, 26, x + 2, 29, dark)
    # a pot of tea and two cups
    box(11, 7, 18, 13, OUT)
    box(12, 8, 17, 12, BLUE[1])
    box(12, 8, 14, 9, BLUE[0])
    box(19, 9, 20, 10, OUT)
    for x, y in ((7, 16), (20, 16)):
        box(x, y, x + 3, y + 3, OUT)
        box(x + 1, y + 1, x + 2, y + 2, WHITE)
    p = Cell()
    p.im.paste(big.crop((col * 16, row * 16, col * 16 + 16, row * 16 + 16)), (0, 0))
    p.px = p.im.load()
    return p


def screen(half):
    """The theatre's folding screen: gold leaf with flowers, in six leaves."""
    base = Image.new("RGBA", (32, 16))
    base.paste(tatami("0").im, (0, 0))
    base.paste(tatami("1").im, (16, 0))
    q = base.load()

    def box(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                q[x, y] = c + (255,)

    for n in range(6):
        x0, up = 1 + n * 5, n % 2
        box(x0, up, x0 + 4, 14 + up, OUT)
        box(x0 + 1, up + 1, x0 + 3, 12 + up, GOLD[1] if up else GOLD[0])
        box(x0 + 1, 13 + up, x0 + 3, 13 + up, WOOD[2])
    for cx, cy in ((5, 5), (13, 8), (23, 4), (27, 10)):
        box(cx - 1, cy, cx + 1, cy, RED[0])
        box(cx, cy - 1, cx, cy + 1, RED[0])
        box(cx, cy, cx, cy, WHITE)
    for x, y in ((7, 8), (8, 9), (9, 9), (10, 10), (17, 6), (18, 5), (19, 5), (20, 6)):
        box(x, y, x + 1, y, LEAF[1])
    p = Cell()
    p.im.paste(base.crop((half * 16, 0, half * 16 + 16, 16)), (0, 0))
    p.px = p.im.load()
    return p


def stagefront():
    light, mid, dark, deep = WOOD
    p = Cell(RED[1])
    p.box(0, 0, 15, 2, light)
    p.box(0, 3, 15, 3, dark)
    p.box(0, 4, 15, 4, OUT)
    for x in (0, 8):
        p.box(x, 5, x + 1, 12, RED[0])
        p.box(x + 5, 5, x + 6, 12, RED[2])
    p.box(0, 5, 15, 5, RED[2])
    p.box(0, 13, 15, 13, GOLD[1])
    p.box(0, 14, 15, 14, OUT)
    p.box(0, 15, 15, 15, TATAMISH)
    return p


def steps():
    light, mid, dark, deep = WOOD
    p = Cell(mid)
    for y in (0, 5, 10):
        p.box(0, y, 15, y + 2, light)
        p.box(0, y + 3, 15, y + 3, dark)
        p.box(0, y + 4, 15, y + 4, deep)
    p.box(0, 15, 15, 15, OUT)
    p.box(0, 0, 1, 15, deep)
    p.box(14, 0, 15, 15, deep)
    p.box(0, 0, 0, 15, OUT)
    p.box(15, 0, 15, 15, OUT)
    return p


def counter(part):
    """A shop counter running down the room."""
    light, mid, dark, deep = WOOD
    p = tatami("0" if part == "top" else "1")
    if part == "top":
        p.box(2, 1, 13, 15, OUT)
        p.box(3, 2, 12, 15, mid)
        p.box(3, 2, 12, 3, light)
        p.box(3, 2, 4, 15, light)
        p.box(11, 4, 12, 15, dark)
        p.box(5, 6, 10, 10, OUT)
        p.box(6, 7, 9, 9, STONE[0])
        p.box(7, 8, 9, 9, STONE[1])
    else:
        p.box(2, 0, 13, 15, OUT)
        p.box(3, 0, 12, 8, mid)
        p.box(3, 0, 4, 8, light)
        p.box(11, 0, 12, 8, dark)
        p.box(3, 9, 12, 14, dark)
        p.box(3, 9, 12, 9, deep)
        p.box(5, 11, 10, 13, mid)
        p.box(14, 5, 15, 15, TATAMISH)
    return p


def wares(part, end, which):
    """The souvenir shop's shelves."""
    light, mid, dark, deep = WOOD
    p = Cell(deep)
    if part == "top":
        p.box(0, 0, 15, 0, OUT)
        p.box(0, 1, 15, 2, light)
        p.box(0, 3, 15, 3, dark)
        shelf = 12
    else:
        shelf = 7
    p.box(0, shelf, 15, shelf, light)
    p.box(0, shelf + 1, 15, shelf + 1, mid)
    p.box(0, shelf + 2, 15, shelf + 2, OUT)
    if part == "foot":
        p.box(0, 10, 15, 13, dark)
        p.box(3, 11, 12, 12, mid)
        p.box(0, 14, 15, 14, OUT)
        p.box(0, 15, 15, 15, (156, 140, 123))
    else:
        p.box(0, 15, 15, 15, deep)
    doll = [".o....o.", ".oo..oo.", ".owwwwo.", "owkwwkwo", "owwrrwwo", ".oyyyyo.", "owwyywwo", ".oooooo."]
    jar = ["..oooo..", "..oyyo..", ".obbbbo.", "obBbbbbo", "obBbbbbo", "obbbbbbo", ".obbbbo.", "..oooo.."]
    box = ["oooooooo", "orrwwrro", "orrwwrro", "owwwwwwo", "orrwwrro", "orrwwrro", "orrwwrro", "oooooooo"]
    cols = {"o": OUT, "w": WHITE, "k": OUT, "r": RED[1], "y": GOLD[1], "b": BLUE[1], "B": BLUE[0]}
    thing = (doll, jar) if part == "top" else (box, doll)
    p.art(thing[which], cols, 4, shelf - 8 if part == "top" else 0)
    if end == "w":
        p.box(0, 0, 0, 15, OUT)
        p.box(1, 1, 1, 14, mid)
    if end == "e":
        p.box(15, 0, 15, 15, OUT)
        p.box(14, 1, 14, 14, dark)
    return p


def bench(sides, item, parity):
    """Kurt's work bench: thick boards, with the front of it where it ends towards the room."""
    light, mid, dark, deep = WOOD
    p = tatami(parity or "0")
    n, e, s, w = (d in sides for d in "NESW")
    x0, x1 = 0 if w else 1, 15 if e else 14
    y0, y1 = 0 if n else 2, 15 if s else 9
    p.box(x0, y0, x1, y1, mid)
    for y in (4, 8, 12):
        if y0 < y < y1:
            p.box(x0, y, x1, y, dark)
    if not n:
        p.box(x0, y0, x1, y0, OUT)
        p.box(x0, y0 + 1, x1, y0 + 1, light)
    if not w:
        p.box(x0, y0, x0, y1, OUT)
        p.box(x0 + 1, y0 + 1, x0 + 1, y1, light)
    if not e:
        p.box(x1, y0, x1, y1, OUT)
        p.box(x1 - 1, y0 + 1, x1 - 1, y1, dark)
    if not s:
        p.box(x0, 10, x1, 10, light)
        p.box(x0, 11, x1, 13, dark)
        p.box(x0, 11, x1, 11, deep)
        p.box(x0, 14, x1, 14, OUT)
        p.box(x0, 15, x1, 15, TATAMISH)
        for x, here in ((x0, not w), (x1 - 2, not e)):
            if here:
                p.box(x, 10, x + 2, 15, OUT)
                p.box(x + 1, 10, x + 1, 14, dark)

    def ball(x, y, c):
        p.art([".ooo.", "owcco", "occco", "occco", ".ooo."], {"o": OUT, "c": c, "w": WHITE}, x, y)

    if item == "apricorn":
        ball(5, 3, RED[0])
    if item == "ball":
        p.art([".ooo.", "orrro", "ooooo", "owwwo", ".ooo."], {"o": OUT, "r": RED[0], "w": WHITE}, 6, 3)
    if item == "apricorns":
        ball(2, 2, BLUE[0])
        ball(9, 4, GOLD[1])
    if item == "vice":
        p.box(4, 3, 11, 8, OUT)
        p.box(5, 4, 10, 7, STONE[1])
        p.box(5, 4, 10, 4, STONE[0])
        p.box(7, 4, 8, 7, STONE[3])
        p.box(11, 5, 13, 6, OUT)
    if item == "hammer":
        p.box(8, 2, 13, 6, OUT)
        p.box(9, 3, 12, 5, STONE[1])
        p.box(9, 3, 12, 3, STONE[0])
        for i in range(6):
            p.box(8 - i, 5 + i // 2, 9 - i, 6 + i // 2, light)
            p.dot(9 - i, 7 + i // 2, OUT)
    if item == "bowl":
        p.art([".oooooo.", "oggrrwwo", "obbbbbbo", ".obbbbo.", "..oooo.."],
              {"o": OUT, "g": LEAF[0], "r": RED[0], "w": PLASTER, "b": BLUE[1]}, 4, 3)
    return p


def lattice(join):
    """The Wise Trio's low partitions: the towers' railing, in red."""
    return t.rail(BOARDS, join)


def fence(join):
    """The barn's stalls: a post and rail fence with the straw seen through it."""
    p = straw(1, "")
    light, mid, dark, deep = WOOD
    e, w = "E" in join, "W" in join
    x0, x1 = 0 if w else 1, 15 if e else 14
    for y in (3, 9):
        p.box(x0, y, x1, y, OUT)
        p.box(x0, y + 1, x1, y + 1, light)
        p.box(x0, y + 2, x1, y + 2, mid)
        p.box(x0, y + 3, x1, y + 3, OUT)
    for x in (2, 10):
        p.box(x - 1, 1, x + 4, 14, OUT)
        p.box(x, 2, x + 3, 13, mid)
        p.box(x, 2, x, 13, light)
        p.box(x + 3, 2, x + 3, 13, dark)
        p.box(x, 2, x + 3, 3, light)
        p.box(x - 1, 15, x + 5, 15, SPECK)
    return p


def stairwell():
    """Behind the shop's hidden stair: the open trap, railed."""
    light, mid, dark, deep = WOOD
    p = tatami("1")
    p.box(0, 2, 15, 15, OUT)
    p.box(1, 3, 14, 15, BLACK)
    p.box(1, 3, 14, 4, light)
    p.box(1, 5, 14, 5, dark)
    for x in (1, 7, 13):
        p.box(x, 3, x + 1, 11, mid)
        p.box(x, 3, x, 11, light)
        p.box(x, 12, x + 1, 12, OUT)
    return p


def stairs():
    light, mid, dark, deep = WOOD
    p = tatami("1")
    p.box(0, 0, 15, 15, OUT)
    p.box(1, 0, 14, 15, BLACK)
    for n, (y, inset, face) in enumerate(((11, 1, light), (7, 2, mid), (3, 3, dark), (0, 4, deep))):
        p.box(inset, y, 15 - inset, y + 2, face)
        p.box(inset, y + 3, 15 - inset, y + 3, OUT)
    p.box(1, 15, 14, 15, light)
    return p


def ladderstairs():
    """The stair down from the Wise Trio's room: steps going down to the left into a railed well."""
    light, mid, dark, deep = WOOD
    p = boards("")
    p.box(0, 0, 15, 15, OUT)
    p.box(1, 1, 14, 14, BLACK)
    for x, top, face, side in ((11, 2, light, mid), (8, 4, light, mid), (5, 6, mid, dark), (2, 8, dark, deep)):
        p.box(x, top, x + 2, 13, face)
        p.box(x, top, x, 13, side)
        p.box(x, top - 1, x + 2, top - 1, OUT)
    p.box(1, 1, 14, 1, mid)     # the rail at the back of the well
    p.box(1, 2, 14, 2, deep)
    p.box(14, 2, 14, 14, light)
    return p


def draw(name):
    kind, _, rest = name.partition(":")
    parts = rest.split(":")
    if kind == "void":
        return Cell(BLACK)
    if kind == "wall":
        return wall(rest)
    if kind == "barnwall":
        return barnwall(rest)
    if kind == "tatami":
        return tatami(rest)
    if kind == "cushion":
        return cushion(int(rest))
    if kind == "boards":
        return boards(rest)
    if kind == "earth":
        return earth(int(rest))
    if kind == "straw":
        return straw(int(rest[0]), rest[1:])
    if kind == "sill":
        return sill(rest)
    if kind == "mat":
        return mat(int(rest[0]), rest[1:])
    if kind == "sidemat":
        return sidemat(int(rest))
    if kind == "table":
        return table(int(rest[0]), int(rest[1]))
    if kind == "screen":
        return screen(int(rest))
    if kind == "bench":
        return bench(*parts)
    if kind == "wares":
        return wares(parts[0], parts[1], int(parts[2]))
    if kind == "lattice":
        return lattice(rest)
    if kind == "fence":
        return fence(rest)
    if kind == "photo":
        return photo(int(rest))
    if kind == "shoji":
        return shoji(int(rest))
    if kind in ("books", "cupboard", "drawers", "vases", "shrine", "counter"):
        return globals()[kind](rest)
    return globals()[kind]()


def main():
    import sys
    sys.path.insert(0, str(HERE.parent))
    import retile_johto as r
    names = list(FIXED) + ["shrine:top", "shrine:foot", "void"]
    for layout in MAPS:
        c = r.Crystal(layout)
        for y in range(c.h):
            for x in range(c.w):
                k = key(c, x, y)
                if k not in names:
                    names.append(k)
    sheet = Image.new("RGBA", (16 * 16, 16 * ((len(names) + 15) // 16)), (0, 0, 0, 0))
    places = {}
    for n, name in enumerate(names):
        places[name] = [n % 16, n // 16]
        sheet.paste(draw(name).im, (n % 16 * 16, n // 16 * 16))
    sheet.save(ART / "tradroom.png")
    (ART / "tradroom.json").write_text(json.dumps(places, indent=0) + "\n")
    print(len(names), "pictures")


if __name__ == "__main__":
    main()
