#!/usr/bin/env python3
"""Import Johto maps and tilesets from a pret/pokecrystal checkout.

Usage:
    python3 tools/ditto/import_crystal.py /path/to/pokecrystal

What it brings over: layouts, tilesets, map headers, warps and map-to-map
connections, for every Johto map plus Routes 26-28, Tohjo Falls, Mt. Silver
and the Fast Ship. Kanto maps are skipped (FireRed's Kanto is already
imported). Like the Kanto importer it leaves NPCs, signs, triggers and scripts
behind; every imported map gets an empty scripts.inc.

How Game Boy Color data becomes GBA data:

* A Crystal "block" is 4x4 tiles (32x32 px); an Emerald metatile is 2x2 tiles
  (16x16 px), the size of one step. Each block becomes four metatiles, so a
  map W x H blocks becomes 2W x 2H metatiles. Event coordinates are already in
  steps and carry over unchanged; connection offsets are doubled.
* Crystal collision is stored per block quadrant, which is exactly one
  metatile, so every metatile gets its own behaviour and collision.
* Tiles are 2bpp (4 colours). Colour c becomes GBA colour index c+1, because
  index 0 is transparent on the GBA. Tile 0 of every primary is left blank.
* Crystal picks palettes per map (indoor/outdoor/cave, special tilesets) and
  swaps roof tiles and roof colours per town. On the GBA those belong to the
  tileset, so each Crystal tileset becomes one primary tileset (tiles and
  metatiles) plus one secondary per palette/roof combination ("variant").
  Secondaries hold the 7 map palettes in slots 6-12, the 9 roof tiles at tile
  512, and any metatiles beyond the primary's 512.
* Only the daytime palettes are used. Day/night is a later engine feature.
* One-sided walls (COLL_*_WALL, the cliff edges you cannot step across) become
  MB_IMPASSABLE_*: both engines block crossing that one edge of the tile, in
  either direction.
* Ledges move one tile. Crystal puts the hop on the floor tile at the top of the
  ledge (COLL_HOP_*): walking off it into the wall beyond jumps two tiles.
  Emerald puts it on the ledge itself: walking into a wall tile with MB_JUMP_*
  jumps over it. So the hop tile becomes plain floor and the wall tile next to it
  in the hop direction gets a copy of its metatile with the jump behaviour.

Safe to re-run: generated sections are replaced, not duplicated, and hand-added
object_events, coord_events, bg_events and scripts.inc are kept.
Hand-made changes to imported layouts and warps live in
tools/ditto/map_overrides.py and are re-applied on every run.
"""
import json
import re
import struct
import sys
from pathlib import Path

from PIL import Image

import johto_levels  # tools/ditto/johto_levels.py: the story stage and levels of every Johto map
import map_overrides  # hand-made changes re-applied on every run (tools/ditto/map_overrides.py)

REPO = Path(__file__).resolve().parents[2]
PREFIX = "Johto"
BEGIN = "// BEGIN ditto:import_crystal (generated, do not edit by hand)"
END = "// END ditto:import_crystal"
MANIFEST = REPO / "tools/ditto/import_crystal.manifest.json"
RETILE = REPO / "tools/ditto/johto_retile"  # the drawings in FireRed's tiles, and crystal/, the grids they start from

NUM_PRIMARY = 512  # tiles and metatiles in an Emerald primary tileset
ROOF_FIRST, ROOF_LEN = 0x0A, 9  # Crystal swaps these tiles per town
ROOF_TILESETS = {"TILESET_JOHTO", "TILESET_JOHTO_MODERN", "TILESET_BATTLE_TOWER_OUTSIDE"}
# Crystal palette 0-6 (gray, red, green, water, yellow, brown, roof) -> GBA slot 6-12,
# palette 7 (text) -> slot 5 in the primary.
GBA_SLOT = [6, 7, 8, 9, 10, 11, 12, 5]

SKIP_GROUPS = {"CableClub"}
# Kanto-range landmarks we still want: the Johto-Kanto border and Mt. Silver.
EXTRA_LANDMARKS = {"LANDMARK_ROUTE_26", "LANDMARK_ROUTE_27", "LANDMARK_TOHJO_FALLS",
                   "LANDMARK_ROUTE_28", "LANDMARK_FAST_SHIP"}

# Palette indexes into bg_tiles.pal per environment and period (data/maps/environment_colors.asm).
_OUT = {"morning": [0x00, 0x01, 0x02, 0x28, 0x04, 0x05, 0x06, 0x07],
        "day": [0x08, 0x09, 0x0A, 0x28, 0x0C, 0x0D, 0x0E, 0x0F],
        "night": [0x10, 0x11, 0x12, 0x29, 0x14, 0x15, 0x16, 0x17]}
_IN = {"morning": [0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x07],
       "day": [0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x07],
       "night": [0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x07]}
_DUN = {"morning": list(range(0x00, 0x08)), "day": list(range(0x08, 0x10)), "night": list(range(0x10, 0x18))}
ENV_PERIOD_PALETTES = {"TOWN": _OUT, "ROUTE": _OUT, "INDOOR": _IN, "GATE": _IN,
                       "CAVE": _DUN, "DUNGEON": _DUN, "ENVIRONMENT_5": _DUN}
PERIODS = ("day", "morning", "night")
ENV_PALETTES = {
    "TOWN": [0x08, 0x09, 0x0A, 0x28, 0x0C, 0x0D, 0x0E, 0x0F],
    "ROUTE": [0x08, 0x09, 0x0A, 0x28, 0x0C, 0x0D, 0x0E, 0x0F],
    "INDOOR": [0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x07],
    "GATE": [0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x07],
    "CAVE": list(range(0x08, 0x10)),
    "DUNGEON": list(range(0x08, 0x10)),
    "ENVIRONMENT_5": list(range(0x08, 0x10)),
}
# Tilesets that replace all 8 palettes (engine/tilesets/tileset_palettes.asm).
SPECIAL_PALETTES = {
    "TILESET_HOUSE": "house.pal",
    "TILESET_RADIO_TOWER": "radio_tower.pal",
    "TILESET_POKECOM_CENTER": "pokecom_center.pal",
    "TILESET_BATTLE_TOWER_INSIDE": "battle_tower_inside.pal",
    "TILESET_ICE_PATH": "ice_path.pal",  # except in INDOOR maps
}

# Met locations are one byte and only ~39 map-section values are free, so dungeons and
# landmarks share their town's or route's section. Their own name still shows on entry
# (see src/data/johto_map_names.h).
LANDMARK_PARENT = {
    "SPROUT_TOWER": "VIOLET_CITY", "RUINS_OF_ALPH": "ROUTE_32", "UNION_CAVE": "ROUTE_33",
    "SLOWPOKE_WELL": "AZALEA_TOWN", "ILEX_FOREST": "ROUTE_34", "RADIO_TOWER": "GOLDENROD_CITY",
    "NATIONAL_PARK": "ROUTE_35", "BURNED_TOWER": "ECRUTEAK_CITY", "TIN_TOWER": "ECRUTEAK_CITY",
    "LIGHTHOUSE": "OLIVINE_CITY", "BATTLE_TOWER": "ROUTE_40", "WHIRL_ISLANDS": "ROUTE_41",
    "MT_MORTAR": "ROUTE_42", "LAKE_OF_RAGE": "ROUTE_43", "ICE_PATH": "ROUTE_44",
    "DRAGONS_DEN": "BLACKTHORN_CITY", "DARK_CAVE": "ROUTE_31", "SILVER_CAVE": "ROUTE_28",
    "TOHJO_FALLS": "ROUTE_27", "FAST_SHIP": "OLIVINE_CITY",
}
POPUP_THEME = {"TOWN": "MAPPOPUP_THEME_WOOD", "ROUTE": "MAPPOPUP_THEME_WOOD", "CAVE": "MAPPOPUP_THEME_STONE",
               "DUNGEON": "MAPPOPUP_THEME_STONE", "INDOOR": "MAPPOPUP_THEME_MARBLE",
               "GATE": "MAPPOPUP_THEME_MARBLE", "ENVIRONMENT_5": "MAPPOPUP_THEME_MARBLE"}

MAP_TYPES = {"TOWN": "MAP_TYPE_TOWN", "ROUTE": "MAP_TYPE_ROUTE", "INDOOR": "MAP_TYPE_INDOOR",
             "GATE": "MAP_TYPE_INDOOR", "CAVE": "MAP_TYPE_UNDERGROUND",
             "DUNGEON": "MAP_TYPE_UNDERGROUND", "ENVIRONMENT_5": "MAP_TYPE_INDOOR"}

# Placeholder music until the Gold/Silver soundtrack is ported.
MUSIC = [("POKEMON_CENTER", "MUS_POKE_CENTER"), ("GYM", "MUS_GYM"), ("ROUTE", "MUS_RG_ROUTE3")]
ENV_MUSIC = {"TOWN": "MUS_RG_PEWTER", "ROUTE": "MUS_RG_ROUTE3", "CAVE": "MUS_RG_MT_MOON",
             "DUNGEON": "MUS_RG_POKE_TOWER"}


