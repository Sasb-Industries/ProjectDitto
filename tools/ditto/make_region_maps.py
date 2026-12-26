#!/usr/bin/env python3
"""Build the Kanto, Sevii and Johto town maps in the GBA region-map format.

Usage:
    python3 tools/ditto/make_region_maps.py <pokefirered checkout> <pokecrystal checkout>

Emerald's region map is an 8bpp affine background: a tile sheet, a 64x64 one-byte
tilemap and a 48-colour palette loaded at BG palette 7 (pixel values 112..159). This tool
writes the same three files for each region, plus the table that says which map section
each cell of the grid belongs to:

    graphics/pokenav/region_map/{kanto,johto}_map.png   tiles (128 px wide, 16 per row)
    graphics/pokenav/region_map/{kanto,johto}_map.pal   JASC palette, 48 colours
    graphics/pokenav/region_map/{kanto,johto}_map.bin   4096-byte tilemap
    src/data/region_map/region_map_places.h             cell -> map section, per-section boxes

Kanto: FireRed's picture and layout (graphics/region_map/region_map.png, kanto.bin,
src/data/region_map/region_map_layout_kanto.h), moved up three tile rows so the 16 visible
rows of Emerald's frame hold FireRed's rows 4..19. FireRed's layout cells keep their
meaning: cell (c, r) is tile (4 + c, 1 + r).

Sevii: FireRed's three pages (islands 1-3, 4-5, 6-7), placed as Kanto is, with one shared
tile sheet (sevii_map.png/.pal) and a tilemap each (sevii{123,45,67}_map.bin).

Johto: Crystal's Pokegear map (gfx/pokegear/town_map.2bpp, johto.bin, the palette map
and pokegear.pal) in Crystal's own colours, framed by its own border, shifted to tile
column 4. Cells come from landmarks.asm: a town is the cell under its landmark, a
dungeon's cell belongs to the town or route it shares a map section with
(LANDMARK_PARENT in import_crystal.py), and roads are flooded outward from the route
landmarks. Routes 26 and 27 are not on Crystal's Johto map (they are on its Kanto one), so
two short placeholder roads sit in the right margin. Tohjo Falls shares Route 27's
section, Silver Cave and Route 28 share one cell.

Re-run it after changing the sources; the outputs are committed.
"""
import json
import re
import struct
import sys
from collections import Counter, deque
from pathlib import Path

from PIL import Image

REPO = Path(__file__).resolve().parents[2]
GFX = REPO / "graphics/pokenav/region_map"
PLACES = REPO / "src/data/region_map/region_map_places.h"
SECTIONS = REPO / "src/data/region_map/region_map_sections.json"
PAL_BASE = 112  # Emerald loads the map palette at BG palette 7

W, H = 30, 20  # screen in tiles


