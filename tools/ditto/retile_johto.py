#!/usr/bin/env python3
"""Draw Johto's maps in FireRed's tiles.

import_crystal.py converts every Johto map from Crystal: size, collision, elevation and behaviour of
every cell, with Crystal's own Game Boy pictures. This tool changes the pictures and nothing else: it
reads that Crystal grid (tools/ditto/johto_retile/crystal/<Layout>.bin) and a drawing of the map in
FireRed's metatiles, and writes the map.bin and border.bin the game uses, with the tilesets they need.

    python3 tools/ditto/retile_johto.py                    # build everything, then --check
    python3 tools/ditto/retile_johto.py --only NewBarkTown Route29   # only the sets these maps are in
    python3 tools/ditto/retile_johto.py --check            # prove that only pictures changed; lint the pictures
    python3 tools/ditto/retile_johto.py --show NewBarkTown out.png   # Crystal beside the new look, with a grid
    python3 tools/ditto/retile_johto.py --sheet PalletTown out.png   # a source tileset's metatiles with their ids
    python3 tools/ditto/retile_johto.py --crystal NewBarkTown        # the Crystal metatile ids of a map, as text
    python3 tools/ditto/retile_johto.py --firered PalletTown out.png # a FireRed map's metatile ids and picture, to copy from
    python3 tools/ditto/retile_johto.py --where PalletTown:281       # FireRed maps that use a metatile, and its neighbours
    python3 tools/ditto/retile_johto.py --todo             # layouts that have no drawing yet

THE DRAWINGS are text files, tools/ditto/johto_retile/<Layout>.txt:

    set NewBark             # the tileset this map goes into; maps may share one
    primary General         # General (outdoors, caves) or Building (rooms); maps of one set share it
    rules outdoor           # optional: draws the whole map first (johto_retile/rules_<name>.py)
    alias tb = PalletTown:281
    like OlivineTimsHouse   # optional: take another layout's drawing (same size) as the start
    at 4 0                  # write tokens over the map from cell (4,0); rows until a blank line
    tb tb . G:001           # '.' leaves the cell as it is
                            # (blank line)
    put house_red 4 2       # write the stamp 'house_red' with its top left at (4,2)
    fill 0 0 5 3 = G:001    # x y width height
    include towns           # aliases and stamps from johto_retile/towns.inc
    each 2A1 = Lab:2B0      # every cell whose CRYSTAL metatile is 2A1 (not yet drawn by 'at')
    border = G:01C G:01D G:014 G:015       # the 2x2 border (default: the rules', else black)
    extra GYM_BRIDGE 0B3 = CeruleanGym:290 # a picture only scripts use: it gets a constant
                                           # METATILE_Johto_<Set>_GYM_BRIDGE, with the behaviour of Crystal's 0B3
    ok 4 5 reason           # silence the lint at a cell

A TOKEN is a picture of one cell:
    PalletTown:281      metatile 281 (hex) of FireRed's tileset Kanto<PalletTown> with its primary;
                        G: is General, B: Building (ids below 280); Em/<Name>: an Emerald tileset
    art:tower@2,5       16x16 cell (2,5) of tools/ditto/johto_retile/art/tower.png (transparent = see-through)
    a+b                 b drawn over a. b's own grass or floor backing is dropped if b has one
    /h /v               mirrored left-right, upside down (PalletTown:281/h)
    /u  /o              drawn under people, or its upper layer over people (default: as FireRed has it)
    q(a,b,c,d)          quarters: top left from a, top right from b, bottom left from c, bottom right from d
    mid(a,b,c,d)        the middle 16x16 of the 2x2 cells a b / c d (a thing FireRed centres on a corner)
    +a                  a over what the cell already has (a roof's top over the grass behind it: +a/o)
    alias names work anywhere a token does.

A STAMP, in an .inc file or the drawing itself, is rows of tokens between 'stamp NAME' and a blank line.

A metatile keeps FireRed's id when it is one of the primary's own (so its animations and the engine's
special cases work); everything else is copied into the set's own tileset: at most 384 metatiles, 384
tiles and 6 palettes a set. Cells within sight of a map connection are seen with the neighbour's tileset
loaded, so what is used there goes into a part that is the same in every outdoor set; keep map edges to
General's own pictures as far as possible.
"""
import argparse
import collections
import functools
import importlib
import json
import random
import re
import struct
import sys
from pathlib import Path

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import render_map  # noqa: E402
from render_map import REPO, Tileset, tileset_dirs  # noqa: E402

HERE = REPO / "tools/ditto/johto_retile"
sys.path.insert(0, str(HERE))
CRYSTAL = HERE / "crystal"
OUT = REPO / "data/tilesets/secondary"
BEGIN = "// BEGIN ditto:retile_johto (generated, do not edit by hand)"
END = "// END ditto:retile_johto"
ANIM_STEP = 16  # game frames each picture of an animated tile stays, as in Crystal
CONSTANTS = REPO / "include/constants/ditto_johto_metatiles.h"
LAYOUTS = REPO / "data/layouts/layouts.json"
PRIMARY = 640            # tiles and metatiles that come with the primary (512 + 128 of overflow)
ROOM = 1024 - PRIMARY    # what a set may add
OWN_PALS = range(7, 13)
SIGHT, SIGHT_Y = 8, 5    # cells across a connection that are drawn with the neighbour's tileset
NORMAL, COVERED, SPLIT = 0, 1, 2   # layer types: 1 = everything under people


def die(text):
    sys.exit("retile_johto: " + text)


# ------------------------------------------------------------------ pictures
def c15(c):
    """A colour as the console has it (5 bits a channel), so equal colours compare equal."""
    return (c[0] >> 3, c[1] >> 3, c[2] >> 3)


def c24(c):
    return tuple((v << 3) | (v >> 2) for v in c)


class Quad:
    """8x8 pixels (15-bit colour or None) and, if it is a tile of the primary, its metatile entry."""
    __slots__ = ("px", "ref", "empty", "full", "looks")

    def __init__(self, px, ref=None, looks=None):
        self.px, self.ref, self.looks = px, ref, looks  # looks: the pixels a moving tile shows in turn
        self.empty = all(p is None for p in px)
        self.full = all(p is not None for p in px)


BLANK = Quad((None,) * 64)


def flip_quad(q, h, v):
    px = q.px
    if h:
        px = tuple(px[y * 8 + 7 - x] for y in range(8) for x in range(8))
    if v:
        px = tuple(px[(7 - y) * 8 + x] for y in range(8) for x in range(8))
    ref = None if q.ref is None else (q.ref[0], q.ref[1] ^ (0x400 if h else 0) ^ (0x800 if v else 0))
    return Quad(px, ref)


class Pic:
    """One cell: 4 lower and 4 upper quads and a layer type."""
    __slots__ = ("lo", "hi", "layer")

    def __init__(self, lo, hi, layer):
        self.lo, self.hi, self.layer = tuple(lo), tuple(hi), layer

    def flat(self):
        """Both layers in one."""
        return [merge(a, b) for a, b in zip(self.lo, self.hi)]


def moving(pic, frames):
    """`pic` with the tiles marked that differ in some of `frames`, pictures of the same cell."""
    def mark(n, q):
        looks = tuple((f.lo + f.hi)[n].px for f in frames)
        return q if all(px == q.px for px in looks) else Quad(q.px, None, looks)
    quads = [mark(n, q) for n, q in enumerate(pic.lo + pic.hi)]
    return Pic(quads[:4], quads[4:], pic.layer)


@functools.lru_cache(maxsize=None)
def still_flower(ref):
    """A flower tile as its animation draws it: what the tileset holds in its place is never seen."""
    im = Image.open(REPO / "data/tilesets/primary/kanto_general/anim/flower/0.png").load()
    t, pal = (ref[0] | ref[1]) & 0x3FF, source("G").prim.pals[ref[0] >> 12]
    ox, oy = (t - 508) % 2 * 8, (t - 508) // 2 * 8
    return Quad(tuple(c15(pal[im[ox + x, oy + y]]) if im[ox + x, oy + y] else None for y in range(8) for x in range(8)))


