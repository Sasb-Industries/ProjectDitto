#!/usr/bin/env python3
"""Import Kanto mainland and Sevii Islands maps and tilesets from a pret/pokefirered checkout.

Usage:
    python3 tools/ditto/import_frlg.py /path/to/pokefirered

What it brings over: layouts (tile grids), tilesets, map headers, warps and
map-to-map connections. What it leaves behind: NPCs, signs, triggers and
scripts, because FireRed scripts use flags, specials and text that do not
exist in this engine. Every imported map gets an empty scripts.inc.

Tileset trick: FireRed splits its 1024 tiles/metatiles 640 primary + 384
secondary and its 13 palettes 7 + 6. Emerald splits 512 + 512 and 6 + 7. The
totals match, so each imported secondary tileset is built as "the primary's
overflow (128 tiles, 128 metatiles, palette 6) followed by the FireRed
secondary". Every tile, metatile and palette index then stays identical and
map.bin files can be copied unchanged.

Safe to re-run: generated sections are replaced, not duplicated. Hand-made changes
to imported layouts and warps live in tools/ditto/map_overrides.py and are
re-applied on every run.
"""
import json
import re
import shutil
import struct
import sys
from pathlib import Path

from PIL import Image

import map_overrides  # hand-made changes re-applied on every run (tools/ditto/map_overrides.py)

REPO = Path(__file__).resolve().parents[2]
PREFIX = "Kanto"
BEGIN = "// BEGIN ditto:import_frlg (generated, do not edit by hand)"
END = "// END ditto:import_frlg"

FR_PRIMARY, EM_PRIMARY = 640, 512
OVERFLOW = FR_PRIMARY - EM_PRIMARY  # 128

# Map groups that are entirely Kanto mainland interiors.
INDOOR_GROUPS = [
    "IndoorPallet", "IndoorViridian", "IndoorPewter", "IndoorCerulean", "IndoorLavender",
    "IndoorVermilion", "IndoorCeladon", "IndoorFuchsia", "IndoorCinnabar", "IndoorIndigoPlateau",
    "IndoorSaffron", "IndoorRoute2", "IndoorRoute4", "IndoorRoute5", "IndoorRoute6", "IndoorRoute7",
    "IndoorRoute8", "IndoorRoute10", "IndoorRoute11", "IndoorRoute12", "IndoorRoute15",
    "IndoorRoute16", "IndoorRoute18", "IndoorRoute19", "IndoorRoute22", "IndoorRoute23",
    "IndoorRoute25",
]
# Mixed groups: keep only maps whose region-map section is on the mainland.
MIXED_GROUPS = ["TownsAndRoutes", "Dungeons"]
KANTO_MAPSECS = {
    "MAPSEC_PALLET_TOWN", "MAPSEC_VIRIDIAN_CITY", "MAPSEC_PEWTER_CITY", "MAPSEC_CERULEAN_CITY",
    "MAPSEC_LAVENDER_TOWN", "MAPSEC_VERMILION_CITY", "MAPSEC_CELADON_CITY", "MAPSEC_FUCHSIA_CITY",
    "MAPSEC_CINNABAR_ISLAND", "MAPSEC_INDIGO_PLATEAU", "MAPSEC_SAFFRON_CITY",
    *(f"MAPSEC_ROUTE_{n}" for n in range(1, 26)),
    "MAPSEC_VIRIDIAN_FOREST", "MAPSEC_MT_MOON", "MAPSEC_S_S_ANNE", "MAPSEC_UNDERGROUND_PATH",
    "MAPSEC_UNDERGROUND_PATH_2", "MAPSEC_DIGLETTS_CAVE", "MAPSEC_KANTO_VICTORY_ROAD",
    "MAPSEC_ROCKET_HIDEOUT", "MAPSEC_SILPH_CO", "MAPSEC_POKEMON_MANSION",
    "MAPSEC_KANTO_SAFARI_ZONE", "MAPSEC_CERULEAN_CAVE", "MAPSEC_POKEMON_LEAGUE",
    "MAPSEC_ROCK_TUNNEL", "MAPSEC_SEAFOAM_ISLANDS", "MAPSEC_POKEMON_TOWER", "MAPSEC_POWER_PLANT",
}

# The Sevii Islands: every other FireRed map outside the link rooms and the unused
# prototype islands. Their map groups (gMapGroup_Sevii*) and layouts go after everything
# that already exists, so no existing group number or layout id moves.
SEVII_PREFIX = "Sevii"
SEVII_GROUPS = [
    "TownsAndRoutes", "Dungeons", "SpecialArea", "IndoorOneIsland", "IndoorTwoIsland",
    "IndoorThreeIsland", "IndoorFourIsland", "IndoorFiveIsland", "IndoorSixIsland",
    "IndoorSevenIsland", "IndoorThreeIslandRoute", "IndoorFiveIslandRoute",
    "IndoorTwoIslandRoute", "IndoorSixIslandRoute", "IndoorSevenIslandRoute",
]

