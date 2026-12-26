#!/usr/bin/env python3
"""Write the place names of the Pokedex's PLACES page (src/data/ditto_dex_places.h).

Usage:
    python3 tools/ditto/gen_dex_places.py           # write the table
    python3 tools/ditto/gen_dex_places.py --check   # fail if the table is out of date
    python3 tools/ditto/gen_dex_places.py --list    # print every name

The page (src/pokedex_data.c) reads species, chances and levels from the game's own encounter
tables; only the names, regions and order of the maps come from here. Re-run it after giving a map
its first wild Pokemon or headbutt trees. (Map group and number are written as constants, so
moving maps about needs nothing.)

* A name is made from the map's folder name (NAMES holds the exceptions) and must fit the page.
* Maps may share a name only if none of their tables of one kind (walking, surfing and so on)
  differ in Pokemon or chances; the page then shows them as one line.
* Maps come in the order the page lists them: routes by number, then the other places by name.
* DEX_PLACE_TREES: the map has a headbutt tree. DEX_PLACE_DIVE: its water table is met underwater.
"""
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import import_crystal_wild as W  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
OUT = REPO / "src/data/ditto_dex_places.h"
MAX_WIDTH = 94           # pixels, FONT_NARROW: from the row's left edge to the method
REGIONS = ("HOENN", "KANTO", "SEVII", "JOHTO")
SKIP = "Unused"          # Ruby and Sapphire's leftover maps

NAMES = {
    "AbandonedShip_Rooms_B1F": "ABANDONED SHIP B1F",
    "AbandonedShip_HiddenFloorCorridors": "ABANDONED SHIP",
    "CaveOfOrigin_Entrance": "CAVE OF ORIGIN",
    "CaveOfOrigin_1F": "CAVE OF ORIGIN 1F",
    "GraniteCave_StevensRoom": "GRANITE CAVE END",
    "MeteorFalls_1F_1R": "METEOR FALLS 1F",
    "MeteorFalls_1F_2R": "METEOR FALLS 1F, 2",
    "MeteorFalls_B1F_1R": "METEOR FALLS B1F",
    "MeteorFalls_B1F_2R": "METEOR FALLS B1F, 2",
    "MeteorFalls_StevensCave": "METEOR FALLS END",
    "NewMauville_Entrance": "NEW MAUVILLE DOOR",
    "NewMauville_Inside": "NEW MAUVILLE",
    "ShoalCave_LowTideIceRoom": "SHOAL CAVE ICE",
    "MtPyre_Exterior": "MT. PYRE OUTSIDE",
    "SSAnne_Exterior": "S.S. ANNE DOCK",
    "DarkCaveVioletEntrance": "DARK CAVE WEST",
    "DarkCaveBlackthornEntrance": "DARK CAVE EAST",
    "DiglettsCave_B1F": "DIGLETT'S CAVE",
    "DragonsDenB1F": "DRAGON'S DEN",
    "ThreeIsland_Port": "THREE ISLE PORT",
    "RuinsOfAlphInnerChamber": "RUINS OF ALPH IN",
    "RuinsOfAlphOutside": "RUINS OF ALPH",
    "MountMortar1FInside": "MT. MORTAR 1F IN",
    "MountMortar1FOutside": "MT. MORTAR 1F",
    "MountMortar2FInside": "MT. MORTAR 2F",
    "MountMortarB1F": "MT. MORTAR B1F",
    "IcePathB2FBlackthornSide": "ICE PATH B2F",
    "IcePathB2FMahoganySide": "ICE PATH B2F",
    "SilverCaveOutside": "MT. SILVER",
    "SilverCaveItemRooms": "SILVER CAVE ROOMS",
    "WhirlIslandLugiaChamber": "WHIRL ISLANDS END",
    "MtEmber_Exterior": "MT. EMBER",
    **{f"MtEmber_SummitPath_{n}F": f"MT. EMBER PATH {n}F" for n in (1, 2, 3)},
    **{f"MtEmber_RubyPath_{f}": f"RUBY PATH {f}" for f in ("1F", "B1F", "B2F", "B3F")},
    "MtEmber_RubyPath_B1F_Stairs": "RUBY PATH B1F, 2",
    "MtEmber_RubyPath_B2F_Stairs": "RUBY PATH B2F, 2",
    "Route21_TidalIsle": "TIDAL ISLE",
    "SafariZone_Southwest": "SAFARI ZONE SW",
    "SafariZone_Southeast": "SAFARI ZONE SE",
    "SafariZone_Northwest": "SAFARI ZONE NW",
    "SafariZone_Northeast": "SAFARI ZONE NE",
    "FourIsland_IcefallCave_Entrance": "ICEFALL CAVE",
    "OneIsland_KindleRoad": "KINDLE ROAD",
    "SevenIsland_SevaultCanyon_Entrance": "CANYON ENTRANCE",
}