def merge(a, b):
    if b.empty:
        return a
    if b.ref and 508 <= b.ref[0] & 0x3FF < 512:
        b = still_flower(b.ref)
    if b.full or a.empty:
        return b
    return Quad(tuple(y if y is not None else x for x, y in zip(a.px, b.px)))


class Source:
    """A tileset pair to take metatiles from."""

    def __init__(self, name):
        dirs = tileset_dirs()
        self.name = name
        if name.startswith("Em/"):
            pair = EMERALD_PRIMARY.get(name[3:], "General")
            self.base, prim, sec = None, dirs["gTileset_" + pair], dirs["gTileset_" + name[3:]]
        else:
            self.base = "Building" if name in building_sets() or name == "B" else "General"
            any_sec = {"B": "GenericBuilding1", "G": "PalletTown"}.get(name, name)
            if "gTileset_Kanto" + any_sec not in dirs:
                die(f"no tileset Kanto{any_sec}")
            prim, sec = dirs["gTileset_Kanto" + self.base], dirs["gTileset_Kanto" + any_sec]
        self.prim, self.sec = Tileset(prim), Tileset(sec)
        self.count = 512 + len(self.sec.metatiles) // 16

    def attr(self, m):
        ts, l = (self.prim, m) if m < 512 else (self.sec, m - 512)
        return struct.unpack_from("<H", ts.attrs, l * 2)[0]

    @functools.lru_cache(maxsize=None)
    def quad(self, e, lower):
        t, pal = e & 0x3FF, e >> 12
        if t == 0 and not lower:
            return BLANK
        tile = self.prim.tile(t) if t < 512 else self.sec.tile(t - 512)
        if tile is None:
            return BLANK
        colours = (self.prim if pal < 6 else self.sec).pals[pal]
        px = tuple(None if c == 0 else c15(colours[c]) for row in tile for c in row)
        q = Quad(px, (t | pal << 12, 0) if self.base and t < PRIMARY and pal < 7 else None)
        return flip_quad(q, e & 0x400, e & 0x800)

    def pic(self, m):
        ts, l = (self.prim, m) if m < 512 else (self.sec, m - 512)
        raw = ts.metatiles[l * 16:l * 16 + 16]
        if len(raw) < 16:
            die(f"{self.name}:{m:03X} does not exist")
        es = struct.unpack("<8H", raw)
        return Pic([self.quad(e, True) for e in es[:4]], [self.quad(e, False) for e in es[4:]], self.attr(m) >> 12)


@functools.lru_cache(maxsize=None)
def building_sets():
    return {l["secondary_tileset"][len("gTileset_Kanto"):] for l in all_layouts().values()
            if l["primary_tileset"] == "gTileset_KantoBuilding"}


@functools.lru_cache(maxsize=None)
def all_layouts():
    return {l["id"]: l for l in json.loads(LAYOUTS.read_text())["layouts"] if "id" in l}


EMERALD_PRIMARY = {l["secondary_tileset"][9:]: l["primary_tileset"][9:] for l in all_layouts().values()
                   if "Kanto" not in l["primary_tileset"] and "Johto" not in l["primary_tileset"]}


@functools.lru_cache(maxsize=None)
def source(name):
    return Source(name)


@functools.lru_cache(maxsize=None)
def art(name):
    path = HERE / "art" / f"{name}.png"
    if not path.exists():
        die(f"no picture {path}")
    return Image.open(path).convert("RGBA")


@functools.lru_cache(maxsize=None)
def backing():
    """The colours of plain grass: a picture that goes over another loses its own grass."""
    return frozenset(c for q in source("G").pic(1).lo for c in q.px)


LAWN = c15((189, 239, 214))                                  # the pale lawn under many FireRed roofs
SPECKS = {c15((239, 255, 255)), c15((140, 214, 189))}      # and the specks on it


def without_ground(px):
    """8x8 pixels without their own grass or lawn."""
    ground = backing()
    if LAWN not in px:
        return tuple(None if p in ground else p for p in px) if set(px) & ground else px
    out = [None if p == LAWN or p in ground else p for p in px]
    for n, p in enumerate(px):  # a speck belongs to the lawn if lawn is all it touches
        if p in SPECKS:
            x, y = n % 8, n // 8
            near = [px[j * 8 + i] for i, j in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1))
                    if 0 <= i < 8 and 0 <= j < 8]
            if all(q is None or q == LAWN or q in SPECKS for q in near):
                out[n] = None
    return tuple(out)


@functools.lru_cache(maxsize=None)
def native_colours(base, colours):
    """Whether one of the primary's own palettes has them all."""
    g = source("G" if base == "General" else "B")
    return any(colours <= {c15(c) for c in (g.prim if n < 6 else g.sec).pals[n][1:]} for n in range(7))


class Tokens:
    """Turns token text into pictures."""

    def __init__(self, base, aliases=None):
        self.base, self.aliases, self.cache = base, aliases or {}, {}

    def split(self, text, sep):
        parts, depth, cur = [], 0, ""
        for ch in text:
            depth += (ch == "(") - (ch == ")")
            if ch == sep and depth == 0:
                parts.append(cur)
                cur = ""
            else:
                cur += ch
        return parts + [cur]

    def pic(self, text):
        if text not in self.cache:
            self.cache[text] = self.parse(text)
        return self.cache[text]

    def parse(self, text):
        parts = self.split(text, "+")
        out = self.single(parts[0])
        for p in parts[1:]:
            out = self.over(out, self.single(p))
        return out

    def over(self, a, b):
        lower = [Quad(without_ground(q.px)) if q.full else q for q in b.lo]
        for n, q in enumerate(lower):  # a quad of something else's floor says nothing about this one
            if q.empty and b.hi[n].empty:
                lower[n] = BLANK
        # Up to four pictures on one another, two layers to hold them: join them where that needs no new colours.
        # What lies over people must stay in the upper layer on its own.
        base, top = [], []
        for n in range(4):
            four = (a.lo[n], a.hi[n], lower[n], b.hi[n])
            best = None
            for cut in (2, 3, 1) if b.layer == COVERED else (2, 3):
                down, up = functools.reduce(merge, four[:cut]), functools.reduce(merge, four[cut:])
                cost = self.cost(down) + self.cost(up)
                if best is None or cost < best[0]:
                    best = (cost, down, up)
            base.append(best[1])
            top.append(best[2])
        return Pic(base, top, b.layer if b.layer != SPLIT else NORMAL)

    def cost(self, q):
        """Colours a quad needs that no palette of the primary has."""
        colours = frozenset(c for c in q.px if c is not None)
        return 0 if q.empty or q.ref or native_colours(self.base, colours) else len(colours)

    def single(self, text):
        bits = self.split(text, "/")
        if text.startswith("Em/"):
            bits = ["/".join(bits[:2])] + bits[2:]
        name, mods = bits[0], bits[1:]
        if name.startswith("(") and name.endswith(")"):
            out = self.pic(name[1:-1])
        elif name.startswith("q(") and name.endswith(")"):
            four = [self.pic(t) for t in self.split(name[2:-1], ",")]
            if len(four) != 4:
                die(f"q() needs four pictures: {text}")
            out = Pic([four[n].lo[n] for n in range(4)], [four[n].hi[n] for n in range(4)], four[0].layer)
        elif name.startswith("mid(") and name.endswith(")"):
            a, b, c, d = [self.pic(t) for t in self.split(name[4:-1], ",")]
            out = Pic([a.lo[3], b.lo[2], c.lo[1], d.lo[0]], [a.hi[3], b.hi[2], c.hi[1], d.hi[0]], a.layer)
        elif name in self.aliases:
            out = self.pic(self.aliases[name])
        elif name.startswith("art:"):
            out = self.art(name[4:])
        else:
            m = re.fullmatch(r"([\w/]+):([0-9A-Fa-f]+)", name)
            if not m:
                die(f"what is {text!r}?")
            out = source(m.group(1)).pic(int(m.group(2), 16))
            if source(m.group(1)).base != self.base:  # another primary's tiles are not there: copy them
                out = Pic([Quad(q.px) for q in out.lo], [Quad(q.px) for q in out.hi], out.layer)
        for mod in mods:
            if mod in ("h", "v"):
                order = [1, 0, 3, 2] if mod == "h" else [2, 3, 0, 1]
                out = Pic([flip_quad(out.lo[i], mod == "h", mod == "v") for i in order],
                          [flip_quad(out.hi[i], mod == "h", mod == "v") for i in order], out.layer)
            elif mod == "u":
                out = Pic(out.lo, out.hi, COVERED)
            elif mod == "o":
                out = Pic(out.lo, out.hi, NORMAL)
            else:
                die(f"unknown /{mod} in {text}")
        return out

    def art(self, text):
        name, _, at = text.partition("@")
        x0, y0 = (int(v) * 16 for v in at.split(","))
        im = art(name)
        if x0 + 16 > im.width or y0 + 16 > im.height:
            die(f"art:{text} is outside the picture")
        px = im.load()
        quads = []
        for n in range(4):
            ox, oy = x0 + n % 2 * 8, y0 + n // 2 * 8
            quads.append(Quad(tuple(c15(px[ox + x, oy + y]) if px[ox + x, oy + y][3] > 127 else None
                                    for y in range(8) for x in range(8))))
        if all(q.full for q in quads):
            return Pic(quads, [BLANK] * 4, COVERED)
        return Pic([BLANK] * 4, quads, COVERED)