# FireRed metatile behaviours with no same-named Emerald behaviour.
BEHAVIOR_OVERRIDES = {
    "MB_RUNNING_DISALLOWED": "MB_NO_RUNNING",
    "MB_FAST_WATER": "MB_OCEAN_WATER",
    "MB_DEEP_WATER": "MB_DEEP_WATER",
    "MB_UNDERWATER_BLOCKED_ABOVE": "MB_NORMAL",
    "MB_UNUSED_WATER": "MB_OCEAN_WATER",
    "MB_CYCLING_ROAD_WATER": "MB_OCEAN_WATER",
    "MB_STRENGTH_BUTTON": "MB_NORMAL",
    "MB_SAND": "MB_SAND",
    "MB_SEMI_DEEP_WATER": "MB_OCEAN_WATER",
    "MB_ROCK_STAIRS": "MB_NORMAL",
    "MB_SAND_CAVE": "MB_SAND",
    "MB_WARP_DOOR": "MB_ANIMATED_DOOR",
    "MB_POKEMON_CENTER_ESCALATOR": "MB_NORMAL",
    "MB_UP_RIGHT_STAIR_WARP": "MB_EAST_ARROW_WARP",
    "MB_UP_LEFT_STAIR_WARP": "MB_WEST_ARROW_WARP",
    "MB_DOWN_RIGHT_STAIR_WARP": "MB_EAST_ARROW_WARP",
    "MB_DOWN_LEFT_STAIR_WARP": "MB_WEST_ARROW_WARP",
    "MB_UNION_ROOM_WARP": "MB_NORMAL",
    "MB_CYCLING_ROAD_PULL_DOWN": "MB_NORMAL",
    "MB_CYCLING_ROAD_PULL_DOWN_GRASS": "MB_TALL_GRASS",
    # Step-on warps: cave mouths and holes become plain step-on warps. Warp pads (Saffron
    # Gym, Silph Co.) become Emerald's teleport tile: arriving on a non-animated door makes
    # the player step off it southwards, which on a pad walks them into the wall below.
    "MB_CAVE_DOOR": "MB_NON_ANIMATED_DOOR",
    "MB_REGULAR_WARP": "MB_AQUA_HIDEOUT_WARP",
    "MB_FALL_WARP": "MB_NON_ANIMATED_DOOR",
    # Spinner tiles (Rocket Hideout, Viridian Gym): same names in our engine (src/field_player_avatar.c).
    **{f"MB_SPIN_{d}": f"MB_SPIN_{d}" for d in ("LEFT", "RIGHT", "UP", "DOWN")},
    "MB_STOP_SPINNING": "MB_STOP_SPINNING",
    "MB_TRAINER_TOWER_MONITOR": "MB_TRAINER_TOWER_MONITOR",  # shows the climb's time
    # "Press A to read a description" furniture: no behaviour until scripts are ported.
    **{name: "MB_NORMAL" for name in (
        "MB_WINDOW", "MB_DRESSER", "MB_KITCHEN", "MB_CABINET", "MB_COMPUTER", "MB_CUP", "MB_PORTHOLE",
        "MB_SIGNPOST", "MB_FOOD", "MB_PAINTING", "MB_POKEMART_SIGN", "MB_POKEMON_CENTER_SIGN",
        "MB_NEATLY_LINED_UP_TOOLS", "MB_BURGLARY", "MB_TELEPHONE", "MB_POKEMART_SHELF",
        "MB_INDIGO_PLATEAU_SIGN_1", "MB_INDIGO_PLATEAU_SIGN_2", "MB_BLINKING_LIGHTS",
        "MB_POWER_PLANT_MACHINE", "MB_ADVERTISING_POSTER", "MB_BATTLE_RECORDS",
        "MB_CABLE_CLUB_WIRELESS_MONITOR", "MB_FOOD_SMELLS_TASTY", "MB_TRASH_BIN", "MB_BLUEPRINTS",
    )},
}
BATTLE_SCENES = {"MAP_BATTLE_SCENE_NORMAL", "MAP_BATTLE_SCENE_GYM"}
WEATHER = {"WEATHER_FOG_HORIZONTAL": "WEATHER_FOG_HORIZONTAL"}

# Hand-made changes to imported maps. The import overwrites map.bin files and
# connections, so these are re-applied on every run instead of being lost.
# Keys are this repo's layout and map ids (after any renaming).
#
# Hoenn-Kanto sea link (docs/ditto/route.md): a gap in Route 21's west rock
# line at (1-2, 32-33) lets the player surf west onto Route21_TidalIsle, a
# hand-made map outside the Kanto groups that holds the Tidal Hollow cave mouth.
WATER_ROUTE21 = 0x12B | (1 << 12)  # Kanto sea water, no collision, elevation 1
# Layouts no imported map points at, but a script switches to with setmaplayoutindex.
EXTRA_LAYOUTS = (
    "LAYOUT_SEAFOAM_ISLANDS_B3F_CURRENT_STOPPED",  # the fast current stopped (boulders in both holes)
    "LAYOUT_SEAFOAM_ISLANDS_B4F_CURRENT_STOPPED",
    # Trainer Tower's floors for the Double and Knockout challenges (src/ditto_trainer_tower.c).
    *(f"LAYOUT_TRAINER_TOWER_{n}F_{kind}" for n in range(1, 9) for kind in ("DOUBLES", "KNOCKOUT")),
)