CELL_KIND = {"wall": (1, 0), "water": (0, 1), "land": (0, 3), "whirlpool": (1, 1)}  # collision, elevation


# Crystal blocks a step if the tile being left has a wall on the edge being crossed
# (GetMovementPermissions.MovementPermissionsData) or the tile being entered has one on
# the edge facing the player (.Down/.Up/.Left/.Right in home/map.asm). Emerald's
# IsMetatileDirectionallyImpassable tests MB_IMPASSABLE_* the same two ways, so the
# mapping is one to one. The *_BUOY versions are the same thing on water; Emerald has no
# surfable one-sided wall, so they stop the import (Crystal's maps use none).
SIDE_WALLS = {"RIGHT_WALL": "MB_IMPASSABLE_EAST", "LEFT_WALL": "MB_IMPASSABLE_WEST",
              "UP_WALL": "MB_IMPASSABLE_NORTH", "DOWN_WALL": "MB_IMPASSABLE_SOUTH",
              "DOWN_RIGHT_WALL": "MB_IMPASSABLE_SOUTHEAST", "DOWN_LEFT_WALL": "MB_IMPASSABLE_SOUTHWEST",
              "UP_RIGHT_WALL": "MB_IMPASSABLE_NORTHEAST", "UP_LEFT_WALL": "MB_IMPASSABLE_NORTHWEST"}
SIDE_BUOYS = {w.replace("WALL", "BUOY") for w in SIDE_WALLS}

# Direction name -> (dx, dy, Emerald ledge behaviour for the tile jumped over).
HOP_STEP = {"DOWN": (0, 1, "MB_JUMP_SOUTH"), "UP": (0, -1, "MB_JUMP_NORTH"),
            "LEFT": (-1, 0, "MB_JUMP_WEST"), "RIGHT": (1, 0, "MB_JUMP_EAST")}


def hop_directions(name):
    """Directions a Crystal hop tile jumps in: HOP_DOWN_LEFT hops both down and left."""
    if not name or not name.startswith("HOP_"):
        return []
    return name[len("HOP_"):].split("_")


def behavior_for(name):
    """Emerald behaviour for a Crystal collision constant name (without COLL_)."""
    if name is None:
        return "MB_NORMAL"
    if "TALL_GRASS" in name or name.startswith("GRASS_"):
        return "MB_TALL_GRASS"
    if "LONG_GRASS" in name:
        return "MB_LONG_GRASS"
    if name.startswith("WATERFALL"):
        return "MB_WATERFALL"
    if name.startswith("WHIRLPOOL"):
        return "MB_WHIRLPOOL"
    if name.startswith("HEADBUTT_TREE"):
        return "MB_HEADBUTT_TREE"
    if name.startswith(("WATER", "CURRENT")) or "BUOY" in name:
        return "MB_POND_WATER"
    if name.startswith("ICE"):
        return "MB_ICE"
    if name.startswith("HOP_"):
        return "MB_NORMAL"  # the jump goes on the ledge tile beside it: see hop_directions()
    if name in SIDE_WALLS:
        return SIDE_WALLS[name]
    carpets = {"WARP_CARPET_DOWN": "MB_SOUTH_ARROW_WARP", "WARP_CARPET_UP": "MB_NORTH_ARROW_WARP",
               "WARP_CARPET_LEFT": "MB_WEST_ARROW_WARP", "WARP_CARPET_RIGHT": "MB_EAST_ARROW_WARP"}
    if name in carpets:
        return carpets[name]
    # Crystal walks the player one step south on arriving only at a door, staircase or cave
    # mouth (DoPlayerMovement .warps in engine/overworld/player_movement.asm), as Emerald
    # does at MB_NON_ANIMATED_DOOR. Its other warp tiles (pits, warp panels, ladders) leave
    # the player standing where they land, often with a wall to the south; MB_LADDER warps
    # on stepping and does the same.
    if name in ("DOOR", "DOOR_79", "STAIRCASE", "CAVE"):
        return "MB_NON_ANIMATED_DOOR"
    if name.startswith(("LADDER", "DOOR", "STAIRCASE", "CAVE", "WARP", "PIT")):
        return "MB_LADDER"
    return {"COUNTER": "MB_COUNTER", "COUNTER_98": "MB_COUNTER", "BOOKSHELF": "MB_BOOKSHELF",
            "MART_SHELF": "MB_SHOP_SHELF"}.get(name, "MB_NORMAL")


def camel(const):
    return "".join(w.capitalize() for w in const.split("_"))


def snake(name):
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).lower()


def replace_block(path, body, comment="//"):
    begin, end = BEGIN.replace("//", comment, 1), END.replace("//", comment, 1)
    text = path.read_text()
    block = f"{begin}\n{body.rstrip()}\n{end}\n"
    if begin in text:
        text = re.sub(re.escape(begin) + r".*?" + re.escape(end) + r"\n", lambda _: block, text, flags=re.S)
    else:
        text = text.rstrip("\n") + "\n\n" + block
    path.write_text(text)


def asm_lines(path):
    for line in path.read_text().splitlines():
        line = line.split(";", 1)[0].strip()
        if line:
            yield line


def args(line):
    return [a.strip() for a in line.split(None, 1)[1].split(",")] if " " in line or "\t" in line else []


# ------------------------------------------------------------- crystal data