# ------------------------------------------------------------------ the maps
def folder(layout):
    return Path(layout["blockdata_filepath"]).parent.name


@functools.lru_cache(maxsize=None)
def johto_layouts():
    """Layout folder name -> layout, for every layout that has a Crystal grid."""
    index = json.loads((CRYSTAL / "index.json").read_text())
    return {n: dict(l, crystal=index[n]) for l in all_layouts().values() for n in [folder(l)] if n in index}


# The open sea: no reflections there, as in Hoenn's and Kanto's. Crystal's maps have one kind of water for all.
SEAS = {"NewBarkTown", "CherrygroveCity", "OlivineCity", "CianwoodCity", "GoldenrodCity", "Route26", "Route27", "Route32",
        "Route34", "Route40", "Route41"}


class Crystal:
    """A layout as import_crystal.py made it."""

    def __init__(self, name):
        l = johto_layouts()[name]
        self.name, self.w, self.h = name, l["width"], l["height"]
        self.primary, self.secondary = l["crystal"]
        n = self.w * self.h
        self.cells = struct.unpack(f"<{n}H", (CRYSTAL / f"{name}.bin").read_bytes())
        self.border = struct.unpack("<4H", (CRYSTAL / f"{name}.border.bin").read_bytes())
        self.ts = crystal_pair(self.primary, self.secondary)

    def id(self, x, y):
        return self.cells[y * self.w + x] & 0x3FF

    def solid(self, x, y):
        return bool(self.cells[y * self.w + x] & 0xC00)

    def attr(self, ident):
        ts, b = self.ts[ident >= 512], behaviours()
        a = struct.unpack_from("<H", ts.attrs, (ident % 512) * 2)[0]
        if a & 0xFF == b["MB_LONG_GRASS"]:  # only National Park's: Emerald hides people in it behind its own bright grass
            a = a & ~0xFF | b["MB_TALL_GRASS"]
        if a & 0xFF == b["MB_POND_WATER"] and self.name in SEAS:
            a = a & ~0xFF | b["MB_OCEAN_WATER"]
        return a


@functools.lru_cache(maxsize=None)
def crystal_pair(primary, secondary):
    """The Crystal tilesets stay in the repository as this tool's input; the game does not build them."""
    index = json.loads((CRYSTAL / "index.json").read_text())["_tilesets"]
    return Tileset(REPO / index[primary]), Tileset(REPO / index[secondary])


@functools.lru_cache(maxsize=None)
def library(name):
    """The aliases and stamps of johto_retile/<name>.inc."""
    aliases, stamps, now = {}, {}, None
    for number, line in enumerate((HERE / f"{name}.inc").read_text().splitlines() + [""], 1):
        words = line.split("#")[0].split()
        if now is not None and words:
            stamps[now].append(words)
        elif not words:
            now = None
        elif words[0] == "alias":
            n, _, v = line.split("#")[0].strip()[5:].partition("=")
            aliases[n.strip()] = v.strip()
        elif words[0] == "stamp":
            now = words[1]
            stamps[now] = []
        else:
            die(f"{name}.inc:{number}: what is {words[0]!r}?")
    return aliases, stamps


class Drawing:
    def __init__(self, name):
        self.name, self.crystal = name, Crystal(name)
        c = self.crystal
        self.set, self.primary, self.aliases, self.extras, self.ok = None, None, {}, {}, {}
        self.tokens = [None] * (c.w * c.h)
        self.border = None
        self.each = {}
        self.stamps = {}
        self.frames = {}  # token -> the tokens it shows in turn (a rules module's frames())
        self.read(name)
        for i, t in enumerate(self.tokens):
            if t is None and (c.cells[i] & 0x3FF) in self.each:
                self.tokens[i] = self.each[c.cells[i] & 0x3FF]

    def read(self, name):
        c, rows, stamp = self.crystal, None, None
        path = HERE / f"{name}.txt"
        if not path.exists():
            die(f"no drawing {path.relative_to(REPO)}")
        for number, line in enumerate(path.read_text().splitlines() + [""], 1):
            line = line.split("#")[0].strip()
            words = line.split()
            where = f"{name}.txt:{number}"
            if stamp is not None:
                if words:
                    self.stamps[stamp].append(words)
                else:
                    stamp = None
                continue
            if rows is not None:
                if not words:
                    rows = None
                    continue
                x, y = rows
                for dx, t in enumerate(words):
                    if t != ".":
                        self.put(x + dx, y, t, where)
                rows = (x, y + 1)
                continue
            if not words:
                continue
            key = words[0]
            if key == "set":
                self.set = words[1]
            elif key == "primary":
                self.primary = words[1]
            elif key == "like":
                other = Drawing(words[1])
                if (other.crystal.w, other.crystal.h) != (c.w, c.h):
                    die(f"{where}: {words[1]} has another size")
                self.set, self.primary = self.set or other.set, self.primary or other.primary
                self.tokens, self.border = list(other.tokens), other.border
                self.aliases = {**other.aliases, **self.aliases}
                self.extras, self.ok, self.stamps = dict(other.extras), dict(other.ok), dict(other.stamps)
                self.frames = dict(other.frames)
            elif key == "rules":
                module = importlib.import_module("rules_" + words[1])
                tokens, border = module.draw(c, words[2:])
                for i, t in enumerate(tokens):
                    if t is not None:
                        self.tokens[i] = t
                self.border = border or self.border
                if hasattr(module, "frames"):
                    self.frames.update(module.frames(c))
                self.aliases = {**getattr(module, "ALIASES", {}), **self.aliases}
            elif key == "alias":
                n, _, v = line[5:].partition("=")
                self.aliases[n.strip()] = v.strip()
            elif key == "include":
                aliases, stamps = library(words[1])
                self.aliases.update(aliases)
                self.stamps.update(stamps)
            elif key == "stamp":
                stamp = words[1]
                self.stamps[stamp] = []
            elif key == "put":
                if words[1] not in self.stamps:
                    die(f"{where}: no stamp {words[1]}")
                for dy, row in enumerate(self.stamps[words[1]]):
                    for dx, t in enumerate(row):
                        if t != "." and 0 <= int(words[3]) + dy < c.h and 0 <= int(words[2]) + dx < c.w:
                            self.put(int(words[2]) + dx, int(words[3]) + dy, t, where)
            elif key == "at":
                rows = (int(words[1]), int(words[2]))
            elif key == "fill":
                x, y, w, h = map(int, words[1:5])
                for j in range(h):
                    for i in range(w):
                        self.put(x + i, y + j, words[6], where)
            elif key == "each":
                for ident in words[1:words.index("=")]:
                    self.each[int(ident, 16)] = words[words.index("=") + 1]
            elif key == "border":
                self.border = words[2:]
            elif key == "extra":
                self.extras[words[1]] = (int(words[2], 16), words[4])
            elif key == "ok":
                self.ok[int(words[1]), int(words[2])] = " ".join(words[3:])
            else:
                die(f"{where}: what is {key!r}?")

    def put(self, x, y, token, where):
        c = self.crystal
        if not (0 <= x < c.w and 0 <= y < c.h):
            die(f"{where}: ({x},{y}) is outside the {c.w}x{c.h} map")
        old = self.tokens[y * c.w + x]
        if token.startswith("+"):  # over what is there
            token = f"{old}{token}"
        self.tokens[y * c.w + x] = token