class Sheet:
    """Deduplicated 8x8 tiles in an 8bpp sheet, with one shared colour list."""

    def __init__(self):
        self.colours = []
        self.tiles = []
        self.index = {}

    def colour(self, rgb):
        if rgb not in self.colours:
            self.colours.append(rgb)
        return self.colours.index(rgb)

    def add(self, rows):
        """rows: 8 lists of 8 RGB tuples. Returns the tile number."""
        key = tuple(tuple(self.colour(c) for c in r) for r in rows)
        if key not in self.index:
            self.index[key] = len(self.tiles)
            self.tiles.append(key)
        return self.index[key]

    def write(self, name, tilemap):
        if len(self.colours) > 48:
            raise SystemExit(f"{name}: {len(self.colours)} colours, 48 fit")
        if len(self.tiles) > 256:
            raise SystemExit(f"{name}: {len(self.tiles)} tiles, 256 fit")
        n = len(self.tiles)
        rows = (n + 15) // 16
        im = Image.new("P", (128, rows * 8), 0)
        pal = [0] * 768
        for i, (r, g, b) in enumerate(self.colours):
            pal[(PAL_BASE + i) * 3:(PAL_BASE + i) * 3 + 3] = [r, g, b]
        im.putpalette(pal)
        px = im.load()
        for t, key in enumerate(self.tiles):
            for y in range(8):
                for x in range(8):
                    px[(t % 16) * 8 + x, (t // 16) * 8 + y] = PAL_BASE + key[y][x]
        im.save(GFX / f"{name}.png")
        lines = ["JASC-PAL", "0100", "48"]
        cols = self.colours + [(0, 0, 0)] * (48 - len(self.colours))
        lines += [f"{r} {g} {b}" for r, g, b in cols]
        (GFX / f"{name}.pal").write_bytes(("\r\n".join(lines) + "\r\n").encode())  # .pal files are CRLF (.gitattributes)
        data = bytearray(4096)
        for y in range(H):
            for x in range(W):
                data[y * 64 + x] = tilemap[y][x]
        (GFX / f"{name}.bin").write_bytes(bytes(data))
        print(f"{name}: {n} tiles, {len(self.colours)} colours")
        return n


def section_ids():
    d = json.loads(SECTIONS.read_text())["map_sections"]
    return [m["id"] for m in d]


def boxes(layout, w, h, xmin, ymin):
    """{mapsec: (x, y, width, height)} bounding boxes of a flat layout, in cells."""
    out = {}
    for y in range(h):
        for x in range(w):
            s = layout[y * w + x]
            if s == "MAPSEC_NONE":
                continue
            if s in out:
                x0, y0, x1, y1 = out[s]
                out[s] = (min(x0, x), min(y0, y), max(x1, x), max(y1, y))
            else:
                out[s] = (x, y, x, y)
    return {s: (x0, y0, x1 - x0 + 1, y1 - y0 + 1) for s, (x0, y0, x1, y1) in out.items()}


# ------------------------------------------------------------------------- Kanto

def jasc(path):
    rows = path.read_text().split("\n")[3:]
    return [tuple(int(v) for v in r.split()) for r in rows if r.strip()]


def kanto(frlg, valid):
    g = frlg / "graphics/region_map"
    png = Image.open(g / "region_map.png")
    pal = jasc(g / "region_map.pal")
    w, h = png.size
    px = png.load()
    ents = list(struct.unpack("<600H", (g / "kanto.bin").read_bytes()))
    # the button that switches to the Sevii pages (tiles at columns 24-26, rows 16-18) is open sea here
    for r in range(16, 19):
        for c in range(24, 27):
            ents[r * 30 + c] = ents[19 * 30 + 23]

    def cell_rows(e):
        t, hf, vf, pb = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1, e >> 12
        tx, ty = t % (w // 8), t // (w // 8)
        rows = []
        for y in range(8):
            row = []
            for x in range(8):
                sx = 7 - x if hf else x
                sy = 7 - y if vf else y
                row.append(pal[pb * 16 + (px[tx * 8 + sx, ty * 8 + sy] & 15)])
            rows.append(row)
        return rows

    sheet = Sheet()
    src = [[sheet.add(cell_rows(ents[r * 30 + c])) for c in range(30)] for r in range(20)]
    # FireRed's picture is columns 3-26; columns 2 and 27 are its white frame. The sea goes on
    # past it to the east and south. To the west the land does: its edge drawn out, falling
    # away to the south as the coast already does there.
    sea = Counter(src[r][c] for r in range(12, 20) for c in range(20, 27)).most_common(1)[0][0]
    tm = [[sea] * W for _ in range(H)]
    sea_rows = sheet.tiles[sea]

    def west_pixel(x, y):  # x 0-23, y in FireRed's picture
        d = 24 - x
        sx, sy = 24 + d // 4, max(16, y - d // 3)
        colour = sheet.colour(cell_rows(ents[sy // 8 * 30 + sx // 8])[sy % 8][sx % 8])
        if any(colour in row for row in sea_rows):
            colour = sea_rows[y % 8][x % 8]
        return sheet.colours[colour]

    for r in range(17):
        for c in range(3, 27):
            tm[r][c] = src[r + 3][c]
        for c in range(3):
            tm[r][c] = sheet.add([[west_pixel(c * 8 + x, (r + 3) * 8 + y) for x in range(8)] for y in range(8)])
    n = sheet.write("kanto_map", tm)

    # layout: FireRed's LAYER_MAP, 22 x 15
    text = (frlg / "src/data/region_map/region_map_layout_kanto.h").read_text()
    layer = text.split("[LAYER_DUNGEON]")[0]
    rows = re.findall(r"\{((?:MAPSEC_\w+(?:, )?)+)\}", layer)
    assert len(rows) == 15, len(rows)
    lay = []
    unknown = Counter()
    for row in rows:
        cells = row.split(", ")
        assert len(cells) == 22
        for s in cells:
            if s != "MAPSEC_NONE" and s not in valid:
                unknown[s] += 1
                s = "MAPSEC_NONE"
            lay.append(s)
    if unknown:
        print("kanto: sections not in this game, left empty:", dict(unknown))
    return lay, 22, 15, 4, 1, n


# ------------------------------------------------------------------------- Sevii

SEVII_PAGES = ("123", "45", "67")


def sevii(frlg, valid):
    """FireRed's three Sevii pages, sharing one tile sheet and palette. Same placement as Kanto.
    A page's cells are its map layer, with the dungeon layer filling the empty ones."""
    g = frlg / "graphics/region_map"
    png = Image.open(g / "region_map.png")
    pal = jasc(g / "region_map.pal")
    w = png.size[0]
    px = png.load()

    def cell_rows(e):
        t, hf, vf, pb = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1, e >> 12
        tx, ty = t % (w // 8), t // (w // 8)
        return [[pal[pb * 16 + (px[tx * 8 + (7 - x if hf else x), ty * 8 + (7 - y if vf else y)] & 15)]
                 for x in range(8)] for y in range(8)]

    sheet = Sheet()
    pages = {}
    for page in SEVII_PAGES:
        ents = list(struct.unpack("<600H", (g / f"sevii_{page}.bin").read_bytes()))
        src = [[sheet.add(cell_rows(ents[r * 30 + c])) for c in range(30)] for r in range(20)]
        sea = Counter(src[r][c] for r in range(3, 19) for c in range(3, 27)).most_common(1)[0][0]
        tm = [[sea] * W for _ in range(H)]
        for r in range(17):
            for c in range(3, 27):  # columns 2 and 27 are FireRed's white frame
                tm[r][c] = src[r + 3][c]
        # the frame has a Kanto page button at columns 24-26, rows 16-18; blank it
        for r in range(13, 16):
            for c in range(24, 27):
                tm[r][c] = sea

        text = (frlg / f"src/data/region_map/region_map_layout_sevii_{page}.h").read_text()
        top, bottom = text.split("[LAYER_DUNGEON]")
        layers = []
        for layer in (top, bottom):
            rows = re.findall(r"\{((?:MAPSEC_\w+(?:, )?)+)\}", layer)
            assert len(rows) == 15, len(rows)
            layers.append([s for row in rows for s in row.split(", ")])
        lay = []
        unknown = Counter()
        for a, b in zip(*layers):
            s = a if a != "MAPSEC_NONE" else b
            if s != "MAPSEC_NONE" and s not in valid:
                unknown[s] += 1
                s = "MAPSEC_NONE"
            lay.append(s)
        if unknown:
            print(f"sevii {page}: sections not in this game, left empty:", dict(unknown))
        pages[page] = (tm, lay)
    for page in SEVII_PAGES:
        n = sheet.write("sevii_map", pages[page][0])
        (GFX / f"sevii{page}_map.bin").write_bytes((GFX / "sevii_map.bin").read_bytes())
    (GFX / "sevii_map.bin").unlink()
    return {page: (pages[page][1], 22, 15, 4, 1) for page in SEVII_PAGES}, n


# ------------------------------------------------------------------------- Johto

CITY = 0x0A
POI = {0x0C, 0x0D, 0x0E, 0x0F}
ROAD = 0x1A
LAND = 0x11
SHIFT = 4  # Crystal's tile column 0 is Emerald's column 4

PALS = [  # pokegear.pal: border, earth, mountain, city, point of interest, mountain point of interest
    [(28, 31, 20), (21, 21, 21), (13, 13, 13), (0, 0, 0)],
    [(28, 31, 20), (0, 31, 0), (0, 0, 31), (0, 0, 0)],
    [(28, 31, 20), (0, 31, 0), (15, 7, 0), (0, 0, 0)],
    [(28, 31, 20), (31, 15, 0), (15, 7, 0), (0, 0, 0)],
    [(28, 31, 20), (0, 31, 0), (0, 0, 31), (31, 0, 0)],
    [(28, 31, 20), (0, 31, 0), (15, 7, 0), (31, 0, 0)],
]


def camel_to_snake(s):
    return re.sub(r"(?<=[a-z])(?=[A-Z0-9])", "_", s).upper()


def johto(crystal, valid):
    g = crystal / "gfx/pokegear"
    png = Image.open(g / "town_map.png")
    bin_ = (g / "johto.bin").read_bytes()
    # which palette each tile uses (town_map_palette_map.asm; 8 tiles per line, 6 lines)
    B, E, M, C, P, Q = range(6)
    pal_of = [E, E, E, M, M, M, B, B, E, E, C, E, P, Q, P, Q, E, E, E, M, M, M, B, B,
              E, E, B, E, E, B, B, B, E, E, E, M, M, M, B, B, B, B, B, B, B, B, B, B]

    def tile_rows(t):
        rows = []
        for y in range(8):
            row = []
            for x in range(8):
                v = 3 - png.getpixel(((t % 16) * 8 + x, (t // 16) * 8 + y)) // 85
                row.append(tuple(round(k * 255 / 31) for k in PALS[pal_of[t]][v]))
            rows.append(row)
        return rows

    sheet = Sheet()
    tile_no = {}

    def tile(t):
        if t not in tile_no:
            tile_no[t] = sheet.add(tile_rows(t))
        return tile_no[t]

    scr = [[bin_[r * 20 + c] for c in range(20)] for r in range(18)]
    # outside Crystal's 20x18 screen: Crystal's border grey
    grey = tuple(round(k * 255 / 31) for k in PALS[0][1])
    margin = sheet.add([[grey] * 8 for _ in range(8)])
    tm = [[margin] * W for _ in range(H)]
    for r in range(18):
        for c in range(20):
            tm[r][c + SHIFT] = tile(scr[r][c])

    # --- cells
    asm = (crystal / "data/maps/landmarks.asm").read_text()
    asm = asm.split("assert_table_length KANTO_LANDMARK")[0]
    lms = re.findall(r"^\s*landmark\s+(-?\d+),\s*(-?\d+),\s*(\w+)Name", asm, re.M)
    lms = [(int(x), int(y), n) for x, y, n in lms[1:]]  # the first is SpecialMapName
    parent = {}
    src = (REPO / "tools/ditto/import_crystal.py").read_text()
    for k, v in re.findall(r'"(\w+)": "(\w+)"', src.split("LANDMARK_PARENT = {")[1].split("}")[0]):
        parent[k] = v

    def section_of(name):
        snake = camel_to_snake(name)
        for cand in (snake, parent.get(snake)):
            if cand and "MAPSEC_" + cand in valid:
                return "MAPSEC_" + cand
        raise SystemExit(f"johto: no map section for landmark {name}")

    def is_sea(t):
        rows = tile_rows(t)
        return t not in POI and sum(1 for row in rows for c in row if c == (0, 0, 255)) >= 20

    owner = {}
    sources = []  # route landmarks seed the flood
    # towns first, then routes, then dungeons (which never take a town's or route's cell)
    kinds = {"town": [], "route": [], "poi": []}
    for x, y, name in lms:
        kind = "town" if re.search(r"(Town|City)$", name) else "route" if re.match(r"Route\d+$", name) else "poi"
        kinds[kind].append((x, y, name))
    for kind in ("town", "route", "poi"):
        for x, y, name in kinds[kind]:
            sec = section_of(name)
            cands = [(y // 8 + dy, x // 8 + dx) for dy in (0, 1) for dx in (0, 1)]
            ok = {"town": lambda t: t == CITY, "poi": lambda t: t in POI,
                  "route": lambda t: t == ROAD or is_sea(t)}[kind]
            pick = next(((r, c) for r, c in cands if ok(scr[r][c]) and (r, c) not in owner), None)
            if pick is None and kind == "route":
                pick = next(((r, c) for r, c in cands if scr[r][c] in POI or scr[r][c] == CITY), None)
                if pick is not None:
                    print(f"johto: {name} has no road under it; its seed is on tile {scr[pick[0]][pick[1]]:#x}")
            if pick is None:
                print(f"johto: {name} ({kind}) at {x},{y} has no icon cell of its own")
                continue
            if kind == "route":
                sources.append((pick, sec))
                if scr[pick[0]][pick[1]] in (ROAD,) or is_sea(scr[pick[0]][pick[1]]):
                    owner[pick] = sec
            else:
                owner[pick] = sec
    # flood outward from the route landmarks: roads over roads, sea over sea; icons are passed through
    dist = {}
    q = deque()
    for pos, sec in sources:
        dist[pos] = sec
        q.append(pos)
    while q:
        r, c = q.popleft()
        sec = dist[(r, c)]
        here = scr[r][c]
        for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nr, nc = r + dr, c + dc
            if not (0 <= nr < 18 and 0 <= nc < 20) or (nr, nc) in dist:
                continue
            t = scr[nr][nc]
            if is_sea(here) or (here in POI and is_sea(t) and False):
                if not is_sea(t):
                    continue
            elif not (t == ROAD or t == CITY or t in POI):
                continue
            dist[(nr, nc)] = sec
            q.append((nr, nc))
    for (r, c), sec in dist.items():
        t = scr[r][c]
        if (t == ROAD or is_sea(t)) and (r, c) not in owner:
            owner[(r, c)] = sec
    unclaimed = [(r, c) for r in range(18) for c in range(20) if scr[r][c] == ROAD and (r, c) not in owner]
    if unclaimed:
        print("johto: roads not reached from a route landmark, left empty:", unclaimed)

    # Routes 26 and 27 (not on Crystal's Johto map): two placeholder roads in the right margin,
    # inside a small panel with Crystal's own frame and grass, so that the Pokedex's glows over
    # them sit on a picture and not on the bare border
    for r in range(3, 13):
        left, fill, right = (0x06, 0x07, 0x17) if r == 3 else (0x26, 0x07, 0x27) if r == 12 else (0x16, 0x11, 0x16)
        for c, t in ((25, left), (26, fill), (27, right)):
            tm[r][c] = tile(t)
    margin = {"MAPSEC_ROUTE_26": [(4, 26), (5, 26), (6, 26)], "MAPSEC_ROUTE_27": [(9, 26), (10, 26), (11, 26)]}
    for sec, cells in margin.items():
        for r, c in cells:
            tm[r][c] = tile(ROAD)
            owner[(r, c - SHIFT)] = sec  # stored in Crystal's frame; shifted below

    xmin, ymin, ch = SHIFT + 1, 1, 16
    full_w = 26 - xmin + 1  # Crystal's 18 interior columns, then the margin through column 26
    lay = [owner.get((r + 1, xmin + c - SHIFT), "MAPSEC_NONE") for r in range(ch) for c in range(full_w)]
    n = sheet.write("johto_map", tm)
    missing = sorted(JOHTO_SECTIONS - set(lay))
    if missing:
        print("johto: sections with no cell:", missing)
    return lay, full_w, ch, xmin, ymin, n


JOHTO_SECTIONS = set()


def emit(name, lay, w, h, xmin, ymin):
    bx = boxes(lay, w, h, xmin, ymin)
    out = [f"// {name}: {w} x {h} cells, cell (0, 0) is tile ({xmin}, {ymin})"]
    out.append(f"#define REGION_{name.upper()}_X_MIN {xmin}")
    out.append(f"#define REGION_{name.upper()}_Y_MIN {ymin}")
    out.append(f"#define REGION_{name.upper()}_WIDTH {w}")
    out.append(f"#define REGION_{name.upper()}_HEIGHT {h}")
    out.append(f"static const mapsec_u8_t sRegionMapLayout_{name}[{w * h}] = {{")
    for r in range(h):
        out.append("    " + ", ".join(lay[r * w:(r + 1) * w]) + ",")
    out.append("};")
    out.append(f"static const struct RegionMapBox sRegionMapBoxes_{name}[] = {{")
    for s, (x, y, bw, bh) in sorted(bx.items()):
        out.append(f"    {{{s}, {x}, {y}, {bw}, {bh}}},")
    out.append("    {MAPSEC_NONE, 0, 0, 0, 0},")
    out.append("};")
    return "\n".join(out)


def main():
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    frlg, crystal = Path(sys.argv[1]), Path(sys.argv[2])
    ids = section_ids()
    valid = set(ids)
    global JOHTO_SECTIONS
    JOHTO_SECTIONS = set(ids[ids.index("MAPSEC_NEW_BARK_TOWN"):])
    k = kanto(frlg, valid)
    j = johto(crystal, valid)
    pages, sn = sevii(frlg, valid)
    text = ["// Generated by tools/ditto/make_region_maps.py. Do not edit by hand.",
            "// Which map section each cell of the Kanto and Johto town maps belongs to.", "",
            emit("Kanto", *k[:5]), "", emit("Johto", *j[:5]), ""]
    for page, v in pages.items():
        text += [emit("Sevii" + page, *v), ""]
    PLACES.write_text("\n".join(text))
    # src/region_map.c carries the tile counts for gbagfx; keep them in step
    c = (REPO / "src/region_map.c").read_text()
    for name, n in (("kanto", k[5]), ("johto", j[5]), ("sevii", sn)):
        m = re.search(name + r"_map\.png\", \"\.8bpp\.lz\", \"-num_tiles (\d+)", c)
        if not m or int(m.group(1)) != n:
            print(f"!! set -num_tiles {n} for {name}_map.png in src/region_map.c")


if __name__ == "__main__":
    main()