def spaced(name):
    """MtEmber_RubyPath_B1F -> MT. EMBER RUBY PATH B1F"""
    name = name.replace("_", " ")
    name = re.sub(r"(?<=[a-z])(?=[A-Z0-9])", " ", name)
    name = re.sub(r"(?<=\d)(?=[A-Z][a-z])", " ", name)
    return re.sub(r"\bMT\b", "MT.", name.upper()).replace("POKEMON", "POKéMON")


def region_of(group, folder):
    """The sea link's Kanto end is on Route 21 (GetRegionOfWildMap in src/pokedex_area_screen.c agrees)."""
    if folder in ("TidalHollow_West", "Route21_TidalIsle"):
        return "KANTO"
    return next((r for r in REGIONS[1:] if group.startswith("gMapGroup_" + r.capitalize())), "HOENN")


def place_name(folder):
    if folder in NAMES:
        return NAMES[folder]
    folder = re.sub(r"^(Kanto_|Johto_)", "", folder)
    m = re.match(r"Underwater_(.+)", folder)
    if m:
        return place_name(m.group(1))
    folder = re.sub(r"^SevenIsland_TanobyRuins_(\w+Chamber)$", r"\1", folder)
    folder = re.sub(r"^(One|Two|Three|Four|Five|Six|Seven)Island_", "", folder)
    return spaced(folder)


def shared_names(folder):
    """The plain name for rooms that may be merged, tried first."""
    for pat, name in ((r"FiveIsland_LostCave_", "LOST CAVE"), (r"SeafloorCavern_", "SEAFLOOR CAVERN"),
                      (r"WhirlIsland(NE|NW|SE|SW|Cave|B1F|B2F|LugiaChamber)", "WHIRL ISLANDS"),
                      (r"ShoalCave_LowTide(?!Ice)", "SHOAL CAVE"), (r"MagmaHideout_", "MAGMA HIDEOUT"),
                      (r"MirageTower_", "MIRAGE TOWER"), (r"TinTower", "TIN TOWER"),
                      (r"Route21_(North|South)", "ROUTE 21")):
        if re.match(pat, folder):
            return name
    return None


def font():
    text = (REPO / "src/fonts.c").read_text()
    widths = [int(x) for x in re.findall(r"\d+", re.search(r"gFontNarrowLatinGlyphWidths\[\] = \{(.*?)\};", text, re.S).group(1))]
    codes = {}
    for m in re.finditer(r"^'\\?(.)'\s*=\s*([0-9A-F]{2})\s*(?:@.*)?$", (REPO / "charmap.txt").read_text(), re.M):
        codes.setdefault(m.group(1), int(m.group(2), 16))
    return lambda s: sum(widths[codes[c]] for c in s)


def has_trees(layout, layouts, heads, behaviors, cache={}):
    lay = layouts[layout]
    grid = {g & 0x3FF for (g,) in struct.iter_unpack("<H", (REPO / lay["blockdata_filepath"]).read_bytes())}
    for ts, base in ((lay["primary_tileset"], 0), (lay["secondary_tileset"], 512)):
        if ts not in cache:
            m = re.search(rf"struct Tileset {ts}\s*=\s*\{{[^}}]*?\.metatileAttributes\s*=\s*(\w+)", heads, re.S)
            m = re.search(rf"{m.group(1)}\[\]\s*=\s*INCBIN_U16\(\"([^\"]+)\"\)", heads)
            cache[ts] = [v for (v,) in struct.iter_unpack("<H", (REPO / m.group(1)).read_bytes())]
        if any(base <= g < base + 512 and g - base < len(cache[ts])
               and behaviors.get(cache[ts][g - base] & 0xFF) == "MB_HEADBUTT_TREE" for g in grid):
            return True
    return False


def signature(entries):
    """What the page shows of a map: every table's species and chances, without levels."""
    out = []
    for e in entries:
        for t in sorted(k for k in e if "_mons" in k):
            out.append((t, tuple(m["species"] for m in e[t]["mons"])))
    return tuple(out)