# ------------------------------------------------------------------ tilesets
# Tiles the game redraws as it runs (src/data/tilesets/kanto_anims.h): a still picture must not borrow them.
ANIMATED = {"General": {*range(416, 482), *range(508, 512)}, "Building": set()}


@functools.lru_cache(maxsize=None)
def primary_tiles(primary):
    """Pixels of every tile of the primary, in each of its palettes and flips -> metatile entry."""
    g, out = source("G" if primary == "General" else "B"), {}
    used = {e & 0xF3FF for m in range(PRIMARY)
            for e in struct.unpack_from("<8H", (g.prim if m < 512 else g.sec).metatiles, m % 512 * 16)}
    for e in sorted(used):
        if e & 0x3FF >= PRIMARY or e >> 12 > 6 or e & 0x3FF == 0 or e & 0x3FF in ANIMATED[primary]:
            continue
        for f in (0xC00, 0x800, 0x400, 0):
            q = g.quad(e | f, True)
            if not q.empty:
                out[q.px] = e | f
    return out


REFLECT = {"MB_POND_WATER", "MB_PUDDLE", "MB_SOOTOPOLIS_DEEP_WATER", "MB_ICE", "MB_REFLECTION_UNDER_BRIDGE"}


@functools.lru_cache(maxsize=None)
def behaviours():
    text = (REPO / "include/constants/metatile_behaviors.h").read_text().split("enum")[1]
    return {n: i for i, n in enumerate(re.findall(r"^\s*(MB_\w+)", text, re.M))}


def lifted(pic):
    """The same picture, but hiding a reflection that falls on it: the lowest layer, where reflections lie
    on top, is left empty. (A wide bridge used to show the player's reflection on its planks.)"""
    if pic.layer == NORMAL:
        return pic
    if pic.layer == COVERED:
        return Pic(pic.flat(), [BLANK] * 4, NORMAL)
    return pic


def lift_near_water(pics, c):
    """Every dry cell a person's reflection can fall on."""
    mirror = {behaviours()[n] for n in REFLECT if n in behaviours()}
    wet = [c.attr(v & 0x3FF) & 0xFF in mirror for v in c.cells]
    out = list(pics)
    for i, p in enumerate(pics):
        x, y = i % c.w, i // c.w
        if wet[i]:
            continue
        if any(0 <= x + dx < c.w and 0 <= y + dy < c.h and wet[(y + dy) * c.w + x + dx]
               for dy in (-2, -1, 0, 1, 2) for dx in (-1, 0, 1)):
            up = lifted(p)
            # a boulder or fence, where nobody stands, is not worth new colours for the sliver beside it
            if up is not p and c.solid(x, y) and any(
                    q.ref is None and not native_colours("General", frozenset(v for v in q.px if v)) for q in up.lo):
                continue
            out[i] = up
    return out