TILE_PATCHES = {  # layout id -> [((x, y), raw map.bin value)]
    "LAYOUT_ROUTE21_NORTH": [((x, y), WATER_ROUTE21) for y in (32, 33) for x in (1, 2)],
}
HAND_MAPS = ("SevenIsland_BirthSea",)  # tools/ditto/make_birth_sea.py
EXTRA_CONNECTIONS = {  # map id -> connections appended to the imported ones
    "MAP_ROUTE21_NORTH": [{"map": "MAP_ROUTE21_TIDAL_ISLE", "offset": 22, "direction": "left"}],
    "MAP_SEVEN_ISLAND_TRAINER_TOWER": [{"map": "MAP_SEVEN_ISLAND_BIRTH_SEA", "offset": 0, "direction": "right"}],
}


def apply_tile_patches(path, width, patches):
    data = bytearray(path.read_bytes())
    for (x, y), value in patches:
        struct.pack_into("<H", data, (y * width + x) * 2, value)
    path.write_bytes(bytes(data))


def snake(name):
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).lower()


def const_case(name):
    s = re.sub(r"(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z][a-z])|(?<=[A-Z0-9])(?=[A-Z][a-z])", "_", name)
    return s.upper()


def replace_block(path, body, comment="//"):
    begin, end = BEGIN.replace("//", comment, 1), END.replace("//", comment, 1)
    text = path.read_text()
    block = f"{begin}\n{body.rstrip()}\n{end}\n"
    if begin in text:
        text = re.sub(re.escape(begin) + r".*?" + re.escape(end) + r"\n", lambda _: block, text, flags=re.S)
    else:
        text = text.rstrip("\n") + "\n\n" + block
    path.write_text(text)


# ---------------------------------------------------------------- behaviours

def load_behaviors(frlg):
    fr = {}
    for name, val in re.findall(r"^#define\s+(MB_\w+)\s+(0x[0-9A-Fa-f]+|\d+)\s*$",
                                (frlg / "include/constants/metatile_behaviors.h").read_text(), re.M):
        fr[int(val, 0)] = name
    body = re.search(r"enum\s*\{(.*?)\};", (REPO / "include/constants/metatile_behaviors.h").read_text(), re.S).group(1)
    body = re.sub(r"//.*", "", body)
    em, i = {}, 0
    for entry in body.split(","):
        entry = entry.strip()
        if not entry:
            continue
        if "=" in entry:
            entry, v = (p.strip() for p in entry.split("="))
            i = int(v, 0)
        em[entry] = i
        i += 1
    return fr, em


class BehaviorMap:
    def __init__(self, frlg):
        self.fr, self.em = load_behaviors(frlg)
        self.unmapped = {}

    def convert(self, value):
        name = self.fr.get(value)
        if name is None:
            self.unmapped[f"0x{value:02X}"] = self.unmapped.get(f"0x{value:02X}", 0) + 1
            return 0
        target = BEHAVIOR_OVERRIDES.get(name, name)
        if target not in self.em:
            self.unmapped[name] = self.unmapped.get(name, 0) + 1
            return 0
        return self.em[target]


# ------------------------------------------------------------------ tilesets

class Source:
    """Where one FireRed tileset keeps its parts. Some tilesets borrow another's
    tiles and palettes (Silph Co. uses the Condominiums graphics), so each part
    is located separately."""

    def __init__(self, tiles, palettes, metatiles, attributes):
        self.tiles, self.palettes, self.metatiles, self.attributes = tiles, palettes, metatiles, attributes
        self.name = metatiles.parent.name


def parse_tilesets(frlg):
    """Return {gTileset_X: Source}."""
    headers = (frlg / "src/data/tilesets/headers.h").read_text()
    # The General tileset's graphics are declared in graphics.c, the rest in graphics.h.
    text = "".join((frlg / f).read_text() for f in (
        "src/data/tilesets/graphics.h", "src/graphics.c", "src/data/tilesets/metatiles.h"))
    first_path = {}
    for sym, path in re.findall(r"(g\w+)\[\](?:\[16\])?\s*=\s*\{?\s*INC\w+\(\"([^\"]+)\"", text):
        first_path[sym] = frlg / path
    out = {}
    for name, body in re.findall(r"const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};", headers, re.S):
        field = lambda f: re.search(rf"\.{f} = (\w+)", body).group(1)
        try:
            out[name] = Source(
                tiles=first_path[field("tiles")].parent / "tiles.png",
                palettes=first_path[field("palettes")].parent,
                metatiles=first_path[field("metatiles")],
                attributes=first_path[field("metatileAttributes")],
            )
        except KeyError:
            continue
    return out


def read_tiles(path):
    img = Image.open(path)
    if img.mode != "P":
        raise SystemExit(f"{path}: expected an indexed PNG")
    if img.width != 128:
        raise SystemExit(f"{path}: expected width 128, got {img.width}")
    return img