def alike(a, b):
    """No table that both maps have differs."""
    a, b = dict(a), dict(b)
    return all(a[t] == b[t] for t in a if t in b)


def build():
    maps, group_of = {}, {}
    groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
    for g in groups["group_order"]:
        for name in groups[g]:
            m = json.loads((REPO / "data/maps" / name / "map.json").read_text())
            maps[m["id"]], group_of[m["id"]] = m, g
    tables = {}
    for e in json.loads(W.WILD_JSON.read_text())["wild_encounter_groups"][0]["encounters"]:
        tables.setdefault(e["map"], []).append(e)
    trees = re.findall(r"MAP_GROUP\((\w+)\), MAP_NUM", (REPO / "src/data/johto_field_moves.h").read_text())
    layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if l}
    heads = "".join(f.read_text() for f in sorted((REPO / "src/data/tilesets").glob("*.h")))
    behaviors = W.load_behaviors()
    width = font()

    places = []
    for mid in [*tables, *[t for t in trees if t not in tables]]:
        folder = maps[mid]["name"]
        if SKIP in folder:
            continue
        g = group_of[mid]
        region = region_of(g, folder)
        flags = []
        if mid in trees and has_trees(maps[mid]["layout"], layouts, heads, behaviors):
            flags.append("DEX_PLACE_TREES")
        if folder.startswith("Underwater"):
            flags.append("DEX_PLACE_DIVE")
        if mid not in tables and not flags:
            continue
        places.append({"map": mid, "folder": folder, "region": region, "flags": flags,
                       "sig": signature(tables.get(mid, []))})

    def clash(ps):
        return any(not alike(a["sig"], b["sig"]) for a in ps for b in ps)

    for p in places:
        p["name"] = place_name(p["folder"])
    # rooms with one table between them share the plain name; a group with odd ones keeps those apart
    for key in sorted({(p["region"], shared_names(p["folder"])) for p in places if shared_names(p["folder"])}):
        rooms = [p for p in places if (p["region"], shared_names(p["folder"])) == key]
        best = []
        for first in rooms:
            same = [first]
            for p in rooms:
                if p is not first and all(alike(p["sig"], q["sig"]) for q in same):
                    same.append(p)
            if len(same) > len(best):
                best = same
        for p in best:
            p["name"] = key[1]
    bad = []
    by_name = {}
    for p in places:
        by_name.setdefault((p["region"], p["name"], "DEX_PLACE_DIVE" in p["flags"]), []).append(p)
        if width(p["name"]) > MAX_WIDTH:
            bad.append(f"{p['folder']}: \"{p['name']}\" is {width(p['name'])} px wide")
    for (_, name, _), ps in by_name.items():
        if clash(ps):
            bad.append(f"\"{name}\" stands for maps with different Pokemon: {', '.join(p['folder'] for p in ps)}")
    if bad:
        raise SystemExit("\n".join(bad))

    def order(p):
        m = re.match(r"ROUTE (\d+)(.*)$", p["name"])
        return REGIONS.index(p["region"]), (0, int(m.group(1)), m.group(2)) if m else (1, 0, p["name"]), p["flags"], p["map"]
    return sorted(places, key=order)


def text_of(places):
    lines = ["// Generated by tools/ditto/gen_dex_places.py. Do not edit by hand.",
             "// The maps with wild Pokemon as the Pokedex's PLACES page names and orders them.", "",
             "static const struct DexPlace sDexPlaces[] =", "{"]
    for p in places:
        flags = " | ".join(p["flags"]) or "0"
        lines.append(f"    {{ MAP_GROUP({p['map']}), MAP_NUM({p['map']}), DEX_REGION_{p['region']}, {flags}, _(\"{p['name']}\") }},")
    return "\n".join(lines + ["};", ""])


def main():
    places = build()
    text = text_of(places)
    if "--list" in sys.argv:
        for p in places:
            print(p["region"], p["name"], p["folder"], *p["flags"])
    elif "--check" in sys.argv:
        if not OUT.exists() or OUT.read_text() != text:
            raise SystemExit(f"{OUT.relative_to(REPO)} is out of date: run tools/ditto/gen_dex_places.py")
        print(f"{len(places)} places, up to date")
    else:
        OUT.write_text(text)
        print(f"{len(places)} places")


if __name__ == "__main__":
    main()