class Set:
    """The tileset a group of maps shares."""

    def __init__(self, name, primary):
        self.name, self.primary = name, primary
        g = source("G" if primary == "General" else "B")
        self.source = g
        self.pals = [set() for _ in OWN_PALS]
        self.base_pals = [{c15(c): i for i, c in reversed(list(enumerate((g.prim if n < 6 else g.sec).pals[n]))) if i}
                          for n in range(7)]
        self.tiles, self.tile_ids = {}, {}   # place -> pixels
        self.metatiles, self.ids, self.common = {}, {}, 0   # place -> (entries, attribute)
        self.known = primary_tiles(self.primary)
        self.native = {}
        for m in range(PRIMARY):
            ts, l = (g.prim, m) if m < 512 else (g.sec, m - 512)
            entries = struct.unpack_from("<8H", ts.metatiles, l * 16)
            self.native.setdefault((entries, g.attr(m)), m)
        self.wanted = []  # (pic, behaviour) in order
        self.anims = {}  # place -> what the tile shows in turn
        self.users = collections.defaultdict(set)

    def want(self, pic, behaviour, user):
        self.wanted.append((pic, behaviour))
        for q in pic.lo + pic.hi:
            if q.ref is None and not q.empty:
                self.users[frozenset(c for c in q.px if c is not None)].add(user)

    def pack(self, pics, wholes=()):
        """Share the colours the pictures need out over the six own palettes."""
        quads = [q for p in pics for q in p.lo + p.hi if q.ref is None and not q.empty]
        needs = {frozenset(c for c in q.px if c is not None) for q in quads if not q.looks and q.px not in self.known}
        needs = [n for n in needs if not any(n <= set(b) for b in self.base_pals)]
        needs += {frozenset(c for px in q.looks for c in px if c is not None) for q in quads if q.looks}
        needs = [n for n in needs if not any(n < o for o in needs)]
        for n in needs:
            if len(n) > 15:
                die(f"set {self.name}: an 8x8 tile with {len(n)} colours, used by {sorted(self.users[n])}")
        rng = random.Random(1)
        order = sorted(needs, key=lambda s: (-len(s), sorted(s)))
        best = None
        wholes = sorted({w for w in wholes if len(w) <= 15 and not any(w < o for o in wholes)}, key=lambda s: (-len(s), sorted(s)))
        for attempt in range(400):  # first fit in many orders: the fewest colours placed wins
            pals, left = [set(p) for p in self.pals], []
            # every other time, pictures of our own get a palette as a whole before anything else is placed
            for n in (wholes if attempt % 2 else []) + order:
                if any(n <= p for p in pals):
                    continue
                fits = [(len(p | n) - len(p), -len(p), i) for i, p in enumerate(pals) if len(p | n) <= 15]
                if fits:
                    pals[min(fits)[2]] |= n
                elif n in needs:
                    left.append(n)
            score = (len(left), sum(bool(p) for p in pals), sum(map(len, pals)))
            if best is None or score < best[0]:
                best = (score, pals, left)
            order = sorted(needs, key=lambda s: (-len(s) + rng.random() * 8, sorted(s)))
        _, self.pals, left = best
        if left:
            print("palettes", [len(p) for p in self.pals], "shared", getattr(self, "common_pals", []))
            users = collections.Counter(u.split("(")[0] for n in left for u in self.users[n])
            die(f"set {self.name}: more colours than six palettes hold; {len(left)} left over, used by {dict(users)}: "
                f"{[[c24(c) for c in sorted(n)] for n in left][:3]}. Take pictures from fewer tilesets, or split the set.")

    def entry(self, q):
        if q.empty:
            return 0
        if q.ref is not None:
            return q.ref[0] | q.ref[1]
        if q.px in self.known and not q.looks:
            return self.known[q.px]
        colours = {c for px in q.looks or [q.px] for c in px if c is not None}
        for n, pal in enumerate(self.base_pals):
            if not q.looks and all(c in pal for c in colours):
                slot, index = n, pal
                break
        else:
            i = next(i for i, p in enumerate(self.pals) if colours <= p)
            slot, index = OWN_PALS[i], {c: k + 1 for k, c in enumerate(self.order[i])}
        px = tuple(0 if c is None else index[c] for c in q.px)
        if q.looks:  # never shared with a tile that stands still or moves otherwise
            key = tuple(tuple(0 if c is None else index[c] for c in look) for look in q.looks)
            if key not in self.tile_ids:
                self.tile_ids[key] = PRIMARY + self.free(self.tiles)
                self.tiles[self.tile_ids[key] - PRIMARY] = px
                self.anims[self.tile_ids[key]] = key
            return self.tile_ids[key] | slot << 12
        for h in (0, 1):
            for v in (0, 1):
                f = tuple(px[(7 - y if v else y) * 8 + (7 - x if h else x)] for y in range(8) for x in range(8))
                if f in self.tile_ids:
                    return self.tile_ids[f] | h << 10 | v << 11 | slot << 12
        self.tile_ids[px] = PRIMARY + self.free(self.tiles)
        self.tiles[self.tile_ids[px] - PRIMARY] = px
        return self.tile_ids[px] | slot << 12

    def freeze(self, pics):
        """Order of the colours inside each palette: kept stable while palettes only grow."""
        old = getattr(self, "order", [[] for _ in OWN_PALS])
        self.order = [o + sorted(p - set(o)) for o, p in zip(old, self.pals)]

    @staticmethod
    def free(places):
        n = len(places)
        return next(i for i in range(n + 1) if i not in places)

    def borrow(self, master, pics):
        """Take over, in the same places, what the neighbours' sets also show."""
        used = set()
        for p, b, _ in pics:
            m = master.add(p, b)
            if m < PRIMARY:
                continue
            key = master.metatiles[m - PRIMARY]
            self.metatiles[m - PRIMARY], self.ids[key] = key, m
            for e in key[0]:
                if e & 0x3FF >= PRIMARY:
                    px = master.tiles[(e & 0x3FF) - PRIMARY]
                    self.tiles[(e & 0x3FF) - PRIMARY], self.tile_ids[px] = px, e & 0x3FF
                if e >> 12 in OWN_PALS:
                    used.add(e >> 12)
        self.pals = [set(c) if s in used else set() for s, c in zip(OWN_PALS, master.pals)]
        self.order = [list(o) if s in used else [] for s, o in zip(OWN_PALS, master.order)]
        self.common = len(self.metatiles)
        self.common_pals = [len(p) for p in self.pals if p]

    def add(self, pic, behaviour):
        key = (tuple(self.entry(q) for q in pic.lo + pic.hi), behaviour & 0xFFF | pic.layer << 12)
        if key in self.native:
            return self.native[key]
        if key not in self.ids:
            self.ids[key] = PRIMARY + self.free(self.metatiles)
            self.metatiles[self.ids[key] - PRIMARY] = key
        return self.ids[key]

    def write_anim(self, d):
        """The tileset's animation as C (johto_fr_anims.h includes it): all its tiles change together."""
        runs = []
        for t in sorted(self.anims):
            if runs and runs[-1][-1] == t - 1:
                runs[-1].append(t)
            else:
                runs.append([t])
        sym, steps = f"JohtoFr{self.name}", len(next(iter(self.anims.values())))
        out, calls = [], []
        whole = [tuple(self.anims[t][k] for t in sorted(self.anims)) for k in range(steps)]
        frames = list(dict.fromkeys(whole))
        for n, run in enumerate(runs):
            out.append(f"static const u16 s{sym}Anim{n}[][{16 * len(run)}] =\n{{")
            for f in frames:
                f = self.anims, whole.index(f)
                out.append("    {")
                for t in run:
                    px = f[0][t][f[1]]
                    out.append("        " + ", ".join("0x%X%X%X%X" % px[i:i + 4][::-1] for i in range(0, 64, 4)) + ",")
                out.append("    },")
            out.append("};\n")
            calls.append(f"    AppendTilesetAnimToBuffer(s{sym}Anim{n}[frame], (u16 *)(BG_VRAM + TILE_OFFSET_4BPP({run[0]})), "
                         f"{len(run)} * TILE_SIZE_4BPP);")
        seq = ", ".join(str(frames.index(f)) for f in whole)
        out.append(f"static void TilesetAnim_{sym}(u16 timer)\n{{\n    static const u8 sequence[] = {{ {seq} }};\n    u32 frame;\n\n"
                   f"    if (timer % {ANIM_STEP} != 0)\n        return;\n    frame = sequence[timer / {ANIM_STEP}];\n"
                   + "\n".join(calls) + "\n}\n")
        out.append(f"void InitTilesetAnim_{sym}(void)\n{{\n    sSecondaryTilesetAnimCounter = 0;\n"
                   f"    sSecondaryTilesetAnimCounterMax = {steps * ANIM_STEP};\n"
                   f"    sSecondaryTilesetAnimCallback = TilesetAnim_{sym};\n}}\n")
        (d / "anim.h").write_text("// Generated by tools/ditto/retile_johto.py. Do not edit by hand.\n" + "\n".join(out))

    def write(self):
        snake = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", self.name).lower()
        d = OUT / f"johto_fr_{snake}"
        (d / "palettes").mkdir(parents=True, exist_ok=True)
        g = self.source
        over_t = [g.sec.tile(n) for n in range(128)]
        fill = lambda places, blank: [places.get(i, blank) for i in range(max(places, default=-1) + 1)]
        tiles = [tuple(c for row in t for c in row) for t in over_t] + fill(self.tiles, (0,) * 64)
        if max(self.tiles, default=0) >= ROOM or max(self.metatiles, default=0) >= ROOM:
            die(f"set {self.name}: {len(self.tiles)} tiles and {len(self.metatiles)} metatiles, {ROOM} fit")
        im = Image.new("P", (128, -(-len(tiles) // 16) * 8))
        im.putpalette([v for n in range(16) for v in (n * 17,) * 3])
        px = im.load()
        for n, t in enumerate(tiles):
            for i, c in enumerate(t):
                px[n % 16 * 8 + i % 8, n // 16 * 8 + i // 8] = c
        im.save(d / "tiles.png", bits=4)
        meta = g.sec.metatiles[:128 * 16] + b"".join(struct.pack("<8H", *k) for k, _ in fill(self.metatiles, ((0,) * 8, 0)))
        attr = g.sec.attrs[:128 * 2] + b"".join(struct.pack("<H", a) for _, a in fill(self.metatiles, ((0,) * 8, 0)))
        (d / "metatiles.bin").write_bytes(meta)
        (d / "metatile_attributes.bin").write_bytes(attr)
        for n in range(16):
            if n in OWN_PALS:
                cs = [(0, 0, 0)] + [c24(c) for c in self.order[n - 7]]
            elif n == 6:
                cs = g.sec.pals[6]
            else:
                cs = []
            cs = (list(cs) + [(0, 0, 0)] * 16)[:16]
            text = "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in cs)
            (d / "palettes" / f"{n:02d}.pal").write_bytes(text.encode())
        if self.anims:
            self.write_anim(d)
        return d


def connected(sets):
    """Layout folder -> cells that can be seen while a neighbour that uses another set is loaded -> those sets."""
    strips, maps, where = collections.defaultdict(lambda: collections.defaultdict(set)), johto_maps(), {}
    size = {n: (l["width"], l["height"]) for n, l in johto_layouts().items()}
    for f, js in maps.items():
        for j in js:
            where[j["id"]] = f
    for f, js in maps.items():
        for j in js:
            for c in j.get("connections") or []:
                o = where.get(c["map"])
                if f not in sets or o not in sets or sets[f] == sets[o]:
                    continue
                w, h, d, off = *size[f], c["direction"], c["offset"]
                ow, oh = size[o]
                # the neighbour's own ground, and what is seen from it on either side
                x0, x1 = (off - SIGHT, off + ow + SIGHT) if d in ("up", "down") else (0, SIGHT) if d == "left" else (w - SIGHT, w)
                y0, y1 = (off - SIGHT_Y, off + oh + SIGHT_Y) if d in ("left", "right") else (0, SIGHT_Y) if d == "up" else (h - SIGHT_Y, h)
                for y in range(max(0, y0), min(h, y1)):
                    for x in range(max(0, x0), min(w, x1)):
                        strips[f][x, y].add(sets[o])
    return strips


def build(names, all_names):
    drawings = {}
    for n in all_names:
        drawings[n] = Drawing(n)
    sets = {}
    for n, d in drawings.items():
        s = sets.setdefault(d.set, [])
        s.append(d)
        if d.primary != s[0].primary:
            die(f"{n}: set {d.set} has primary {s[0].primary}")
    strips = connected({n: d.set for n, d in drawings.items()})
    # What can be seen from a map with another tileset has the same place in both.
    common, seen = [], {}
    for n in sorted(drawings):
        d = drawings[n]
        if d.primary != "General" or not strips.get(n) or None in d.tokens:
            continue
        tok = Tokens(d.primary, d.aliases)
        drawn = lift_near_water([tok.pic(t) for t in d.tokens], d.crystal)
        for (x, y), others in sorted(strips[n].items(), key=lambda p: (p[0][1], p[0][0])):
            b = d.crystal.attr(d.crystal.id(x, y)) & 0xFFF
            p = drawn[y * d.crystal.w + x]
            key = (tuple((q.px, q.ref) for q in p.lo + p.hi), p.layer, b)
            if key not in seen:
                seen[key] = {d.set}
                common.append((p, b, seen[key]))
            seen[key] |= others
    master = Set("the borders", "General")
    for p, b, who in common:
        master.want(p, b, "/".join(sorted(who)))
    master.pack([p for p, _, _ in common])
    master.freeze(None)
    for p, b, _ in common:
        master.add(p, b)
    wanted_sets = {drawings[n].set for n in names}
    done = {}
    for name in sorted(wanted_sets):
        ds = sets[name]
        s = done[name] = Set(name, ds[0].primary)
        if s.primary == "General":
            s.borrow(master, [c for c in common if name in c[2]])
        pics, grids = [], {}
        for d in ds:
            tok, c = Tokens(d.primary, d.aliases), d.crystal
            undrawn = [(i % c.w, i // c.w) for i, t in enumerate(d.tokens) if t is None]
            if undrawn:
                die(f"{d.name}: {len(undrawn)} cells have no picture, first {undrawn[:8]} "
                    f"(Crystal {', '.join(f'{c.id(*p):03X}' for p in undrawn[:8])})")
            drawn = lift_near_water([tok.pic(t) for t in d.tokens], c)
            drawn = [moving(p, [tok.pic(f) for f in d.frames[t]]) if t in d.frames else p for p, t in zip(drawn, d.tokens)]
            cells = [(p, c.attr(v & 0x3FF), v & 0xFC00) for p, v in zip(drawn, c.cells)]
            border = [(tok.pic(t), c.attr(v & 0x3FF), v & 0xFC00)
                      for t, v in zip(d.border or ["B:008" if d.primary == "Building" else "G:000"] * 4, c.border)]
            extra = [(k, tok.pic(t), c.attr(ident)) for k, (ident, t) in d.extras.items()]
            grids[d.name] = (cells, border, extra)
            for p, b, _ in cells + border:
                s.want(p, b, d.name)
            for k, p, b in extra:
                s.want(p, b, f"{d.name} extra {k}")
            pics += [p for p, _, _ in cells + border] + [p for _, p, _ in extra]
        names = {m for d in ds for t in d.tokens for m in re.findall(r"art:(\w+)@", d.aliases.get(t, t) or "")}
        wholes = [frozenset(c15(c) for c in art(m).get_flattened_data() if c[3] > 127) for m in sorted(names)]
        s.pack(pics, [w for w in wholes if not any(w <= set(b) for b in s.base_pals)])
        s.freeze(None)
        s.extras = {}
        for d in ds:
            cells, border, extra = grids[d.name]
            l = johto_layouts()[d.name]
            (REPO / l["blockdata_filepath"]).write_bytes(b"".join(struct.pack("<H", s.add(p, b) | v) for p, b, v in cells))
            (REPO / l["border_filepath"]).write_bytes(b"".join(struct.pack("<H", s.add(p, b) | v) for p, b, v in border))
            for k, p, b in extra:
                s.extras[k] = s.add(p, b)
        s.write()
        print(f"{name}: {len(ds)} maps, {len(s.metatiles)} metatiles ({s.common} shared), {len(s.tiles)} tiles, "
              f"palettes {[len(p) for p in s.pals if p]} (shared {getattr(s, 'common_pals', [])})")
    write_layouts(drawings)
    write_header(sorted(sets), {n for n in sets if any(t in d.frames for d in sets[n] for t in d.tokens)})
    write_constants(done)
    return drawings


def write_layouts(drawings):
    data = json.loads(LAYOUTS.read_text())
    by = {folder(l): l for l in data["layouts"] if "id" in l}
    for n, d in drawings.items():
        by[n]["primary_tileset"] = f"gTileset_Kanto{d.primary}"
        by[n]["secondary_tileset"] = f"gTileset_JohtoFr{d.set}"
    text = json.dumps(data, indent=2) + "\n"
    if text != LAYOUTS.read_text():
        LAYOUTS.write_text(text)
    for f in (all_layouts, johto_layouts, johto_maps):  # they remember the old tilesets
        getattr(f, "cache_clear", lambda: None)()


def write_header(sets, moving):
    """Declare the tilesets beside the game's others, where Porymap finds them."""
    graphics, metatiles, headers = [], [], []
    for name in sets:
        snake = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).lower()
        path, sym = f"data/tilesets/secondary/johto_fr_{snake}", f"JohtoFr{name}"
        pals = "\n".join(f'\tINCGFX_U16("{path}/palettes/{i:02d}.pal", ".gbapal"),' for i in range(16))
        graphics.append(f'const u32 gTilesetTiles_{sym}[] = INCGFX_U32("{path}/tiles.png", ".4bpp.lz");\n\n'
                        f"const u16 gTilesetPalettes_{sym}[][16] =\n{{\n{pals}\n}};\n")
        metatiles.append(f'const u16 gMetatiles_{sym}[] = INCBIN_U16("{path}/metatiles.bin");\n'
                         f'const u16 gMetatileAttributes_{sym}[] = INCBIN_U16("{path}/metatile_attributes.bin");\n')
        headers.append(f"const struct Tileset gTileset_{sym} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n"
                       f"    .tiles = gTilesetTiles_{sym},\n    .palettes = gTilesetPalettes_{sym},\n"
                       f"    .metatiles = gMetatiles_{sym},\n    .metatileAttributes = gMetatileAttributes_{sym},\n"
                       f"    .callback = {f'InitTilesetAnim_{sym}' if name in moving else 'NULL'},\n}};\n")
    lines = ["// Generated by tools/ditto/retile_johto.py. Do not edit by hand."]
    for name in sorted(moving):
        snake = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).lower()
        lines.append(f'#include "../../../data/tilesets/secondary/johto_fr_{snake}/anim.h"')
    (REPO / "src/data/tilesets/johto_fr_anims.h").write_text("\n".join(lines) + "\n")
    protos = [f"void InitTilesetAnim_JohtoFr{name}(void);\n" for name in sorted(moving)]
    for file, body in (("graphics.h", graphics), ("metatiles.h", metatiles), ("headers.h", headers), (None, protos)):
        path = REPO / "src/data/tilesets" / file if file else REPO / "include/tileset_anims.h"
        text = old = path.read_text()
        block = BEGIN + "\n" + "\n".join(body) + END + "\n"
        if BEGIN in text:
            text = text[:text.index(BEGIN)] + block + text[text.index(END) + len(END) + 1:]
        else:
            text = text.rstrip("\n") + "\n\n" + block
        if text != old:
            path.write_text(text)


def write_constants(done):
    old = {}
    if CONSTANTS.exists():
        old = dict(re.findall(r"#define (METATILE_Johto_\w+)\s+(0x\w+)", CONSTANTS.read_text()))
    for name, s in done.items():
        old = {k: v for k, v in old.items() if not k.startswith(f"METATILE_Johto_{name}_")}
        old.update({f"METATILE_Johto_{name}_{k}": f"0x{v:03X}" for k, v in s.extras.items()})
    lines = ["// Generated by tools/ditto/retile_johto.py ('extra' lines of the drawings). Do not edit by hand.",
             "#ifndef GUARD_CONSTANTS_DITTO_JOHTO_METATILES_H", "#define GUARD_CONSTANTS_DITTO_JOHTO_METATILES_H", ""]
    lines += [f"#define {k} {v}" for k, v in sorted(old.items())]
    CONSTANTS.write_text("\n".join(lines + ["", "#endif // GUARD_CONSTANTS_DITTO_JOHTO_METATILES_H", ""]))


# ------------------------------------------------------------------ checks
@functools.lru_cache(maxsize=None)
def johto_maps():
    """Layout folder -> map.json contents of the maps that use it."""
    groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
    out = collections.defaultdict(list)
    for group in groups["group_order"]:
        for m in groups[group] if "Johto" in group else []:
            j = json.loads((REPO / "data/maps" / m / "map.json").read_text())
            out[folder(all_layouts()[j["layout"]])].append(j)
    return out


@functools.lru_cache(maxsize=None)
def reachable(name):
    """Cells a player can stand on: everything joined to a warp or to a person who can be talked to.
    (Crystal's plateaus are walkable cells behind walls: nobody ever gets there.)"""
    c, seen, todo = Crystal(name), set(), []
    jump = {behaviours()[n]: d for n, d in (("MB_JUMP_SOUTH", (0, 1)), ("MB_JUMP_NORTH", (0, -1)),
                                            ("MB_JUMP_EAST", (1, 0)), ("MB_JUMP_WEST", (-1, 0)))}
    for j in johto_maps()[name]:
        todo += [(w["x"], w["y"]) for w in j["warp_events"]] + [(o["x"], o["y"]) for o in j["object_events"]]
    todo = [p for p in todo if 0 <= p[0] < c.w and 0 <= p[1] < c.h]
    while todo:
        x, y = todo.pop()
        if (x, y) in seen:
            continue
        seen.add((x, y))
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            p = (x + dx, y + dy)
            if not (0 <= p[0] < c.w and 0 <= p[1] < c.h):
                continue
            b = c.attr(c.id(*p)) & 0xFF
            if jump.get(b) == (dx, dy):
                p = (p[0] + dx, p[1] + dy)
                if not (0 <= p[0] < c.w and 0 <= p[1] < c.h):
                    continue
            if c.solid(*p) or b == behaviours().get("MB_IMPASSABLE_NORTH") and dy == 1 \
                    or b == behaviours().get("MB_IMPASSABLE_SOUTH") and dy == -1:
                continue
            todo.append(p)
    return seen


@functools.lru_cache(maxsize=None)
def firered_use():
    """(source name, metatile) -> [times walkable, times solid] on FireRed's own maps."""
    use = collections.defaultdict(lambda: [0, 0])
    for l in all_layouts().values():
        if not l["primary_tileset"].startswith("gTileset_Kanto") or "JohtoFr" in l["secondary_tileset"]:
            continue
        sec = l["secondary_tileset"][len("gTileset_Kanto"):]
        prim = "G" if l["primary_tileset"].endswith("General") else "B"
        for (e,) in struct.iter_unpack("<H", (REPO / l["blockdata_filepath"]).read_bytes()):
            m = e & 0x3FF
            use[(prim if m < PRIMARY else sec), m][bool(e & 0xC00)] += 1
    return use


def check(names):
    """Collision, elevation and behaviour are Crystal's on every cell; pictures agree with them."""
    bad = lint = cells = 0
    use = firered_use()
    dirs = tileset_dirs()
    names_of = {v: k for k, v in behaviours().items()}
    for n in names:
        d, l = Drawing(n), all_layouts()[johto_layouts()[n]["id"]]
        c = d.crystal
        feet = reachable(n)
        prim, sec = Tileset(dirs[l["primary_tileset"]]), Tileset(OUT / ("johto_fr_" + re.sub(
            r"(?<=[a-z0-9])(?=[A-Z])", "_", d.set).lower()))
        now = struct.unpack(f"<{c.w * c.h}H", (REPO / l["blockdata_filepath"]).read_bytes())
        for i, (a, b) in enumerate(zip(c.cells, now)):
            cells += 1
            ts = prim if (b & 0x3FF) < 512 else sec
            attr = struct.unpack_from("<H", ts.attrs, (b & 0x3FF) % 512 * 2)[0]
            if a & 0xFC00 != b & 0xFC00 or attr & 0xFFF != c.attr(a & 0x3FF) & 0xFFF:
                bad += 1
                if bad < 20:
                    print(f"{n} ({i % c.w},{i // c.w}): {a:04X} -> {b:04X}, behaviour or collision changed")
            # the lint: a picture FireRed never lets you walk on, on a cell you walk on, and the reverse
            at = (i % c.w, i // c.w)
            token = d.aliases.get(d.tokens[i], d.tokens[i])
            m = re.fullmatch(r"(\w+):([0-9A-Fa-f]+)(?:/[huvo])*", token)
            if not m or at in d.ok or "DOOR" in names_of.get(c.attr(a & 0x3FF) & 0xFF, ""):
                continue
            ident = int(m.group(2), 16)
            base = source(m.group(1)).base
            walk, solid = use[(m.group(1) if ident >= PRIMARY else "G" if base == "General" else "B"), ident]
            if walk + solid == 0:
                continue
            if c.solid(*at) and solid == 0 or not c.solid(*at) and walk == 0 and at in feet:
                lint += 1
                print(f"lint {n} {at}: {'solid' if c.solid(*at) else 'walkable'} cell drawn with {token}, "
                      f"which FireRed has as {'walkable' if solid == 0 else 'solid'}")
    print(f"{'OK' if not bad else 'FAULTS'}: {cells} cells on {len(names)} layouts, {bad} changed in more than the picture, "
          f"{lint} pictures to look at")
    return bad


# ------------------------------------------------------------------ looking
def grid_over(im, scale, w, h):
    im = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    dr = ImageDraw.Draw(im, "RGBA")
    for x in range(w):
        dr.line([x * 16 * scale, 0, x * 16 * scale, im.height], fill=(255, 255, 255, 110 if x % 5 == 0 else 30))
        if x % 5 == 0:
            dr.text((x * 16 * scale + 2, 1), str(x), fill=(255, 0, 255, 255))
    for y in range(h):
        dr.line([0, y * 16 * scale, im.width, y * 16 * scale], fill=(255, 255, 255, 110 if y % 5 == 0 else 30))
        if y % 5 == 0:
            dr.text((1, y * 16 * scale + 2), str(y), fill=(255, 0, 255, 255))
    return im


def paint(pics, w, h):
    im = Image.new("RGB", (w * 16, h * 16), (255, 0, 255))
    px = im.load()
    for i, p in enumerate(pics):
        if p is None:
            continue
        for n, q in enumerate(p.flat()):
            ox, oy = i % w * 16 + n % 2 * 8, i // w * 16 + n // 2 * 8
            for k, c in enumerate(q.px):
                px[ox + k % 8, oy + k // 8] = (0, 0, 0) if c is None else c24(c)
    return im


def crystal_image(name):
    c = Crystal(name)
    im = Image.new("RGB", (c.w * 16, c.h * 16))
    out = im.load()
    prim, sec = c.ts
    for i, v in enumerate(c.cells):
        m = v & 0x3FF
        ts = prim if m < 512 else sec
        for n, e in enumerate(struct.unpack_from("<8H", ts.metatiles, m % 512 * 16)):
            t = e & 0x3FF
            tile = prim.tile(t) if t < 512 else sec.tile(t - 512)
            if tile is None:
                continue
            pal = (prim if e >> 12 < 6 else sec).pals[e >> 12]
            for y in range(8):
                for x in range(8):
                    k = tile[7 - y if e & 0x800 else y][7 - x if e & 0x400 else x]
                    if k or n < 4:
                        out[i % c.w * 16 + n % 2 * 8 + x, i // c.w * 16 + n % 4 // 2 * 8 + y] = pal[k]
    return im


def show(name, out, scale=2, collision=False):
    c = Crystal(name)
    a = crystal_image(name)
    images = [a]
    if (HERE / f"{name}.txt").exists():
        d = Drawing(name)
        tok = Tokens(d.primary, d.aliases)
        images.append(paint([tok.pic(t) if t else None for t in d.tokens], c.w, c.h))
    if collision:
        for im in images:
            dr = ImageDraw.Draw(im, "RGBA")
            for y in range(c.h):
                for x in range(c.w):
                    if c.solid(x, y):
                        dr.rectangle([x * 16, y * 16, x * 16 + 15, y * 16 + 15], fill=(255, 0, 0, 80))
    images = [grid_over(im, scale, c.w, c.h) for im in images]
    w, h = images[0].size
    tall = w > h
    res = Image.new("RGB", (w, h * len(images) + 8) if tall else (w * len(images) + 8, h), (255, 255, 255))
    for i, im in enumerate(images):
        res.paste(im, (0, i * (h + 8)) if tall else (i * (w + 8), 0))
    res.save(out)
    print(out, res.size)


def sheet(name, out, cols=16, scale=3, everything=False):
    s, use = source(name), firered_use()
    lo = 0 if name in "GB" or name.startswith("Em/") or everything else PRIMARY
    hi = PRIMARY if name in "GB" else s.count
    ids = list(range(lo, hi))
    cw, ch = 16 * scale + 6, 16 * scale + 14
    im = Image.new("RGB", (cols * cw, -(-len(ids) // cols) * ch), (60, 0, 80))
    dr = ImageDraw.Draw(im)
    for n, m in enumerate(ids):
        x, y = n % cols * cw, n // cols * ch
        im.paste(paint([s.pic(m)], 1, 1).resize((16 * scale,) * 2, Image.NEAREST), (x + 3, y + 12))
        walk, solid = use.get((name, m), (0, 0))
        dr.text((x + 3, y), f"{m:03X}" + ("" if walk + solid == 0 else "#" if walk == 0 else "" if solid == 0 else "~"),
                fill="white" if walk + solid else (170, 120, 190))
    im.save(out)
    print(out, im.size, "(# = solid in FireRed, ~ = both, dim = not used on a map)")


def where(token):
    name, ident = token.split(":")
    ident = int(ident, 16)
    for l in all_layouts().values():
        prim, sec = l["primary_tileset"], l["secondary_tileset"]
        if "JohtoFr" in sec or not (sec == "gTileset_Kanto" + name or name == "G" and prim.endswith("KantoGeneral")
                                    or name == "B" and prim.endswith("KantoBuilding")):
            continue
        data = struct.unpack(f"<{l['width'] * l['height']}H", (REPO / l["blockdata_filepath"]).read_bytes()[:l["width"] * l["height"] * 2])
        hits = [i for i, v in enumerate(data) if v & 0x3FF == ident]
        if hits:
            i, w = hits[0], l["width"]
            print(f"{folder(l)}: {len(hits)} times, first at ({i % w},{i // w})")
            for y in range(max(0, i // w - 2), min(l["height"], i // w + 3)):
                print("   ", " ".join(f"{data[y * w + x] & 0x3FF:03X}" for x in range(max(0, i % w - 3), min(w, i % w + 4))))


def firered_text(name, out):
    """A Kanto or Sevii map as tokens, and a picture of it with the same grid: where to copy things from."""
    l = all_layouts().get(name) or next(l for l in all_layouts().values() if folder(l) == name)
    sec = l["secondary_tileset"][len("gTileset_Kanto"):]
    prim = "G" if l["primary_tileset"].endswith("General") else "B"
    w, h = l["width"], l["height"]
    data = struct.unpack(f"<{w * h}H", (REPO / l["blockdata_filepath"]).read_bytes()[:w * h * 2])
    print(f"{name} {w}x{h}: ids from 280 are {sec}:, below {prim}:. '#' = solid, '~' = water")
    for y in range(h):
        print(f"{y:3d} " + " ".join(f"{v & 0x3FF:03X}" + ("#" if v & 0xC00 else "~" if v >> 12 == 1 else " ")
                                    for v in data[y * w:y * w + w]))
    grid_over(paint([source(sec).pic(v & 0x3FF) for v in data], w, h), 2, w, h).save(out)


def crystal_text(name):
    c = Crystal(name)
    print(f"{name} {c.w}x{c.h}, {c.primary}, {c.secondary}. '#' = solid, '~' = water")
    for y in range(c.h):
        print(f"{y:3d} " + " ".join(f"{c.id(x, y):03X}" + ("#" if c.solid(x, y) else "~" if c.cells[y * c.w + x] >> 12 == 1 else " ")
                                    for x in range(c.w)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--only", nargs="+", metavar="LAYOUT")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--show", nargs=2, metavar=("LAYOUT", "PNG"))
    ap.add_argument("--collision", action="store_true", help="with --show: tint solid cells")
    ap.add_argument("--scale", type=int, default=2)
    ap.add_argument("--sheet", nargs=2, metavar=("TILESET", "PNG"))
    ap.add_argument("--crystal", metavar="LAYOUT")
    ap.add_argument("--firered", nargs=2, metavar=("LAYOUT", "PNG"))
    ap.add_argument("--where", metavar="TOKEN")
    ap.add_argument("--todo", action="store_true")
    a = ap.parse_args()
    drawn = sorted(n for n in johto_layouts() if (HERE / f"{n}.txt").exists())
    if a.show:
        show(*a.show, a.scale, a.collision)
    elif a.sheet:
        sheet(*a.sheet)
    elif a.firered:
        firered_text(*a.firered)
    elif a.crystal:
        crystal_text(a.crystal)
    elif a.where:
        where(a.where)
    elif a.todo:
        todo = collections.defaultdict(list)
        for n, l in johto_layouts().items():
            if n not in drawn:
                todo[l["crystal"][0]].append(f"{n}({l['width']}x{l['height']})")
        for k, v in sorted(todo.items()):
            print(f"{k} {len(v)}: {' '.join(sorted(v))}")
        print(f"{len(drawn)} drawn, {sum(map(len, todo.values()))} to do")
    elif a.check:
        sys.exit(1 if check(a.only or drawn) else 0)
    else:
        for n in a.only or []:
            if n not in drawn:
                die(f"{n} has no drawing")
        build(a.only or drawn, drawn)
        sys.exit(1 if check(a.only or drawn) else 0)


if __name__ == "__main__":
    main()