class Crystal:
    def __init__(self, root):
        self.root = root
        self.read_collision()
        self.read_palettes()
        self.read_tilesets()
        self.read_maps()
        self.anim = AnimSimulator(self)
        self.read_field_move_blocks()
        self.read_treemons()

    def read_field_move_blocks(self):
        """{"cut"/"whirlpool": {tileset const: [(block, replacement)]}} for trees and whirlpools."""
        self.field_blocks = {"cut": {}, "whirlpool": {}}
        table, labels, current = None, {}, None
        lines = list(asm_lines(self.root / "data/collision/field_move_blocks.asm"))
        for line in lines:
            if line.startswith("CutTreeBlockPointers"):
                table = "cut"
            elif line.startswith("WhirlpoolBlockPointers"):
                table = "whirlpool"
            elif line.startswith("dbw") and table:
                ts, label = args(line)
                labels[(table, label)] = ts
            elif re.match(r"\.\w+:", line) and table:
                current = labels.get((table, line.rstrip(":")))
            elif line.startswith("db ") and current:
                a = [x.strip() for x in line[3:].split(",")]
                if a[0] == "-1" or len(a) < 3:
                    current = None if a[0] == "-1" else current
                    continue
                num = lambda v: int(v.replace("$", ""), 16) if "$" in v else int(v)
                if num(a[2]) == 0:  # animation 0 is a tree or whirlpool; 1 is cutting grass
                    self.field_blocks[table].setdefault(current, []).append((num(a[0]), num(a[1])))

    def read_treemons(self):
        self.treemon_sets, current, which = {}, None, None
        for line in asm_lines(self.root / "data/wild/treemons.asm"):
            m = re.match(r"TreeMonSet_(\w+):", line)
            if m:
                current = m.group(1)
                self.treemon_sets[current] = [[], []]
                which = 0
            elif line.startswith("db ") and current:
                a = [x.strip() for x in line[3:].split(",")]
                if a[0] == "-1":
                    which += 1
                elif which < 2 and len(a) == 3:
                    self.treemon_sets[current][which].append((int(a[0]), a[1], int(a[2])))
        self.treemon_map = {}
        for line in asm_lines(self.root / "data/wild/treemon_maps.asm"):
            if line.startswith("treemon_map"):
                mapc, setc = args(line)
                self.treemon_map[mapc] = camel(setc[len("TREEMON_SET_"):])

    def read_collision(self):
        self.coll_name, self.coll_value = {}, {}
        for name, val in re.findall(r"DEF COLL_(\w+)\s+EQU \$([0-9a-fA-F]+)",
                                    (self.root / "constants/collision_constants.asm").read_text()):
            self.coll_name[int(val, 16)] = name
            self.coll_value[name] = int(val, 16)
        perm = []
        for line in asm_lines(self.root / "data/collision/collision_permissions.asm"):
            if line.startswith("db "):
                perm.append(line[3:])
        self.permission = perm  # index -> "LAND_TILE" / "WATER_TILE" / "WALL_TILE | TALK" ...

    def coll_kind(self, value):
        if (self.coll_name.get(value) or "").startswith("WHIRLPOOL"):
            return "whirlpool"
        p = self.permission[value] if value < len(self.permission) else "WALL_TILE"
        return "wall" if "WALL" in p else "water" if "WATER" in p else "land"

    def read_palettes(self):
        def rgbs(path):
            nums = [int(n) for n in re.findall(r"\d+", " ".join(
                l[3:] for l in asm_lines(path) if l.startswith("RGB")))]
            return [tuple(nums[i:i + 3]) for i in range(0, len(nums), 3)]
        colours = rgbs(self.root / "gfx/tilesets/bg_tiles.pal")
        self.bg_pals = [colours[i:i + 4] for i in range(0, len(colours), 4)]
        self.special = {k: [rgbs(self.root / "gfx/tilesets" / f)[i:i + 4] for i in range(0, 32, 4)]
                        for k, f in SPECIAL_PALETTES.items()}
        roof = rgbs(self.root / "gfx/tilesets/roofs.pal")
        self.roof_pals = [roof[i * 4:i * 4 + 2] for i in range(len(roof) // 4)]  # morn/day colours 1-2
        self.roof_pals_night = [roof[i * 4 + 2:i * 4 + 4] for i in range(len(roof) // 4)]
        self.roof_gfx, groups = [], []
        for line in asm_lines(self.root / "data/maps/roofs.asm"):
            if line.startswith("INCBIN"):
                self.roof_gfx.append(self.root / line.split('"')[1].replace(".2bpp", ".png"))
            elif line.startswith("db "):
                groups.append(line[3:])
        roof_ids = {}
        for line in asm_lines(self.root / "data/maps/roofs.asm"):
            m = re.match(r"const (ROOF_\w+)", line)
            if m:
                roof_ids[m.group(1)] = len(roof_ids)
        self.group_roof = [None if g == "-1" else roof_ids[g] for g in groups]  # by 0-based group

    def read_tilesets(self):
        consts = [m for m in re.findall(r"const (TILESET_\w+)",
                                        (self.root / "constants/tileset_constants.asm").read_text())]
        names = [re.match(r"tileset Tileset(\w+)", l).group(1)
                 for l in asm_lines(self.root / "data/tilesets.asm") if l.startswith("tileset ")]
        # tileset 0 is a duplicate of Johto; const_def starts at 1 for TILESET_JOHTO
        self.tileset_name = dict(zip(consts, names[1:]))
        gfx = (self.root / "gfx/tilesets.asm").read_text()
        pal = (self.root / "gfx/tileset_palette_maps.asm").read_text()
        self.tilesets = {}
        for const, name in self.tileset_name.items():
            def find(text, suffix):
                m = re.search(rf"Tileset{name}{suffix}::?\s*(?:\w+::?\s*)*(INC\w+)\s+\"([^\"]+)\"", text)
                return self.root / m.group(2)
            tiles = find(gfx, "GFX")
            self.tilesets[const] = {
                "name": name,
                "tiles": tiles.with_name(tiles.name.replace(".2bpp.lz", ".png").replace(".2bpp", ".png")),
                "meta": find(gfx, "Meta"),
                "coll": find(gfx, "Coll"),
                "palmap": find(pal, "PalMap"),
            }

    def read_maps(self):
        # map constants (sizes) in group order
        groups, sizes, gname = [], {}, None
        for line in asm_lines(self.root / "constants/map_constants.asm"):
            if line.startswith("newgroup"):
                gname = args(line)[0]
                groups.append((gname, []))
            elif line.startswith("map_const"):
                c, w, h = args(line)
                groups[-1][1].append(c)
                sizes[c] = (int(w), int(h))
        # map headers, same order
        headers, current = {}, None
        for line in asm_lines(self.root / "data/maps/maps.asm"):
            m = re.match(r"MapGroup_(\w+):", line)
            if m:
                current = m.group(1)
                headers[current] = []
            elif line.startswith("map ") and current:
                a = args(line)
                headers[current].append(dict(name=a[0], tileset=a[1], env=a[2], landmark=a[3],
                                             music=a[4], palette=a[6]))
        self.maps = {}
        for gi, ((gconst, consts), (gname, hdrs)) in enumerate(zip(groups, headers.items())):
            for c, h in zip(consts, hdrs):
                h.update(const=c, group=gname, group_index=gi + 1, size=sizes[c])
                self.maps[c] = h
        self.by_name = {h["name"]: h for h in self.maps.values()}
        # landmarks
        lm = [m for m in re.findall(r"const (LANDMARK_\w+)",
                                    (self.root / "constants/landmark_constants.asm").read_text())]
        text = (self.root / "constants/landmark_constants.asm").read_text()
        kanto_first = len(re.findall(r"const LANDMARK_\w+", text.split("DEF KANTO_LANDMARK")[0]))
        self.johto_landmarks = set(lm[:kanto_first])
        names = dict(re.findall(r'^(\w+)Name:\s*db "([^"]*)"',
                                (self.root / "data/maps/landmarks.asm").read_text(), re.M))
        order = [re.match(r"landmark\s+-?\d+,\s*-?\d+,\s*(\w+)Name", l).group(1)
                 for l in asm_lines(self.root / "data/maps/landmarks.asm") if l.startswith("landmark ")]
        self.landmark_name = {}
        for const, label in zip(lm, order):
            text = names.get(label, "").replace("<BSP>", " ").replace("¯", " ").rstrip("@")
            self.landmark_name[const] = re.sub(r"\s+", " ", text).strip()
        # block files
        label_file, pending = {}, []
        for line in asm_lines(self.root / "data/maps/blocks.asm"):
            m = re.match(r"(\w+)_Blocks::?", line)
            if m:
                pending.append(m.group(1))
            elif line.startswith("INCBIN"):
                for p in pending:
                    label_file[p] = self.root / line.split('"')[1]
                pending = []
        self.blocks = label_file
        # connections
        self.connections, current = {}, None
        for line in asm_lines(self.root / "data/maps/attributes.asm"):
            if line.startswith("map_attributes"):
                a = args(line)
                current = a[1]
                self.connections[current] = {"border": int(a[2].replace("$", ""), 16), "list": []}
            elif line.startswith("connection") and current:
                a = args(line)
                off = int(eval(a[3])) if len(a) == 4 else int(eval(a[3])) - int(eval(a[4]))
                self.connections[current]["list"].append((a[0], a[2], off))

    def warps(self, name):
        out = []
        for line in asm_lines(self.root / "maps" / f"{name}.asm"):
            if line.startswith("warp_event"):
                x, y, dest, wid = args(line)
                out.append((int(x), int(y), dest, int(wid)))
        return out

    def palette_map(self, const):
        """tile id (0-255) -> Crystal palette 0-7."""
        names = ["GRAY", "RED", "GREEN", "WATER", "YELLOW", "BROWN", "ROOF", "TEXT"]
        banks = {"0": [], "1": []}
        for line in asm_lines(self.tilesets[const]["palmap"]):
            if line.startswith("tilepal"):
                a = args(line)
                banks[a[0]] += a[1:]  # listed in tile order (even tile = low nibble)
        out = [7] * 256  # 0x60-0x7F is the font area: text palette
        for t, n in enumerate(banks["0"][:0x60]):
            out[t] = names.index(n) if n in names else 7
        for t, n in enumerate(banks["1"][:0x60]):
            out[0x80 + t] = names.index(n) if n in names else 7
        return out

    def collision(self, const):
        out = []
        for line in asm_lines(self.tilesets[const]["coll"]):
            if line.startswith("tilecoll"):
                vals = []
                for a in args(line):
                    vals.append(self.coll_value[a] if a in self.coll_value else int(a, 16))
                out.append(vals)
        return out


def tile_pixels(img, index):
    """2bpp tile `index` of a Crystal greyscale PNG as 64 colour numbers 0-3 (0 = white)."""
    cols = img.width // 8
    x0, y0 = (index % cols) * 8, (index // cols) * 8
    px = img.load()
    out = []
    for y in range(8):
        for x in range(8):
            if y0 + y >= img.height:
                out.append(0)
                continue
            v = px[x0 + x, y0 + y]
            if isinstance(v, tuple):
                v = v[0]
            out.append(3 - round(v / 85))
    return out


def write_tiles_png(tiles, path):
    """tiles: list of 64-pixel lists of GBA colour indexes."""
    rows = max(1, (len(tiles) + 15) // 16)
    img = Image.new("P", (128, rows * 8), 0)
    img.putpalette([v for i in range(16) for v in (i * 16, i * 16, i * 16)])
    px = img.load()
    for n, t in enumerate(tiles):
        x0, y0 = (n % 16) * 8, (n // 16) * 8
        for i, c in enumerate(t):
            px[x0 + i % 8, y0 + i // 8] = c
    img.save(path, bits=4)


def write_pal(path, colours):
    lines = ["JASC-PAL", "0100", "16"]
    for r, g, b in colours:
        lines.append(f"{r * 255 // 31} {g * 255 // 31} {b * 255 // 31}")
    path.write_bytes(("\r\n".join(lines) + "\r\n").encode())  # .gitattributes stores .pal as CRLF


def gba_palette(gbc):
    """4 GBC colours -> 16-colour GBA palette with the GBC colours at 1-4."""
    return [(0, 0, 0)] + list(gbc) + [(0, 0, 0)] * 11


# ---------------------------------------------------------------- animations

def encode_2bpp(px):
    out = bytearray()
    for y in range(8):
        lo = hi = 0
        for x in range(8):
            c = px[y * 8 + x]
            lo |= (c & 1) << (7 - x)
            hi |= ((c >> 1) & 1) << (7 - x)
        out += bytes((lo, hi))
    return out


def decode_2bpp(data):
    return [((data[2 * y] >> (7 - x)) & 1) | (((data[2 * y + 1] >> (7 - x)) & 1) << 1)
            for y in range(8) for x in range(8)]


class AnimSimulator:
    """Runs Crystal's tile-animation script (data/tileset_anims.asm) frame by frame,
    so the game can replay the exact tile contents without reimplementing each routine."""

    def __init__(self, cr):
        self.cr = cr
        engine = (cr.root / "engine/tilesets/tileset_anims.asm").read_text()
        incbin = dict(re.findall(r'^(\w+):\s*INCBIN "([^"]+)"', engine, re.M))
        def png_tiles(path):
            img = Image.open(cr.root / path.replace(".2bpp", ".png")).convert("L")
            return [encode_2bpp(tile_pixels(img, i)) for i in range((img.width // 8) * (img.height // 8))]
        self.pointers = {}
        for name, tile, src in re.findall(r"^(\w+):[ \t]*dw vTiles2 tile \$(\w+),[ \t]*(\w+)", engine, re.M):
            self.pointers[name] = (int(tile, 16), png_tiles(incbin[src]))
        g = lambda f: png_tiles(f"gfx/tilesets/{f}.2bpp")
        self.water = [t for t in g("water/water")]
        self.flower = [g("flower/cgb_1")[0], g("flower/cgb_2")[0]]
        self.fountain = [g(f"fountain/{i}")[0] for i in range(1, 6)]
        self.lava = [g(f"lava/{i}")[0] for i in range(1, 5)]
        self.tree = [g(f"forest-tree/{i}")[0] for i in range(1, 5)]
        self.scripts, pending, last_was_frame = {}, [], False
        # Newer pokecrystal keeps the scripts in data/tileset_anims.asm as "tileframe Func, arg";
        # older checkouts have them in the engine file as "dw arg, Func".
        script_file = cr.root / "data/tileset_anims.asm"
        if not script_file.exists():
            script_file = cr.root / "engine/tilesets/tileset_anims.asm"
        for line in asm_lines(script_file):
            old = re.match(r"dw\s+(.+),\s*(\w+)$", line)
            if old:
                arg = old.group(1).strip()
                line = f"tileframe {old.group(2)}" + ("" if arg == "NULL" else f", {arg}")
            m = re.match(r"(\w+):", line)
            if m:
                if last_was_frame:
                    pending = []  # a label after a script starts a new script
                pending.append(m.group(1))
                self.scripts[m.group(1)] = []
                last_was_frame = False
            elif line.startswith("tileframe"):
                a = args(line)
                for p in pending:
                    self.scripts[p].append((a[0], a[1] if len(a) > 1 else None))
                last_was_frame = True
            else:
                pending, last_was_frame = [], False

    @staticmethod
    def tile_arg(arg):
        m = re.match(r"vTiles2 tile \$(\w+)", arg or "")
        return int(m.group(1), 16) if m else None

    def run(self, script_name, initial):
        """initial: {crystal tile id: 16-byte 2bpp}. Returns (period, {tile: [state per frame]})."""
        script = self.scripts.get(script_name) or []
        if not any(f not in ("WaitTileAnimation", "DoneTileAnimation", "StandingTileFrame8",
                             "StandingTileFrame", "AnimateWaterPalette", "FlickeringCaveEntrancePalette")
                   for f, _ in script):
            return 0, {}
        touched = {0x03, 0x0C, 0x0F, 0x38, 0x5B}
        touched |= {self.tile_arg(a) for _, a in script if self.tile_arg(a) is not None}
        touched |= {self.pointers[a][0] for _, a in script if a in self.pointers}
        vram = {t: bytearray(d) for t, d in initial.items() if t in touched}
        buf = bytearray(16)
        timer = frame = 0

        def write(tile, data):
            vram[tile] = bytearray(data)

        def step():
            nonlocal timer, frame, buf
            fn, arg = script[frame]
            frame += 1
            t = self.tile_arg(arg)
            if fn == "DoneTileAnimation":
                frame = 0
            elif fn == "StandingTileFrame8":
                timer = (timer + 1) & 7
            elif fn == "StandingTileFrame":
                timer = (timer + 1) & 7  # every reader uses only the low 3 bits
            elif fn == "AnimateWaterTile":
                write(t, self.water[(timer >> 1) & 3])
            elif fn == "AnimateFlowerTile":
                write(0x03, self.flower[(timer >> 1) & 1])
            elif fn == "AnimateFountainTile":
                write(t, self.fountain[[0, 1, 2, 3, 2, 3, 4, 0][timer & 7]])
            elif fn in ("ForestTreeLeftAnimation", "ForestTreeLeftAnimation2"):
                write(0x0C, self.tree[0])  # only animates during the Celebi event
            elif fn in ("ForestTreeRightAnimation", "ForestTreeRightAnimation2"):
                write(0x0F, self.tree[2])
            elif fn == "AnimateLavaBubbleTile1":
                write(0x5B, self.lava[(((timer & 6) >> 1) + 2) & 3])
            elif fn == "AnimateLavaBubbleTile2":
                write(0x38, self.lava[(timer >> 1) & 3])
            elif fn == "AnimateTowerPillarTile":
                dest, frames = self.pointers[arg]
                write(dest, frames[[0, 1, 2, 3, 4, 3, 2, 1][timer & 7]])
            elif fn == "AnimateWhirlpoolTile":
                dest, frames = self.pointers[arg]
                write(dest, frames[timer & 3])
            elif fn == "ReadTileToAnimBuffer":
                buf = bytearray(vram.get(t, bytes(16)))
            elif fn == "WriteTileFromAnimBuffer":
                write(t, buf)
            elif fn in ("ScrollTileRightLeft", "ScrollTileUpDown"):
                timer = (timer + 1) & 7
                if fn == "ScrollTileRightLeft":
                    buf = scroll(buf, "left" if timer & 4 else "right")
                else:
                    buf = scroll(buf, "down" if timer & 4 else "up")
            elif fn in ("ScrollTileLeft", "ScrollTileRight", "ScrollTileUp", "ScrollTileDown"):
                buf = scroll(buf, fn[len("ScrollTile"):].lower())
            # palette animations and waits change no tiles

        def scroll(b, way):
            b = bytearray(b)
            if way == "left":
                return bytearray(((x << 1) | (x >> 7)) & 0xFF for x in b)
            if way == "right":
                return bytearray(((x >> 1) | (x << 7)) & 0xFF for x in b)
            rows = [b[i:i + 2] for i in range(0, 16, 2)]
            rows = rows[-1:] + rows[:-1] if way == "down" else rows[1:] + rows[:1]
            return bytearray(x for r in rows for x in r)

        def state():
            return (timer, frame, bytes(buf), tuple(sorted((k, bytes(v)) for k, v in vram.items())))

        seen, history = {}, []
        while True:
            st = state()
            if st in seen:
                start = seen[st]
                break
            seen[st] = len(history)
            history.append({k: bytes(v) for k, v in vram.items()})
            step()
            if len(history) > 20000:
                raise SystemExit(f"{script_name}: animation does not repeat")
        cycle = history[start:]
        tiles = {k for frame_state in cycle for k in frame_state
                 if len({fs.get(k) for fs in cycle}) > 1}
        return len(cycle), {k: [fs[k] for fs in cycle] for k in sorted(tiles)}


# ------------------------------------------------------------------ tilesets

class TilesetBuilder:
    """One Crystal tileset -> one primary plus secondaries per variant."""

    def __init__(self, cr, const, em_behaviors):
        self.cr, self.const = cr, const
        ts = cr.tilesets[const]
        self.name = {"Johto": "Outdoor", "JohtoModern": "OutdoorModern"}.get(ts["name"], ts["name"])
        self.sym = PREFIX + self.name
        img = Image.open(ts["tiles"]).convert("L")
        n_src = (img.width // 8) * (img.height // 8)
        self.src_tiles = [tile_pixels(img, i) for i in range(n_src)]
        self.roofed = const in ROOF_TILESETS
        palmap = cr.palette_map(const)
        coll = cr.collision(const)
        meta = ts["meta"].read_bytes()
        n_blocks = len(meta) // 16

        # GBA primary tiles: 0 blank, 1..n_src Crystal tiles (colour+1), then one solid tile.
        self.solid = 1 + n_src
        self.gba_tiles = [[0] * 64] + [[c + 1 for c in t] for t in self.src_tiles] + [[1] * 64]

        def entry(t):
            pal = GBA_SLOT[palmap[t]]
            if self.roofed and ROOF_FIRST <= t < ROOF_FIRST + ROOF_LEN:
                return (NUM_PRIMARY + t - ROOF_FIRST) | (pal << 12)
            if t < 0x60:
                idx = 1 + t if t < n_src else 0
            elif t >= 0x80 and t - 0x80 < 0x60:
                idx = 1 + 0x60 + (t - 0x80) if 0x60 + (t - 0x80) < n_src else 0
            else:
                idx = self.solid  # font area: shows as a flat colour
            return idx | (pal << 12)

        self.metatiles, self.attrs, index = [], [], {}
        self.quad = []  # block -> [metatile id for TL, TR, BL, BR]
        self.quad_kind = []  # block -> [land/water/wall per quadrant]
        self.quad_coll = []  # block -> Crystal collision value per quadrant
        self.em_behaviors, self.index = em_behaviors, index
        for b in range(n_blocks):
            blk = meta[b * 16:(b + 1) * 16]
            cv = coll[b] if b < len(coll) else [0, 0, 0, 0]
            ids, kinds = [], []
            for q in range(4):
                qx, qy = q % 2, q // 2
                tiles = [blk[(2 * qy + dy) * 4 + 2 * qx + dx] for dy in range(2) for dx in range(2)]
                entries = tuple(entry(t) for t in tiles)
                if cr.coll_name.get(cv[q]) in SIDE_BUOYS:
                    raise SystemExit(f"{const}: block {b} uses COLL_{cr.coll_name[cv[q]]}, which has no Emerald behaviour")
                beh = em_behaviors[behavior_for(cr.coll_name.get(cv[q]))]
                key = (entries, beh)
                if key not in index:
                    index[key] = len(self.metatiles)
                    self.metatiles.append(entries)
                    self.attrs.append(beh | (1 << 12))  # METATILE_LAYER_TYPE_COVERED
                ids.append(index[key])
                kinds.append(cr.coll_kind(cv[q]))
            self.quad.append(ids)
            self.quad_kind.append(kinds)
            self.quad_coll.append(list(cv))
        self.variants = {}  # key -> secondary symbol suffix
        self.timed = {}  # secondary symbol -> {period: palette folder} for authored morning/night
        # tile animations: Crystal tile id -> GBA primary tile index
        self.anim_period, self.anims = 0, {}
        script = f"Tileset{ts['name']}Anim"
        initial = {t: encode_2bpp(self.src_tiles[t]) for t in range(min(0x60, n_src))}
        period, anims = cr.anim.run(script, initial)
        if self.roofed:
            anims = {t: v for t, v in anims.items() if not ROOF_FIRST <= t < ROOF_FIRST + ROOF_LEN}
        if anims:
            self.anim_period = period
            self.anims = {1 + t: frames for t, frames in anims.items()}

    def with_behavior(self, metatile, behavior):
        """Id of a metatile drawn like `metatile` but with another behaviour, added if new.
        Layouts ask for these (ledges), so tilesets are written after the layouts."""
        beh = self.em_behaviors[behavior]
        key = (self.metatiles[metatile], beh)
        if key not in self.index:
            self.index[key] = len(self.metatiles)
            self.metatiles.append(self.metatiles[metatile])
            self.attrs.append(beh | (1 << 12))
        return self.index[key]

    def metatile_bytes(self, mts):
        out = bytearray()
        for entries in mts:
            out += struct.pack("<4H", *entries) + struct.pack("<4H", 0, 0, 0, 0)
        return bytes(out)

    def variant(self, pals, roof, tag):
        key = (tuple(tuple(tuple(c) for c in pals[p]) for p in PERIODS), roof)
        if key not in self.variants:
            name = f"{self.sym}_{tag}"
            n = 2
            while name in self.variants.values():
                name, n = f"{self.sym}_{tag}{n}", n + 1
            self.variants[key] = name
        return self.variants[key]

    def write(self):
        if len(self.metatiles) > 1024:
            raise SystemExit(f"{self.const}: {len(self.metatiles)} metatiles, more than 1024")
        made = []
        d = REPO / "data/tilesets/primary" / f"johto_{snake(self.name)}"
        (d / "palettes").mkdir(parents=True, exist_ok=True)
        write_tiles_png(self.gba_tiles, d / "tiles.png")
        prim = self.metatiles[:NUM_PRIMARY]
        (d / "metatiles.bin").write_bytes(self.metatile_bytes(prim))
        (d / "metatile_attributes.bin").write_bytes(struct.pack(f"<{len(prim)}H", *self.attrs[:NUM_PRIMARY]))
        text = self.cr.bg_pals[7]  # the text palette never changes
        for i in range(16):
            write_pal(d / "palettes" / f"{i:02d}.pal", gba_palette(text if i == 5 else self.cr.bg_pals[0x08]))
        made.append((self.sym, d.relative_to(REPO), False))

        # INCBIN cannot include an empty file, so a secondary always has at least one metatile.
        over = self.metatiles[NUM_PRIMARY:] or [(0, 0, 0, 0)]
        over_attrs = self.attrs[NUM_PRIMARY:] or [0]
        for (period_pals, roof), sym in sorted(self.variants.items(), key=lambda kv: kv[1]):
            pals = period_pals[0]
            d = REPO / "data/tilesets/secondary" / f"johto_{snake(sym[len(PREFIX):])}"
            (d / "palettes").mkdir(parents=True, exist_ok=True)
            if roof is not None:
                img = Image.open(self.cr.roof_gfx[roof]).convert("L")
                roof_tiles = [tile_pixels(img, i) for i in range(ROOF_LEN)]
            elif self.roofed:
                roof_tiles = self.src_tiles[ROOF_FIRST:ROOF_FIRST + ROOF_LEN]
            else:
                roof_tiles = []
            write_tiles_png([[c + 1 for c in t] for t in roof_tiles] or [[0] * 64], d / "tiles.png")
            (d / "metatiles.bin").write_bytes(self.metatile_bytes(over))
            (d / "metatile_attributes.bin").write_bytes(struct.pack(f"<{len(over)}H", *over_attrs))
            timed = {}
            for period, ppals in zip(PERIODS, period_pals):
                if period != "day" and ppals == period_pals[0]:
                    continue
                folder = d / ("palettes" if period == "day" else f"palettes_{period}")
                folder.mkdir(exist_ok=True)
                for i in range(16):
                    gbc = ppals[GBA_SLOT.index(i)] if i in GBA_SLOT[:7] else self.cr.bg_pals[0x08]
                    write_pal(folder / f"{i:02d}.pal", gba_palette(gbc))
                if period != "day":
                    timed[period] = folder.relative_to(REPO)
            self.timed[sym] = timed
            made.append((sym, d.relative_to(REPO), True))
        return made


def anim_c(builders):
    """Generated tile animations for the Johto primaries (included by src/tileset_anims.c)."""
    out = ["// Generated by tools/ditto/import_crystal.py. Do not edit by hand.",
           "// Johto tile animations, replayed frame by frame from Crystal's animation scripts.", ""]
    protos = []
    for b in builders:
        if not b.anims:
            continue
        sym = b.sym
        calls = []
        for n, (gba_tile, states) in enumerate(sorted(b.anims.items())):
            frames = list(dict.fromkeys(states))
            seq = [frames.index(s) for s in states]
            words = []
            for f in frames:
                px = [c + 1 for c in decode_2bpp(f)]
                data = bytes((px[i] | (px[i + 1] << 4)) for i in range(0, 64, 2))
                words.append(", ".join(f"0x{data[i] | (data[i + 1] << 8):04X}" for i in range(0, 32, 2)))
            out.append(f"static const u16 s{sym}Anim{n}_Frames[][16] =\n{{\n"
                       + "".join(f"    {{ {w} }},\n" for w in words) + "};")
            out.append(f"static const u8 s{sym}Anim{n}_Sequence[] = {{ {', '.join(map(str, seq))} }};\n")
            calls.append(f"    if (timer == 0 || s{sym}Anim{n}_Sequence[timer] != s{sym}Anim{n}_Sequence[timer - 1])\n"
                         f"        AppendTilesetAnimToBuffer(s{sym}Anim{n}_Frames[s{sym}Anim{n}_Sequence[timer]], "
                         f"(u16 *)(BG_VRAM + TILE_OFFSET_4BPP({gba_tile})), TILE_SIZE_4BPP);")
        out.append(f"static void TilesetAnim_{sym}(u16 timer)\n{{\n" + "\n".join(calls) + "\n}\n")
        out.append(f"void InitTilesetAnim_{sym}(void)\n{{\n    sPrimaryTilesetAnimCounter = 0;\n"
                   f"    sPrimaryTilesetAnimCounterMax = {b.anim_period};\n"
                   f"    sPrimaryTilesetAnimCallback = TilesetAnim_{sym};\n}}\n")
        protos.append(f"void InitTilesetAnim_{sym}(void);")
    (REPO / "src/data/tilesets/johto_anims.h").write_text("\n".join(out))
    replace_block(REPO / "include/tileset_anims.h", "\n".join(protos))


def tileset_c(made, callbacks):
    headers, graphics, metatiles = [], [], []
    for sym, d, secondary in made:
        headers.append(
            f"const struct Tileset gTileset_{sym} =\n{{\n    .isCompressed = TRUE,\n"
            f"    .isSecondary = {'TRUE' if secondary else 'FALSE'},\n    .tiles = gTilesetTiles_{sym},\n"
            f"    .palettes = gTilesetPalettes_{sym},\n    .metatiles = gMetatiles_{sym},\n"
            f"    .metatileAttributes = gMetatileAttributes_{sym},\n    .callback = {callbacks.get(sym, 'NULL')},\n}};\n")
        pals = "\n".join(f'\tINCGFX_U16("{d}/palettes/{i:02d}.pal", ".gbapal"),' for i in range(16))
        graphics.append(
            f'const u32 gTilesetTiles_{sym}[] = INCGFX_U32("{d}/tiles.png", ".4bpp.lz");\n\n'
            f"const u16 gTilesetPalettes_{sym}[][16] =\n{{\n{pals}\n}};\n")
        metatiles.append(
            f'const u16 gMetatiles_{sym}[] = INCBIN_U16("{d}/metatiles.bin");\n'
            f'const u16 gMetatileAttributes_{sym}[] = INCBIN_U16("{d}/metatile_attributes.bin");\n')
    base = REPO / "src/data/tilesets"
    replace_block(base / "headers.h", "\n".join(headers))
    replace_block(base / "graphics.h", "\n".join(graphics))
    replace_block(base / "metatiles.h", "\n".join(metatiles))


def map_palettes(cr, m):
    """{period: 8 palettes} that Crystal loads for this map, and a short tag naming them."""
    env, ts = m["env"], m["tileset"]
    if ts in SPECIAL_PALETTES and not (ts == "TILESET_ICE_PATH" and env == "INDOOR"):
        fixed = [list(p) for p in cr.special[ts]]  # special tilesets ignore the time of day
        return {p: fixed for p in PERIODS}, camel(ts[len("TILESET_"):])
    out = {}
    for period in PERIODS:
        pals = [list(cr.bg_pals[i]) for i in ENV_PERIOD_PALETTES[env][period]]
        if env in ("TOWN", "ROUTE"):
            roof = (cr.roof_pals_night if period == "night" else cr.roof_pals)[m["group_index"]]
            pals[6] = [pals[6][0], roof[0], roof[1], pals[6][3]]
        out[period] = pals
    tag = {"TOWN": "Outdoor", "ROUTE": "Outdoor", "INDOOR": "Indoor", "GATE": "Indoor"}.get(env, "Cave")
    if env in ("TOWN", "ROUTE"):
        tag += m["group"]
    return out, tag


# ---------------------------------------------------------------------- main

def time_palettes_c(builders):
    """Authored morning/night palettes for src/day_night.c (src/data/tilesets/time_palettes.h)."""
    out = ["// Generated by tools/ditto/import_crystal.py. Do not edit by hand.",
           "// Crystal's morning and night palettes for each Johto secondary tileset.", ""]
    rows = []
    for b in builders:
        for sym, timed in sorted(b.timed.items()):
            if not timed:
                continue
            out.append(f"extern const struct Tileset gTileset_{sym};")
            refs = {}
            for period in ("morning", "night"):
                if period not in timed:
                    refs[period] = "NULL"
                    continue
                name = f"gTilesetPalettes_{sym}_{period.capitalize()}"
                pals = "\n".join(f'    INCGFX_U16("{timed[period]}/{i:02d}.pal", ".gbapal"),' for i in range(16))
                out.append(f"static const u16 {name}[][16] =\n{{\n{pals}\n}};")
                refs[period] = name
            rows.append(f"    {{ &gTileset_{sym}, {refs['morning']}, {refs['night']} }},")
    out.append("\nconst struct TilesetTimePalettes gTilesetTimePalettes[] =\n{\n" + "\n".join(rows) + "\n    { NULL },\n};")
    (REPO / "src/data/tilesets/time_palettes.h").write_text("\n".join(out) + "\n")


def is_cut_tree(o):
    return o.get("graphics_id") == "OBJ_EVENT_GFX_CUTTABLE_TREE" and o.get("script") == "EventScript_CutTree"


def field_moves_c(cr, builders, chosen, map_id, map_name):
    """Whirlpool replacements and Headbutt tables for src/ditto_field_moves.c."""
    species = set(re.findall(r"#define (SPECIES_\w+)", (REPO / "include/constants/species.h").read_text()))
    out = ["// Generated by tools/ditto/import_crystal.py. Do not edit by hand.", ""]
    externs, rows = set(), []
    for ts, pairs in cr.field_blocks["whirlpool"].items():
        b = builders.get(ts)
        if not b:
            continue
        for block, repl in pairs:
            for q in range(4):
                if (cr.coll_name.get(b.quad_coll[block][q]) or "").startswith("WHIRLPOOL"):
                    externs.add(b.sym)
                    rows.append(f"    {{ &gTileset_{b.sym}, {b.quad[block][q]}, {b.quad[repl][q]} }},")
    out += [f"extern const struct Tileset gTileset_{s};" for s in sorted(externs)] + [""]
    out.append("static const struct FieldMoveReplacement sWhirlpoolReplacements[] =\n{\n" + "\n".join(rows) + "\n};\n")
    count = max(len(t) for sets in cr.treemon_sets.values() for t in sets)
    out.append(f"#define TREEMON_COUNT {count}\n")
    # Crystal's headbutt levels are for its own route order. Each Crystal set is written once per
    # story stage of the maps that use it, with its levels scaled into that stage's wild range
    # (tools/ditto/johto_levels.py); a set with a single level uses the middle of the range.
    variants = []   # (set name, stage)
    for m in sorted(chosen, key=lambda m: m["const"]):
        n = cr.treemon_map.get(m["const"])
        if n in cr.treemon_sets and cr.treemon_sets[n][0]:
            key = (n, johto_levels.stage_of(map_name[m["const"]]))
            if key not in variants:
                variants.append(key)

    def releveled(n, stage):
        lo_hi = johto_levels.wild_range(stage) or johto_levels.trainer_range(stage)
        levels = [l for table in cr.treemon_sets[n] for _, _, l in table]
        lo, hi = min(levels), max(levels)
        if hi == lo:
            return lambda l: (lo_hi[0] + lo_hi[1]) // 2
        return lambda l: johto_levels.scale_range(l, l, lo, hi, *lo_hi)[0]

    for n, stage in variants:
        scale = releveled(n, stage)
        for which, table in zip(("Common", "Rare"), cr.treemon_sets[n]):
            entries = []
            for pct, sp, lvl in table + [(0, "NONE", 0)] * (count - len(table)):
                const = "SPECIES_" + sp
                if const not in species:
                    raise SystemExit(f"treemon species {sp} has no Emerald constant")
                entries.append(f"    {{ {pct}, {const}, {scale(lvl) if sp != 'NONE' else 0} }},")
            out.append(f"static const struct TreeMon sTreeMons_{n}_{stage}_{which}[] =\n{{\n" + "\n".join(entries) + "\n};")
    out.append("\nstatic const struct TreeMonSet sTreeMonSets[] =\n{\n"
               + "\n".join(f"    {{ sTreeMons_{n}_{stage}_Common, sTreeMons_{n}_{stage}_Rare }}," for n, stage in variants) + "\n};\n")
    maps = []
    for m in sorted(chosen, key=lambda m: m["const"]):
        n = cr.treemon_map.get(m["const"])
        key = (n, johto_levels.stage_of(map_name[m["const"]])) if n in cr.treemon_sets else None
        if key in variants:
            mid = map_id[m["const"]]
            maps.append(f"    {{ MAP_GROUP({mid}), MAP_NUM({mid}), {variants.index(key)} }},")
    out.append("static const struct TreeMonMap sTreeMonMaps[] =\n{\n" + "\n".join(maps) + "\n};")
    (REPO / "src/data/johto_field_moves.h").write_text("\n".join(out) + "\n")


def load_em_behaviors():
    body = re.search(r"enum\s*\{(.*?)\};", (REPO / "include/constants/metatile_behaviors.h").read_text(), re.S).group(1)
    body = re.sub(r"//.*", "", body)
    em, i = {}, 0
    for e in (x.strip() for x in body.split(",")):
        if not e:
            continue
        if "=" in e:
            e, v = (p.strip() for p in e.split("="))
            i = int(v, 0)
        em[e] = i
        i += 1
    return em


def write_crystal_index(index, made):
    """Which Crystal tilesets each grid in johto_retile/crystal uses, and where those are."""
    index = dict(sorted(index.items()))
    index["_tilesets"] = {f"gTileset_{sym}": str(path) for sym, path, _ in sorted(made)}
    (RETILE / "crystal/index.json").write_text(json.dumps(index, indent=1) + "\n")


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    cr = Crystal(Path(sys.argv[1]).resolve())
    em_beh = load_em_behaviors()

    # 1. choose maps
    chosen = [m for m in cr.maps.values()
              if m["group"] not in SKIP_GROUPS
              and (m["landmark"] in cr.johto_landmarks or m["landmark"] in EXTRA_LANDMARKS)
              and m["landmark"] != "LANDMARK_SPECIAL"]
    chosen_consts = {m["const"] for m in chosen}

    # 2. names, avoiding clashes with maps and layouts we do not own
    groups_path = REPO / "data/maps/map_groups.json"
    em_groups = json.loads(groups_path.read_text())
    layouts_path = REPO / "data/layouts/layouts.json"
    em_layouts = json.loads(layouts_path.read_text())
    manifest = json.loads(MANIFEST.read_text()) if MANIFEST.exists() else {"layouts": [], "maps": []}
    ours_groups = {g for g in em_groups["group_order"] if g.startswith("gMapGroup_" + PREFIX)}
    ours_layouts = set(manifest["layouts"])
    other_names = {n for g in em_groups["group_order"] if g not in ours_groups for n in em_groups[g]}
    other_ids = set()
    for n in other_names:
        p = REPO / "data/maps" / n / "map.json"
        if p.exists():
            other_ids.add(json.loads(p.read_text())["id"])
    other_layout_ids = {l["id"] for l in em_layouts["layouts"] if l and l["id"] not in ours_layouts}
    other_layout_dirs = {Path(l["blockdata_filepath"]).parent.name for l in em_layouts["layouts"]
                         if l and l["id"] not in ours_layouts}
    map_name, map_id = {}, {}
    for m in chosen:
        name, mid = m["name"], "MAP_" + m["const"]
        if name in other_names or mid in other_ids or name in other_layout_dirs:
            name, mid = f"{PREFIX}_{name}", f"MAP_{PREFIX.upper()}_{m['const']}"
        map_name[m["const"]], map_id[m["const"]] = name, mid

    # 3. tilesets and variants
    builders = {}
    layout_key = {}
    for m in chosen:
        ts = m["tileset"]
        if ts not in builders:
            builders[ts] = TilesetBuilder(cr, ts, em_beh)
        b = builders[ts]
        pals, tag = map_palettes(cr, m)
        roof = cr.group_roof[m["group_index"]] if b.roofed else None
        if roof is not None and m["env"] in ("TOWN", "ROUTE"):
            tag = tag  # roof graphics follow the group, already in the tag for outdoor maps
        elif roof is not None:
            tag += m["group"]
        sec = b.variant(pals, roof, tag)
        layout_key[m["const"]] = (cr.blocks[m["name"]], ts, sec)

    # 4. layouts: one per (block file, tileset, variant)
    layout_of, new_layouts, seen, cut_trees = {}, [], {}, {}
    crystal_index = {}
    ledges, unconverted_hops = 0, []
    for m in sorted(chosen, key=lambda m: m["const"]):
        key = layout_key[m["const"]]
        if key in seen:
            layout_of[m["const"]] = seen[key]
            continue
        name = map_name[m["const"]]
        lid = "LAYOUT_" + map_id[m["const"]][len("MAP_"):]
        if lid in other_layout_ids:
            lid = f"LAYOUT_{PREFIX.upper()}_{m['const']}"
        seen[key] = layout_of[m["const"]] = lid
        b = builders[m["tileset"]]
        w, h = m["size"]
        blk = key[0].read_bytes()
        cells = [0] * (4 * w * h)
        crystal = [None] * (4 * w * h)  # Crystal collision name per step
        cut = dict(cr.field_blocks["cut"].get(m["tileset"], []))
        cut_trees[lid] = []
        for by in range(h):
            for bx in range(w):
                bid = blk[by * w + bx] if by * w + bx < len(blk) else 0
                if bid >= len(b.quad):
                    bid = 0
                for q in range(4):
                    src = bid
                    x, y = 2 * bx + q % 2, 2 * by + q // 2
                    if bid in cut and (cr.coll_name.get(b.quad_coll[bid][q]) or "").startswith("CUT_TREE"):
                        # The tree becomes Emerald's cuttable-tree object over the cleared ground.
                        src = cut[bid]
                        cut_trees[lid].append((x, y))
                    coll, elev = CELL_KIND[b.quad_kind[src][q]]
                    cells[y * 2 * w + x] = b.quad[src][q] | (coll << 10) | (elev << 12)
                    crystal[y * 2 * w + x] = cr.coll_name.get(b.quad_coll[src][q])
        # Ledges: the wall next to each hop tile, in the hop direction, becomes the Emerald
        # ledge. Crystal only hops when the step itself fails, so a hop tile facing open
        # ground (or water, or the map edge) is left as floor and reported.
        jumps = {}
        for i, cname in enumerate(crystal):
            for d in hop_directions(cname):
                dx, dy, beh = HOP_STEP[d]
                tx, ty = i % (2 * w) + dx, i // (2 * w) + dy
                t = ty * 2 * w + tx
                if not (0 <= tx < 2 * w and 0 <= ty < 2 * h) or (cells[t] >> 10) & 3 != 1 \
                        or (cells[t] >> 12) != 0 or behavior_for(crystal[t]) != "MB_NORMAL":
                    unconverted_hops.append(f"{name} ({i % (2 * w)}, {i // (2 * w)}) {cname} {d}")
                elif jumps.setdefault(t, beh) != beh:
                    raise SystemExit(f"{name}: the wall at ({tx}, {ty}) is a ledge in two directions")
        for t, beh in jumps.items():
            cells[t] = b.with_behavior(cells[t] & 0x3FF, beh) | (cells[t] & 0xFC00)
        ledges += len(jumps)
        map_overrides.patch_layout(name, cells, 2 * w)
        # The Crystal grid is retile_johto.py's input, which draws the map in FireRed's tiles. A layout
        # with no drawing yet is used as it is, in Crystal's look.
        d = REPO / "data/layouts" / name
        d.mkdir(parents=True, exist_ok=True)
        drawn = (RETILE / f"{name}.txt").exists()
        border = cr.connections.get(m["const"], {}).get("border", 0)
        border = border if border < len(b.quad) else 0
        grid = struct.pack(f"<{len(cells)}H", *cells)
        edge = struct.pack("<4H", *[b.quad[border][q] | (1 << 10) for q in range(4)])
        for folder, file, data in ((RETILE / "crystal", f"{name}.bin", grid), (RETILE / "crystal", f"{name}.border.bin", edge),
                                   (None if drawn else d, "map.bin", grid), (None if drawn else d, "border.bin", edge)):
            if folder:
                folder.mkdir(parents=True, exist_ok=True)
                (folder / file).write_bytes(data)
        crystal_index[name] = [f"gTileset_{b.sym}", f"gTileset_{key[2]}"]
        if 2 * w * 2 * h > 0 and (2 * w + 15) * (2 * h + 14) > 10240:
            raise SystemExit(f"{name} is too large for Emerald's map buffer")
        new_layouts.append({
            "id": lid, "name": f"{name}_Layout", "width": 2 * w, "height": 2 * h,
            "primary_tileset": f"gTileset_{b.sym}", "secondary_tileset": f"gTileset_{key[2]}",  # retile_johto.py sets its own
            "border_filepath": f"data/layouts/{name}/border.bin",
            "blockdata_filepath": f"data/layouts/{name}/map.bin",
        })
    # Our layouts go back where they were in the list, so a re-run does not shuffle the file.
    kept = [l for l in em_layouts["layouts"] if not l or l["id"] not in ours_layouts]
    at = next((i for i, l in enumerate(em_layouts["layouts"]) if l and l["id"] in ours_layouts), len(kept))
    at = sum(1 for l in em_layouts["layouts"][:at] if not l or l["id"] not in ours_layouts)
    em_layouts["layouts"] = kept[:at] + new_layouts + kept[at:]
    layouts_path.write_text(json.dumps(em_layouts, indent=2) + "\n")

    # Tilesets are written now that the layouts have asked for their ledge metatiles.
    made = []
    for b in builders.values():
        made += b.write()
    tileset_c(made, {b.sym: f"InitTilesetAnim_{b.sym}" for b in builders.values() if b.anims})
    anim_c(builders.values())
    time_palettes_c(builders.values())

    # 5. map sections (met locations) and per-map names shown on entry
    def mapsec_of(m):
        lm = m["landmark"][len("LANDMARK_"):]
        return "MAPSEC_" + LANDMARK_PARENT.get(lm, lm)
    mapsecs = sorted({mapsec_of(m) for m in chosen},
                     key=lambda ms: list(cr.landmark_name).index("LANDMARK_" + ms[len("MAPSEC_"):]))
    sec_path = REPO / "src/data/region_map/region_map_sections.json"
    secs = json.loads(sec_path.read_text())
    owned = set(manifest.get("mapsecs", []))
    clash = {e["id"] for e in secs["map_sections"] if e["id"] not in owned} & set(mapsecs)
    if clash:
        raise SystemExit(f"map sections already exist: {sorted(clash)}")
    secs["map_sections"] = [e for e in secs["map_sections"] if e["id"] not in owned] + [
        {"id": ms, "name": cr.landmark_name["LANDMARK_" + ms[len("MAPSEC_"):]]} for ms in mapsecs]
    sec_path.write_text(json.dumps(secs, indent=2, ensure_ascii=False) + "\n")
    if len(secs["map_sections"]) + 1 > 0xFD:
        raise SystemExit("too many map sections: met location values 0xFD-0xFF are reserved")
    strings, rows = {}, []
    for m in sorted(chosen, key=lambda m: m["const"]):
        name = cr.landmark_name[m["landmark"]]
        sym = strings.setdefault(name, "sJohtoMapName_" + re.sub(r"\W", "", name.title().replace(" ", "")))
        rows.append(f"    {{ MAP_GROUP({map_id[m['const']]}), MAP_NUM({map_id[m['const']]}), {sym}, "
                    f"{POPUP_THEME[m['env']]} }},")
    (REPO / "src/data/johto_map_names.h").write_text(
        "// Generated by tools/ditto/import_crystal.py. Do not edit by hand.\n"
        "// The name shown on entering each Johto map, and its pop-up frame.\n\n"
        + "".join(f'static const u8 {sym}[] = _("{name}");\n' for name, sym in strings.items())
        + "\nstatic const struct JohtoMapName sJohtoMapNames[] =\n{\n" + "\n".join(rows) + "\n};\n")

    # 6. maps
    songs = (REPO / "include/constants/songs.h").read_text()
    music_map = REPO / "tools/ditto/crystal_music_map.json"
    gsc_music = json.loads(music_map.read_text()) if music_map.exists() else {}
    gsc_music.setdefault("MUSIC_NONE", "MUS_NONE")  # Crystal plays silence there too
    missing_music = set()
    dropped_warps = dropped_conns = 0
    for m in chosen:
        c = m["const"]
        # Gold/Silver songs from tools/ditto/convert_crystal_music.py. The Radio Tower's
        # "RADIO_TOWER_MUSIC |" flag (Rocket takeover music) is a story state; use the base song.
        crystal_music = m["music"].split("|")[-1].strip()
        music = gsc_music.get(crystal_music)
        if music is None:
            music = next((mus for k, mus in MUSIC if k in crystal_music), ENV_MUSIC.get(m["env"], "MUS_RG_PEWTER"))
            missing_music.add(crystal_music)
        if not re.search(rf"\b{music}\b", songs):
            raise SystemExit(f"{music} is not in include/constants/songs.h; run convert_crystal_music.py")
        dirs = {"north": "up", "south": "down", "west": "left", "east": "right"}
        conns = []
        for direction, target, off in cr.connections.get(c, {}).get("list", []):
            if target in chosen_consts:
                conns.append({"map": map_id[target], "offset": 2 * off, "direction": dirs[direction]})
            else:
                dropped_conns += 1
        warps = []
        for i, (x, y, dest, wid) in enumerate(cr.warps(m["name"])):
            if dest in chosen_consts:
                warps.append({"x": x, "y": y, "elevation": 0, "dest_map": map_id[dest], "dest_warp_id": str(wid - 1)})
            else:  # leads to a map we did not import: loop back so warp ids stay stable
                warps.append({"x": x, "y": y, "elevation": 0, "dest_map": map_id[c], "dest_warp_id": str(i)})
                dropped_warps += 1
        map_overrides.patch_warps(map_name[c], warps)
        outdoor = m["env"] in ("TOWN", "ROUTE")
        out = {
            "id": map_id[c], "name": map_name[c], "layout": layout_of[c], "music": music,
            "region_map_section": mapsec_of(m), "requires_flash": m["palette"] == "PALETTE_DARK",
            "weather": map_overrides.MAP_WEATHER.get(map_name[c], "WEATHER_SUNNY" if outdoor else "WEATHER_NONE"),
            "map_type": MAP_TYPES[m["env"]],
            "allow_cycling": m["env"] in ("TOWN", "ROUTE", "CAVE", "DUNGEON"),
            "allow_escaping": m["env"] in ("CAVE", "DUNGEON"),
            "allow_running": m["env"] not in ("INDOOR", "GATE", "ENVIRONMENT_5"),
            "show_map_name": m["env"] in ("TOWN", "ROUTE", "CAVE", "DUNGEON"),
            "battle_scene": "MAP_BATTLE_SCENE_GYM" if "Gym" in m["name"] else "MAP_BATTLE_SCENE_NORMAL",
            "connections": conns or None,
            "object_events": [], "warp_events": warps, "coord_events": [], "bg_events": [],
        }
        d = REPO / "data/maps" / map_name[c]
        d.mkdir(parents=True, exist_ok=True)
        mj = d / "map.json"
        if mj.exists():
            old = json.loads(mj.read_text())
            for key in ("object_events", "coord_events", "bg_events"):
                out[key] = old.get(key, [])
        # Generated cut trees are rebuilt every run; everything else added by hand is kept.
        out["object_events"] = [o for o in out["object_events"] if not is_cut_tree(o)]
        trees = cut_trees.get(layout_of[c], [])
        if len(trees) > 15:
            raise SystemExit(f"{map_name[c]}: more cut trees than temporary flags")
        for i, (x, y) in enumerate(trees):
            out["object_events"].append({
                "graphics_id": "OBJ_EVENT_GFX_CUTTABLE_TREE", "x": x, "y": y, "elevation": 3,
                "movement_type": "MOVEMENT_TYPE_LOOK_AROUND", "movement_range_x": 0, "movement_range_y": 0,
                "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
                "script": "EventScript_CutTree", "flag": f"FLAG_TEMP_{0x11 + i:X}"})
        mj.write_text(json.dumps(out, indent=2) + "\n")
        if not (d / "scripts.inc").exists():
            (d / "scripts.inc").write_text(f"{map_name[c]}_MapScripts::\n\t.byte 0\n")

    field_moves_c(cr, builders, chosen, map_id, map_name)
    write_crystal_index(crystal_index, made)

    # 7. map groups and script includes
    # Our groups and maps go back where they were in each list, so a re-run does not
    # shuffle the file (or renumber map groups added after the first import).
    ours_maps = {n for g in ours_groups for n in em_groups[g]}

    def splice(old, mine, new):
        """`old` with its `mine` entries replaced, at the first one's place, by `new`."""
        kept = [e for e in old if e not in mine]
        at = next((i for i, e in enumerate(old) if e in mine), len(old))
        at = sum(1 for e in old[:at] if e not in mine)
        return kept[:at] + new + kept[at:]

    new_groups, all_names, conn_names = {}, [], []
    for gname in dict.fromkeys(m["group"] for m in chosen):
        key = f"gMapGroup_{PREFIX}{gname}"
        members = [m for m in chosen if m["group"] == gname]
        new_groups[key] = [map_name[m["const"]] for m in members]
        all_names += new_groups[key]
        conn_names += [map_name[m["const"]] for m in members if cr.connections.get(m["const"], {}).get("list")
                       and any(t in chosen_consts for _, t, _ in cr.connections[m["const"]]["list"])]
    rebuilt = {}
    for k in splice([k for k in em_groups if k not in ("group_order", "connections_include_order")],
                    ours_groups, list(new_groups)):
        rebuilt[k] = new_groups[k] if k in new_groups else em_groups[k]
    rebuilt = {"group_order": splice(em_groups["group_order"], ours_groups, list(new_groups)), **rebuilt,
               "connections_include_order": splice(em_groups["connections_include_order"], ours_maps, conn_names)}
    groups_path.write_text(json.dumps(rebuilt, indent=2) + "\n")
    includes = "\n".join(f'\t.include "data/maps/{n}/scripts.inc"' for n in all_names)
    replace_block(REPO / "data/event_scripts.s", includes, comment="@")
    MANIFEST.write_text(json.dumps({"layouts": sorted(set(layout_of.values())), "maps": sorted(all_names),
                                    "mapsecs": mapsecs},
                                   indent=2) + "\n")

    print(f"maps: {len(chosen)}  layouts: {len(new_layouts)}  tilesets: {len(made)} "
          f"({len(builders)} primaries)")
    for b in builders.values():
        print(f"  {b.sym}: {len(b.metatiles)} metatiles, {len(b.variants)} variants")
    print(f"warps looped back (destination not imported): {dropped_warps}; connections dropped: {dropped_conns}")
    print(f"ledges: {ledges} wall tiles given a jump behaviour")
    for hop in unconverted_hops:
        print(f"  hop tile left as plain floor (nothing to jump over): {hop}")
    if missing_music:
        print(f"no converted song for {sorted(missing_music)}; using placeholders")
    renamed = sorted(v for k, v in map_name.items() if v != cr.maps[k]["name"])
    print(f"renamed to avoid clashes: {renamed}")


    import retile_johto  # noqa: E402  (reads the files written above)
    drawn = sorted(n for n in retile_johto.johto_layouts() if (RETILE / f"{n}.txt").exists())
    if drawn:
        retile_johto.build(drawn, drawn)


if __name__ == "__main__":
    main()