def save_tiles(rows, palette, path):
    """rows: list of (image, top, bottom) strips stacked vertically."""
    height = sum(b - t for _, t, b in rows)
    out = Image.new("P", (128, max(height, 8)), 0)
    out.putpalette(palette)
    y = 0
    for img, top, bottom in rows:
        avail = min(bottom, img.height)
        if avail > top:
            out.paste(img.crop((0, top, 128, avail)), (0, y))
        y += bottom - top
    out.save(path, bits=4)


FR_ENCOUNTER_NONE, FR_ENCOUNTER_LAND = 0, 1


def convert_attrs(data, bmap):
    """FireRed marks wild-encounter tiles with a separate 'encounter type' attribute
    (bits 24-26); Emerald decides from the behaviour alone. FireRed cave, tower and
    mansion floors are plain MB_NORMAL tiles with encounter type LAND, so they become
    Emerald's MB_CAVE (encounters, and the battle background still follows the map
    type: cave underground, building indoors). The few MB_CAVE tiles FireRed marks as
    encounter-free become MB_NORMAL."""
    out = bytearray()
    for (v,) in struct.iter_unpack("<I", data[: len(data) // 4 * 4]):
        behavior = bmap.convert(v & 0x1FF)
        fr_name, encounter = bmap.fr.get(v & 0x1FF), (v >> 24) & 0x7
        if fr_name == "MB_NORMAL" and encounter == FR_ENCOUNTER_LAND:
            behavior = bmap.em["MB_CAVE"]
        elif fr_name == "MB_CAVE" and encounter == FR_ENCOUNTER_NONE:
            behavior = bmap.em["MB_NORMAL"]
        layer = (v >> 29) & 0x3
        out += struct.pack("<H", behavior | (layer << 12))
    return bytes(out)


def pad(data, size):
    return data[:size] + b"\0" * (size - len(data[:size]))


def write_palettes(dst, src, slot6_from=None):
    (dst / "palettes").mkdir(parents=True, exist_ok=True)
    for i in range(16):
        source = src
        if i == 6 and slot6_from is not None:
            source = slot6_from
        shutil.copyfile(source.palettes / f"{i:02d}.pal", dst / "palettes" / f"{i:02d}.pal")


def new_tileset_name(old):
    return "gTileset_" + PREFIX + old[len("gTileset_"):]


# ------------------------------------------------------------ tile animations

def import_anims(frlg, made):
    """Port FireRed's tileset animations (src/tileset_anims.c) to the Kanto tilesets.

    Parses FireRed's C source: frame lists, which VRAM tile each queue call writes
    (and how many tiles), the divisor/phase each is scheduled with, and each counter
    max. VRAM tile indices need no translation: a Kanto secondary starts with the
    primary's 128 overflow tiles, so tile n of FireRed's 1024 is tile n here too.
    Copies the frame PNGs next to the owning tileset (data/tilesets/*/kanto_*/anim/)
    and writes src/data/tilesets/kanto_anims.h plus prototypes in include/tileset_anims.h.
    Returns {Kanto tileset symbol suffix: init function name}."""
    src = (frlg / "src/tileset_anims.c").read_text()
    headers = (frlg / "src/data/tilesets/headers.h").read_text()
    dirs = {sym: d for sym, d, _ in made}
    frames = {}   # frame variable -> FireRed repo path of the 4bpp (png beside it)
    for var, path in re.findall(r"static const u16 (\w+)\[\] = INCBIN_U16\(\"([^\"]+)\"\);", src):
        frames[var] = path
    arrays = {n: re.findall(r"\w+", b) for n, b in
              re.findall(r"static const u16 \*const (\w+)\[\] = \{(.*?)\};", src, re.S)}
    queues = {}
    for name, body in re.findall(r"static void (QueueAnimTiles_\w+)\(u16 timer\)\n\{(.*?)\n\}", src, re.S):
        arr, tile, size = re.search(
            r"AppendTilesetAnimToBuffer\((\w+)\[.*?TILE_OFFSET_4BPP\((\d+)\)\), (\d+) \* TILE_SIZE_4BPP", body, re.S).groups()
        queues[name] = (arr, int(tile), int(size))
    scheds = {}
    for name, body in re.findall(r"static void (TilesetAnim_\w+)\(u16 timer\)\n\{(.*?)\n\}", src, re.S):
        scheds[name] = [(int(m), int(p), q, int(d)) for m, p, q, d in re.findall(
            r"if \(timer % (\d+) == (\d+)\)\s+(QueueAnimTiles_\w+)\(timer / (\d+)\)", body)]
    inits = {}
    for name, body in re.findall(r"void (InitTilesetAnim_\w+)\(void\)\n\{(.*?)\n\}", src, re.S):
        kind, mx, cb = re.search(r"s(Primary|Secondary)TilesetAnimCounterMax = (\d+);.*?= (TilesetAnim_\w+);", body, re.S).groups()[0:1] + re.search(
            r"CounterMax = (\d+);\s+s\w+Callback = (TilesetAnim_\w+);", body).groups()
        inits[name] = (kind, int(mx), cb)

    def kanto(n):  # the prefix keeps our statics clear of Emerald's
        return re.sub(r"^(sTilesetAnims_|QueueAnimTiles_|TilesetAnim_|InitTilesetAnim_)", r"\1Kanto", n)

    out = ["// Generated by tools/ditto/import_frlg.py. Do not edit by hand.",
           "// FireRed's tile animations, same frames, VRAM tiles and timing (see import_anims).", ""]
    protos, callbacks = [], {}
    for tname, init in re.findall(r"const struct Tileset (gTileset_\w+) =\s*\{[^}]*?\.callback = (InitTilesetAnim_\w+),", headers):
        ours = new_tileset_name(tname)[len("gTileset_"):]
        if ours not in dirs:
            continue  # e.g. Mt. Ember (Sevii) is not imported yet
        kind, mx, cb = inits[init]
        anim_dir = dirs[ours] / "anim"
        done = set()
        for (_, _, q, _) in scheds[cb]:
            arr, tile, size = queues[q]
            seq = arrays[arr]
            for var in dict.fromkeys(seq):
                if var in done:
                    continue
                done.add(var)
                png = frlg / frames[var].replace(".4bpp", ".png")
                rel = Path(png.parent.name) / png.name
                (REPO / anim_dir / rel).parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(png, REPO / anim_dir / rel)
                out.append(f'static const u16 {kanto(var)}[] = INCBIN_U16("{anim_dir / rel.with_suffix(".4bpp")}");')
            out.append(f"static const u16 *const {kanto(arr)}[] = {{\n"
                       + ",\n".join(f"    {kanto(v)}" for v in seq) + "\n};\n")
            out.append(f"static void {kanto(q)}(u16 timer)\n{{\n"
                       f"    AppendTilesetAnimToBuffer({kanto(arr)}[timer % ARRAY_COUNT({kanto(arr)})], "
                       f"(u16 *)(BG_VRAM + TILE_OFFSET_4BPP({tile})), {size} * TILE_SIZE_4BPP);\n}}\n")
        calls = "\n".join(f"    if (timer % {m} == {p})\n        {kanto(q)}(timer / {d});" for m, p, q, d in scheds[cb])
        out.append(f"static void {kanto(cb)}(u16 timer)\n{{\n{calls}\n}}\n")
        out.append(f"void {kanto(init)}(void)\n{{\n    s{kind}TilesetAnimCounter = 0;\n"
                   f"    s{kind}TilesetAnimCounterMax = {mx};\n    s{kind}TilesetAnimCallback = {kanto(cb)};\n}}\n")
        protos.append(f"void {kanto(init)}(void);")
        callbacks[ours] = kanto(init)
    (REPO / "src/data/tilesets/kanto_anims.h").write_text("\n".join(out))
    replace_block(REPO / "include/tileset_anims.h", "\n".join(protos))
    return callbacks


def variant_suffix(primary):
    return "_" + primary[len("gTileset_"):]


def import_tilesets(frlg, pairs, bmap, main_pairs):
    """pairs: every (primary, secondary) in use; main_pairs: those the mainland uses. A
    secondary used with a second primary (one Sevii house) is built again as a variant
    named <secondary>_<primary>, so the mainland's tileset is unchanged. Returns the
    number of tilesets and {(primary, secondary): our secondary symbol}."""
    dirs = parse_tilesets(frlg)
    made = []  # (symbol suffix, repo-relative dir, is_secondary)
    primaries = sorted({p for p, _ in pairs})
    secondary_primary, names = {}, {}
    for p, sec in sorted(pairs, key=lambda x: (x not in main_pairs, x)):
        name = new_tileset_name(sec)
        if secondary_primary.setdefault(name, (sec, p)) != (sec, p):
            name += variant_suffix(p)
            secondary_primary[name] = (sec, p)
        names[(p, sec)] = name

    for p in primaries:
        src = dirs[p]
        dst = REPO / "data/tilesets/primary" / f"kanto_{src.name}"
        dst.mkdir(parents=True, exist_ok=True)
        img = read_tiles(src.tiles)
        save_tiles([(img, 0, EM_PRIMARY // 16 * 8)], img.getpalette(), dst / "tiles.png")
        (dst / "metatiles.bin").write_bytes(src.metatiles.read_bytes()[: EM_PRIMARY * 16])
        attrs = convert_attrs(src.attributes.read_bytes(), bmap)
        (dst / "metatile_attributes.bin").write_bytes(attrs[: EM_PRIMARY * 2])
        write_palettes(dst, src)
        made.append((new_tileset_name(p)[len("gTileset_"):], dst.relative_to(REPO), False))

    for name, (s, p) in sorted(secondary_primary.items(), key=lambda kv: (kv[1], kv[0])):
        src, psrc = dirs[s], dirs[p]
        variant = name != new_tileset_name(s)
        folder = f"kanto_{src.name}" + (variant_suffix(p).lower() if variant else "")
        dst = REPO / "data/tilesets/secondary" / folder
        dst.mkdir(parents=True, exist_ok=True)
        pimg, simg = read_tiles(psrc.tiles), read_tiles(src.tiles)
        top = EM_PRIMARY // 16 * 8
        save_tiles([(pimg, top, top + OVERFLOW // 16 * 8), (simg, 0, simg.height)],
                   simg.getpalette(), dst / "tiles.png")
        pmeta = psrc.metatiles.read_bytes()[EM_PRIMARY * 16:]
        (dst / "metatiles.bin").write_bytes(pad(pmeta, OVERFLOW * 16) + src.metatiles.read_bytes())
        pattr = convert_attrs(psrc.attributes.read_bytes(), bmap)[EM_PRIMARY * 2:]
        sattr = convert_attrs(src.attributes.read_bytes(), bmap)
        (dst / "metatile_attributes.bin").write_bytes(pad(pattr, OVERFLOW * 2) + sattr)
        write_palettes(dst, src, slot6_from=psrc)
        made.append((name[len("gTileset_"):], dst.relative_to(REPO), True))

    callbacks = import_anims(frlg, made)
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
    return len(made), names


# ---------------------------------------------------------------------- maps

def is_our_group(group):
    return group.startswith(("gMapGroup_" + PREFIX, "gMapGroup_" + SEVII_PREFIX))


def sevii_names(chosen):
    """The FireRed names of the Sevii maps in choose_maps' `chosen`."""
    return {n for g, names in chosen.items() if g.startswith(SEVII_PREFIX + ":") for n in names}


def choose_maps(frlg, fr_groups=None):
    """The FireRed maps imported (Kanto mainland, then the Sevii Islands), and their names here.

    Mainland maps come first in every dict, so tools that walk them in order treat the
    mainland exactly as they did before Sevii existed. Sevii groups are keyed
    "Sevii:<FireRed group>" in chosen (is_sevii_name tells which maps are Sevii).

    Returns (chosen, fr_maps, map_name, map_id): chosen is {FireRed group: [map folder
    names]}, fr_maps {FireRed map id: FireRed map.json}, and map_name / map_id give each
    FireRed map id's folder name and map id in this repo (a map whose name Emerald
    already uses gets the "Kanto_" prefix). Other Kanto tools use this so that every
    tool names maps the same way."""
    if fr_groups is None:
        fr_groups = json.loads((frlg / "data/maps/map_groups.json").read_text())
    chosen = {}  # group -> [map dir names]
    fr_maps = {}
    for group in MIXED_GROUPS + INDOOR_GROUPS:
        for name in fr_groups["gMapGroup_" + group]:
            m = json.loads((frlg / "data/maps" / name / "map.json").read_text())
            if group in MIXED_GROUPS and m["region_map_section"] not in KANTO_MAPSECS:
                continue
            chosen.setdefault(group, []).append(name)
            fr_maps[m["id"]] = m
    mainland_names = {n for names in chosen.values() for n in names}
    for group in SEVII_GROUPS:
        for name in fr_groups["gMapGroup_" + group]:
            if name in mainland_names or name.startswith("Prototype_"):
                continue
            m = json.loads((frlg / "data/maps" / name / "map.json").read_text())
            chosen.setdefault(f"{SEVII_PREFIX}:{group}", []).append(name)
            fr_maps[m["id"]] = m

    # names, avoiding collisions with what Emerald already has
    em_groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
    ours_groups = {g for g in em_groups["group_order"] if is_our_group(g)}
    em_map_names = {n for g in em_groups["group_order"] if g not in ours_groups for n in em_groups[g]}
    map_name, map_id = {}, {}
    for mid, m in fr_maps.items():
        if m["name"] in em_map_names:
            map_name[mid] = f"{PREFIX}_{m['name']}"
            map_id[mid] = "MAP_" + PREFIX.upper() + "_" + mid[len("MAP_"):]
        else:
            map_name[mid], map_id[mid] = m["name"], mid
    return chosen, fr_maps, map_name, map_id


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    frlg = Path(sys.argv[1]).resolve()
    bmap = BehaviorMap(frlg)

    fr_groups = json.loads((frlg / "data/maps/map_groups.json").read_text())
    fr_layouts = {l["id"]: l for l in json.loads((frlg / "data/layouts/layouts.json").read_text())["layouts"] if l}

    chosen, fr_maps, map_name, map_id = choose_maps(frlg, fr_groups)
    em_groups_path = REPO / "data/maps/map_groups.json"
    em_groups = json.loads(em_groups_path.read_text())
    em_layouts_path = REPO / "data/layouts/layouts.json"
    em_layouts = json.loads(em_layouts_path.read_text())
    ours_groups = {g for g in em_groups["group_order"] if is_our_group(g)}
    sevii_frnames = sevii_names(chosen)
    sevii_layout_names = {m["layout"] for m in fr_maps.values() if m["name"] in sevii_frnames}
    sevii_layout_names -= {m["layout"] for m in fr_maps.values() if m["name"] not in sevii_frnames}
    ours_layout_ids = set(json.loads(MANIFEST.read_text())["layouts"]) if MANIFEST.exists() else set()
    em_layout_ids = {l["id"] for l in em_layouts["layouts"] if l["id"] not in ours_layout_ids}
    em_layout_dirs = {Path(l["blockdata_filepath"]).parent.name for l in em_layouts["layouts"]
                      if l["id"] not in ours_layout_ids}

    used_layouts = {m["layout"] for m in fr_maps.values()} | set(EXTRA_LAYOUTS)
    layout_id, layout_dir = {}, {}
    for lid in used_layouts:
        l = fr_layouts[lid]
        d = Path(l["blockdata_filepath"]).parent.name
        clash = lid in em_layout_ids or d in em_layout_dirs
        layout_id[lid] = "LAYOUT_" + PREFIX.upper() + "_" + lid[len("LAYOUT_"):] if clash else lid
        layout_dir[lid] = f"{PREFIX}_{d}" if clash else d

    # 3. tilesets
    pairs = {(fr_layouts[l]["primary_tileset"], fr_layouts[l]["secondary_tileset"]) for l in used_layouts}
    main_pairs = {(fr_layouts[m["layout"]]["primary_tileset"], fr_layouts[m["layout"]]["secondary_tileset"])
                  for m in fr_maps.values() if m["name"] not in sevii_names(chosen)}
    n_tilesets, secondary_name = import_tilesets(frlg, pairs, bmap, main_pairs)

    # 4. layouts
    new_layouts = []
    for lid in sorted(used_layouts):
        l = fr_layouts[lid]
        dst = REPO / "data/layouts" / layout_dir[lid]
        dst.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(frlg / l["blockdata_filepath"], dst / "map.bin")
        if layout_dir[lid] in map_overrides.LAYOUT_PATCHES:
            raw = (dst / "map.bin").read_bytes()
            cells = map_overrides.patch_layout(layout_dir[lid], list(struct.unpack(f"<{len(raw) // 2}H", raw)), l["width"])
            (dst / "map.bin").write_bytes(struct.pack(f"<{len(cells)}H", *cells))
        apply_tile_patches(dst / "map.bin", l["width"], TILE_PATCHES.get(layout_id[lid], []))
        bw, bh = l.get("border_width", 2), l.get("border_height", 2)
        border = list(struct.unpack(f"<{bw * bh}H", (frlg / l["border_filepath"]).read_bytes()[: bw * bh * 2]))
        cells = [border[(y % bh) * bw + (x % bw)] for y in range(2) for x in range(2)]
        (dst / "border.bin").write_bytes(struct.pack("<4H", *cells))
        new_layouts.append({
            "id": layout_id[lid], "name": f"{layout_dir[lid]}_Layout",
            "width": l["width"], "height": l["height"],
            "primary_tileset": new_tileset_name(l["primary_tileset"]),
            "secondary_tileset": secondary_name[(l["primary_tileset"], l["secondary_tileset"])],
            "border_filepath": f"data/layouts/{layout_dir[lid]}/border.bin",
            "blockdata_filepath": f"data/layouts/{layout_dir[lid]}/map.bin",
        })
    # Put our layouts back where they were, so a re-run does not reorder the file. Layout
    # ids are their positions (and are saved), so the Sevii layouts keep a block of their
    # own at the end rather than joining the mainland's.
    sevii_ids = {layout_id[l] for l in sevii_layout_names}

    def place(old, mine, new):
        kept = [l for l in old if l["id"] not in mine]
        at = next((i for i, l in enumerate(old) if l["id"] in mine), len(old))
        at = sum(1 for l in old[:at] if l["id"] not in mine)
        return kept[:at] + new + kept[at:]

    main_new = [l for l in new_layouts if l["id"] not in sevii_ids]
    sevii_new = [l for l in new_layouts if l["id"] in sevii_ids]
    layouts = place(em_layouts["layouts"], ours_layout_ids - sevii_ids, main_new)
    em_layouts["layouts"] = place(layouts, sevii_ids, sevii_new)
    # Layout ids are saved: layouts added after the rest go at the end, so none moves.
    late = [l for l in em_layouts["layouts"] if re.match(r"LAYOUT_TRAINER_TOWER_\dF_", l["id"])]
    em_layouts["layouts"] = [l for l in em_layouts["layouts"] if l not in late] + late
    em_layouts_path.write_text(json.dumps(em_layouts, indent=2) + "\n")

    # 5. maps
    songs = (REPO / "include/constants/songs.h").read_text()
    dropped_warps = dropped_conns = 0
    for mid, m in fr_maps.items():
        music = "MUS_RG_" + m["music"][len("MUS_"):]
        if not re.search(rf"\b{music}\b", songs):
            music = "MUS_NONE" if m["music"] == "MUS_NONE" else "MUS_RG_PALLET"
        conns = []
        for c in m.get("connections") or []:
            if c["map"] in fr_maps:
                conns.append({"map": map_id[c["map"]], "offset": c["offset"], "direction": c["direction"]})
            else:
                dropped_conns += 1
        conns += EXTRA_CONNECTIONS.get(map_id[mid], [])
        warps = []
        for i, w in enumerate(m["warp_events"]):
            w = dict(w)
            if w["dest_map"] in fr_maps:
                w["dest_map"] = map_id[w["dest_map"]]
            else:  # leads to a map we did not import: loop back onto itself so warp ids stay stable
                w["dest_map"], w["dest_warp_id"] = map_id[mid], str(i)
                dropped_warps += 1
            warps.append(w)
        map_overrides.patch_warps(map_name[mid], warps)
        out = {
            "id": map_id[mid], "name": map_name[mid], "layout": layout_id[m["layout"]],
            "music": music, "region_map_section": m["region_map_section"],
            "requires_flash": m["requires_flash"],
            "weather": map_overrides.MAP_WEATHER.get(map_name[mid], m["weather"]), "map_type": m["map_type"],
            "allow_cycling": m["allow_cycling"], "allow_escaping": m["allow_escaping"],
            "allow_running": m["allow_running"], "show_map_name": m["show_map_name"],
            "battle_scene": m["battle_scene"] if m["battle_scene"] in BATTLE_SCENES else "MAP_BATTLE_SCENE_NORMAL",
            "connections": conns or None,
            "object_events": [], "warp_events": warps, "coord_events": [], "bg_events": [],
        }
        dst = REPO / "data/maps" / map_name[mid]
        dst.mkdir(parents=True, exist_ok=True)
        map_json = dst / "map.json"
        if map_json.exists():
            old = json.loads(map_json.read_text())
            # keep anything added by hand since the last import
            for key in ("object_events", "coord_events", "bg_events"):
                out[key] = old.get(key, [])
        map_json.write_text(json.dumps(out, indent=2) + "\n")
        scripts = dst / "scripts.inc"
        if not scripts.exists():
            scripts.write_text(f"{map_name[mid]}_MapScripts::\n\t.byte 0\n")

    # 6. map groups and script includes. Our entries go back where they were, so that a
    # re-run never renumbers map groups or reorders the file.
    def splice(old, mine, new):
        """`old` with its `mine` entries replaced, at the first one's place, by `new`."""
        kept = [e for e in old if e not in mine]
        at = next((i for i, e in enumerate(old) if e in mine), len(old))
        at = sum(1 for e in old[:at] if e not in mine)
        return kept[:at] + new + kept[at:]

    new_groups, all_names, conn_names = {}, [], []
    for group, names in chosen.items():
        prefix, group = (SEVII_PREFIX, group.split(":")[1]) if ":" in group else (PREFIX, group)
        key = f"gMapGroup_{prefix}{group}"
        ids = [next(i for i, m in fr_maps.items() if m["name"] == n) for n in names]
        new_groups[key] = [map_name[i] for i in ids]
        all_names += new_groups[key]
        # maps made by hand (not in the manifest) stay at the end of their group
        new_groups[key] += [n for n in em_groups.get(key, []) if n in HAND_MAPS]
        conn_names += [map_name[i] for i in ids if fr_maps[i].get("connections") or map_id[i] in EXTRA_CONNECTIONS]

    sevii_maps = {map_name[i] for i, m in fr_maps.items() if m["name"] in sevii_frnames}
    order = em_groups["group_order"]
    conn_order = em_groups["connections_include_order"]
    for prefix in (PREFIX, SEVII_PREFIX):
        head = "gMapGroup_" + prefix
        order = splice(order, {g for g in order if g.startswith(head)},
                       [g for g in new_groups if g.startswith(head)])
        mine = sevii_maps if prefix == SEVII_PREFIX else set(all_names) - sevii_maps
        conn_order = splice(conn_order, mine, [n for n in conn_names if n in mine])
    groups = {**{k: v for k, v in em_groups.items() if k not in ours_groups}, **new_groups}
    rebuilt = {"group_order": order, **{k: groups[k] for k in order},
               "connections_include_order": conn_order}
    em_groups_path.write_text(json.dumps(rebuilt, indent=2) + "\n")

    includes = "\n".join(f'\t.include "data/maps/{n}/scripts.inc"' for n in all_names)
    replace_block(REPO / "data/event_scripts.s", includes, comment="@")

    MANIFEST.write_text(json.dumps({"layouts": sorted(layout_id.values()), "maps": sorted(all_names)}, indent=2) + "\n")

    print(f"tilesets: {n_tilesets}  layouts: {len(new_layouts)}  maps: {len(fr_maps)}")
    print(f"warps looped back (destination not imported): {dropped_warps}; connections dropped: {dropped_conns}")
    renamed = sorted(v for k, v in map_name.items() if v != fr_maps[k]["name"])
    print(f"renamed to avoid clashes: {renamed}")
    if bmap.unmapped:
        print("UNMAPPED behaviours (set to MB_NORMAL):", bmap.unmapped)


MANIFEST = REPO / "tools/ditto/import_frlg.manifest.json"

if __name__ == "__main__":
    main()
