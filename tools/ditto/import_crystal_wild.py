#!/usr/bin/env python3
"""Import Johto's wild Pokemon from a pokecrystal checkout.

Usage:
    python3 tools/ditto/import_crystal_wild.py /path/to/pokecrystal [--summary]

Reads Crystal's data/wild/johto_grass.asm, johto_water.asm and fish.asm and writes the Johto
maps' tables into this repo's src/data/wild_encounters.json as the `gJohto_*` entries at the
end of gWildMonHeaders. --summary also prints, per story stage, what each map got.

Rules (a first draft: see the open points at the bottom; change them here, not by hand):

* Scope: grass (land_mons), surf (water_mons) and fishing (fishing_mons) tables of the 230
  imported Johto maps. Crystal's Kanto tables are not read (FireRed's are used). Rock Smash,
  swarm tables, Headbutt trees (already in src/data/johto_field_moves.h) and roamers are not
  imported here. Fishing: every Johto map with surfable water gets its Crystal fishing group's
  tables (maps.asm), as Crystal lets the player fish anywhere there is water.
* Time of day: Crystal has morning, day and night grass tables. The DAY table is the plain
  `land_mons`; a map whose morning or night table differs from the day one (compared after all the
  rules below) also gets `land_mons_morning` / `land_mons_night`, built by exactly the day rules
  (slots, levels scaled from that table's own spread into the map's band, evolution, rate). The
  engine uses them in those periods (src/wild_encounter.c); maps without them use `land_mons`.
  Fishing groups have a day and a night entry for some fish (Corsola/Staryu): a night variant of
  the whole fishing table, `fishing_mons_night`, is written when it differs. Surf, Headbutt and
  Rock Smash do not vary by time in Crystal. Crystal's morning fishing is its day fishing.
* Slots: Crystal's 7 grass slots (30, 30, 20, 10, 5, 4, 1 %) become Emerald's 12 slots
  (20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1 %) by matching cumulative chance; its 3 surf slots
  (60, 30, 10 %) the 5 (60, 30, 5, 4, 1 %). Fishing: each Crystal rod's entries (chance as a
  cumulative percentage) fill Emerald's 2/3/5 rod slots by largest overlap, the rarer entry on
  ties. Time-group fish take their DAY entry.
* Levels come from tools/ditto/johto_levels.py, never from Crystal. Each table's original levels
  are scaled linearly into the map's stage range, so a table keeps its own spread (the Old Rod
  stays below the Super Rod).
* Evolution: same rule as the Kanto tool (tools/ditto/import_frlg_wild.py): in each table, a
  species with a plain level-up evolution at or below its slot's new level keeps its base
  form in the lower-rate half of its slots and takes its most evolved allowed form in the
  rest. Magikarp never evolves.
* Encounter rates: Crystal rolls a step's chance as N/255; Emerald's tables use rate/180 of a
  percent, so Emerald's rate is Crystal's percentage times 1.8, the same factor the Kanto tool
  uses.
* Only Gen 1-3 species that exist here; anything else stops the import.
* Additions (ADDITIONS below, docs/ditto/legacy_build.md part 6): uncommon grass finds Crystal
  does not have, put into the table after the evolution rule. Each takes slots adding to 5-10%
  (as near 9% as the table allows, two slots by preference) from the commonest species that has
  a slot to spare, so no species vanishes from a table, keeps those slots' levels, and then has
  the evolution rule applied to its own slots. "all" goes into the morning, day and night
  tables, "night" into the night table only. Route 31's day table holds twelve different species,
  so nothing can be added to it without removing one: its Mareep is met at night only.
* Picks (PICKS below, docs/ditto/legacy_spawns.md): last of all, the named slots of a finished
  table are given to another species, which then evolves by the same rule among its own slots.
  A pick may not remove a species' whole family from a table.

Ownership and re-running: every entry this tool writes has a base_label starting with
"gJohto_" and sits at the end of gWildMonHeaders. Re-running removes all gJohto_ entries and
writes them again, so it is otherwise a no-op; Hoenn and Kanto entries are never touched.
Do not hand-edit gJohto_ entries: change this file or johto_levels.py and re-run.
"""
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from itertools import combinations
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import johto_levels  # noqa: E402
from trade_evolutions import LEVEL_SOURCES, may_evolve, original_method  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
WILD_JSON = REPO / "src/data/wild_encounters.json"
LABEL_PREFIX = "gJohto_"
MAX_SPECIES = 411
CRYSTAL_TO_EMERALD_RATE = 1.8
LAND_RATES = [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1]
WATER_RATES = [60, 30, 5, 4, 1]
FISH_RATES = [70, 30, 60, 20, 20, 40, 40, 15, 4, 1]
FISH_GROUPS = {"old_rod": [0, 1], "good_rod": [2, 3, 4], "super_rod": [5, 6, 7, 8, 9]}
GRASS_CRYSTAL = [30, 30, 20, 10, 5, 4, 1]
WATER_CRYSTAL = [60, 30, 10]
NEVER_EVOLVE = {"SPECIES_MAGIKARP"}

# (map, species, "all" or "night"); see "Additions" above
ADDITIONS = [
    ("BurnedTower1F", "HOUNDOUR", "night"),
    ("BurnedTower1F", "SLUGMA", "all"),
    ("BurnedTowerB1F", "MAGMAR", "all"),
    ("BurnedTowerB1F", "MISDREAVUS", "night"),
    ("NationalPark", "SCYTHER", "all"),
    ("NationalPark", "MURKROW", "night"),
    ("DarkCaveVioletEntrance", "LARVITAR", "all"),
    ("Route31", "MAREEP", "night"),  # see "Additions" above
    ("Route32", "MAREEP", "all"),
    ("Route42", "GLIGAR", "all"),
    ("Route43", "SKARMORY", "all"),
    ("Route43", "GIRAFARIG", "all"),
    ("MountMortar1FInside", "CUBONE", "all"),
    ("MountMortar1FInside", "RHYHORN", "all"),
    ("MountMortar2FInside", "CUBONE", "all"),
    ("MountMortar2FInside", "RHYHORN", "all"),
    ("Route37", "VULPIX", "all"),
    ("Route39", "PONYTA", "all"),
    ("Route44", "ELECTABUZZ", "all"),
]

# (maps, tables, {slot: species}); see "Picks" above. Land slots are worth LAND_RATES, surf slots
# WATER_RATES. "day" is also the morning where a map has no morning table of its own.
_WHIRL = ["WhirlIsland" + x for x in ("NW", "NE", "SW", "SE", "Cave", "B1F", "B2F", "LugiaChamber")]
_ICE_B2F = ["IcePathB2FMahoganySide", "IcePathB2FBlackthornSide"]
PICKS = [
    (["SproutTower3F"], ("morning", "day"), {6: "GASTLY", 7: "GASTLY"}),
    (["UnionCaveB2F"], ("morning", "day"), {3: "ONIX", 4: "ONIX", 9: "KANGASKHAN", 10: "KANGASKHAN"}),
    (["UnionCaveB2F"], ("night",), {2: "ONIX", 3: "ONIX", 9: "KANGASKHAN", 10: "KANGASKHAN"}),
    (["Route33"], ("morning", "day"), {2: "MACHOP"}),
    (["Route33"], ("night",), {3: "MACHOP"}),
    (["Route34"], ("morning", "day"), {2: "MANKEY"}),
    (["Route34"], ("night",), {2: "GRIMER"}),
    (["Route35"], ("morning", "day", "night"), {2: "YANMA"}),
    (["Route36"], ("night",), {6: "HOUNDOUR", 7: "HOUNDOUR"}),
    (["Route38"], ("morning", "day"), {3: "TAUROS", 8: "MILTANK"}),
    (["Route40"], ("water",), {1: "SHELLDER"}),
    (["Route41"], ("water",), {1: "HORSEA"}),
    (_WHIRL, ("night",), {5: "SEEL"}),
    (["Route42"], ("water",), {1: "REMORAID"}),
    (["IcePathB1F"], ("morning", "day"), {5: "SNEASEL", 8: "JYNX", 9: "JYNX"}),
    (["IcePathB1F"], ("night",), {8: "SNEASEL", 9: "SNEASEL"}),
    (_ICE_B2F, ("morning", "day"), {5: "SNEASEL", 8: "JYNX"}),
    (_ICE_B2F, ("night",), {8: "SNEASEL"}),
    (["Route45"], ("morning", "day"), {2: "PHANPY", 6: "PHANPY", 7: "PHANPY", 8: "GRAVELER"}),
    (["Route45"], ("night",), {3: "MURKROW", 7: "SKARMORY"}),
    (["Route26", "Route27"], ("night",), {3: "MURKROW"}),
]


def norm(name):
    return re.sub(r"[^A-Z0-9]", "", name.upper())


def strip_comment(line):
    return line.split(";", 1)[0].strip()


# ------------------------------------------------------------------ repo data

def load_species():
    out = {}
    for name, val in re.findall(r"^#define\s+(SPECIES_\w+)\s+(\d+)\s*$",
                                (REPO / "include/constants/species.h").read_text(), re.M):
        if 1 <= int(val) <= MAX_SPECIES and not name.startswith("SPECIES_OLD_UNOWN"):
            out[norm(name[len("SPECIES_"):])] = name
    return out


def load_level_evolutions():
    text = (REPO / "src/data/pokemon/evolution.h").read_text()
    evos = {}
    for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\},?\s*$", text, re.M | re.S):
        entries = re.findall(r"\{(EVO_\w+),\s*(\w+),\s*(SPECIES_\w+)\}", m.group(2))
        # Project Ditto: the four that now evolve by level are used only where may_evolve() allows
        level = [(int(p), t) for kind, p, t in entries
                 if original_method(m.group(1), kind, p)[0] == "EVO_LEVEL"
                 or (m.group(1) in LEVEL_SOURCES and kind == "EVO_LEVEL")]
        others = [kind for kind, _, _ in entries if kind.startswith("EVO_LEVEL_")]
        if len(level) == 1 and not others:
            evos[m.group(1)] = level[0]
    return evos


def load_behaviors():
    body = re.search(r"enum\s*\{(.*?)\};", (REPO / "include/constants/metatile_behaviors.h").read_text(), re.S).group(1)
    body = re.sub(r"//.*", "", body)
    names, i = {}, 0
    for entry in body.split(","):
        entry = entry.strip()
        if not entry:
            continue
        if "=" in entry:
            entry, v = (p.strip() for p in entry.split("="))
            i = int(v, 0)
        names[i] = entry
        i += 1
    return names


def has_water(layout, layouts, heads, behaviors):
    """True if the map's layout has a surfable water metatile."""
    lay = layouts[layout]
    w, h = lay["width"], lay["height"]
    raw = (REPO / lay["blockdata_filepath"]).read_bytes()
    grid = struct.unpack(f"<{w * h}H", raw[: w * h * 2])
    attrs = []
    for ts in (lay["primary_tileset"], lay["secondary_tileset"]):
        m = re.search(rf"struct Tileset {ts}\s*=\s*\{{[^}}]*?\.metatileAttributes\s*=\s*(\w+)", heads, re.S)
        m = re.search(rf"{m.group(1)}\[\]\s*=\s*INCBIN_U16\(\"([^\"]+)\"\)", heads)
        attrs.append([v for (v,) in struct.iter_unpack("<H", (REPO / m.group(1)).read_bytes())])
    prim, sec = attrs
    for mt in {g & 0x3FF for g in grid}:
        table = prim if mt < 512 else sec
        i = mt if mt < 512 else mt - 512
        if i < len(table) and behaviors.get(table[i] & 0xFF) in ("MB_POND_WATER", "MB_OCEAN_WATER"):
            return True
    return False


# ------------------------------------------------------------------ crystal data

def read_grass(root):
    """{map const: (day rate %, DAY slots, morning slots, night slots)}. Crystal keeps Routes 26-28
    and Tohjo Falls in its Kanto file, so both files are read; only imported maps are used."""
    out, cur = {}, None
    lines = [l for f in ("johto_grass.asm", "kanto_grass.asm") for l in (root / "data/wild" / f).read_text().splitlines()]
    for raw in lines:
        line = strip_comment(raw)
        m = re.match(r"def_grass_wildmons (\w+)", line)
        if m:
            cur = {"map": m.group(1), "rates": None, "mons": []}
            continue
        if cur is None:
            continue
        if line.startswith("end_grass_wildmons"):
            mons = cur["mons"]
            assert len(mons) == 21, (cur["map"], len(mons))
            out[cur["map"]] = (cur["rates"][1], mons[7:14], mons[:7], mons[14:])
            cur = None
        elif "percent" in line and cur["rates"] is None:
            cur["rates"] = [int(x) for x in re.findall(r"(\d+) percent", line)]
        elif line.startswith("db ") and cur["rates"]:
            lvl, sp = [x.strip() for x in line[3:].split(",")]
            cur["mons"].append((int(lvl), sp))
    return out


def read_grass_rates(root):
    """{map const: [morning %, day %, night %]} (the three encounter rates of each grass table)."""
    out, cur = {}, None
    for f in ("johto_grass.asm", "kanto_grass.asm"):
        for raw in (root / "data/wild" / f).read_text().splitlines():
            line = strip_comment(raw)
            m = re.match(r"def_grass_wildmons (\w+)", line)
            if m:
                cur = m.group(1)
            elif cur and "percent" in line and cur not in out:
                out[cur] = [int(x) for x in re.findall(r"(\d+) percent", line)]
    return out


def read_water(root):
    out, cur = {}, None
    lines = [l for f in ("johto_water.asm", "kanto_water.asm") for l in (root / "data/wild" / f).read_text().splitlines()]
    for raw in lines:
        line = strip_comment(raw)
        m = re.match(r"def_water_wildmons (\w+)", line)
        if m:
            cur = {"map": m.group(1), "rate": None, "mons": []}
            continue
        if cur is None:
            continue
        if line.startswith("end_water_wildmons"):
            assert len(cur["mons"]) == 3
            out[cur["map"]] = (cur["rate"], cur["mons"])
            cur = None
        elif "percent" in line and cur["rate"] is None:
            cur["rate"] = int(re.search(r"(\d+) percent", line).group(1))
        elif line.startswith("db ") and cur["rate"] is not None:
            lvl, sp = [x.strip() for x in line[3:].split(",")]
            cur["mons"].append((int(lvl), sp))
    return out


def read_fish(root, night=False):
    """({group index: {rod: [(cumulative %, species, level)]}}, {map name: group index})."""
    text = (root / "data/wild/fish.asm").read_text()
    times = []
    for m in re.finditer(r"^\tdb (\w+),\s*(\d+),\s*(\w+),\s*(\d+)\s*; (\d+)", text.split("TimeFishGroups:")[1], re.M):
        times.append(((m.group(1), int(m.group(2))), (m.group(3), int(m.group(4)))))  # (day, night)

    def cum(expr):
        m = re.match(r"(\d+) percent(?: \+ (\d+))?$", expr.strip())
        return 100.0 * ((int(m.group(1)) * 255 // 100) + int(m.group(2) or 0)) / 255

    labels = {}
    for m in re.finditer(r"^((?:\.\w+:\n)+)((?:\tdb .*\n)+)", text, re.M):
        rows = []
        for r in m.group(2).splitlines():
            parts = [p.strip() for p in r.strip()[3:].split(";")[0].split(",")]
            if parts[1].startswith("time_group"):
                sp, lvl = times[int(parts[1].split()[1])][1 if night else 0]
                rows.append((min(100.0, cum(parts[0])), sp, lvl))
            else:
                rows.append((min(100.0, cum(parts[0])), parts[1], int(parts[2])))
        for lab in re.findall(r"(\.\w+):", m.group(1)):
            labels[lab] = rows
    groups = {}
    table = re.findall(r"^\tfishgroup [^,]+,\s*(\.\w+),\s*(\.\w+),\s*(\.\w+)\s*$", text, re.M)
    for i, (o, g, s) in enumerate(table, 1):
        groups[i] = {"old_rod": labels[o], "good_rod": labels[g], "super_rod": labels[s]}
    consts = re.findall(r"const (FISHGROUP_\w+)", (root / "constants/map_data_constants.asm").read_text())
    by_const = {c: i for i, c in enumerate(consts)}
    by_map = {}
    for m in re.finditer(r"^\tmap (\w+),.*, (FISHGROUP_\w+)\s*$", (root / "data/maps/maps.asm").read_text(), re.M):
        by_map[m.group(1)] = by_const[m.group(2)]
    return groups, by_map


# ------------------------------------------------------------------ building

def pick_slots(chances, rates):
    """For each target slot, the index of the source entry its cumulative range falls in."""
    total = float(sum(chances))
    src, acc = [], 0.0
    for c in chances:
        src.append((acc, acc + c * 100.0 / total))
        acc += c * 100.0 / total
    out, pos = [], 0.0
    for r in rates:
        lo, hi = pos, pos + r * 100.0 / sum(rates)
        pos = hi
        best = max(range(len(src)), key=lambda i: (min(hi, src[i][1]) - max(lo, src[i][0]), i))
        out.append(best)
    return out


def fish_slots(rows, rates):
    """Slots of one rod from (cumulative %, species, level) rows, by largest overlap."""
    chances, prev = [], 0.0
    for c, _, _ in rows:
        chances.append(c - prev)
        prev = c
    chosen = pick_slots([max(c, 0.001) for c in chances], rates)
    return [rows[i] for i in chosen]


def evolve(mons, rates, groups, evos, map_id):
    out = [dict(m) for m in mons]

    def line(species, level):
        chain = [species]
        while chain[-1] in evos and evos[chain[-1]][0] <= level and may_evolve(chain[-1], map_id):
            chain.append(evos[chain[-1]][1])
        return chain

    for idx in groups:
        by_species = defaultdict(list)
        for i in idx:
            by_species[mons[i]["species"]].append(i)
        for species, slots in by_species.items():
            if len(slots) < 2 or species not in evos or species in NEVER_EVOLVE:
                continue
            slots.sort(key=lambda i: (rates[i], -i))
            n_base = len(slots) // 2
            for n, i in enumerate(slots):
                if n < n_base:
                    continue
                chain = line(species, mons[i]["min_level"])
                if len(chain) == 1:
                    continue
                out[i]["species"] = chain[1] if n == n_base and len(slots) >= 3 and len(chain) == 3 else chain[-1]
    return out


def add_finds(mons, finds, evos, map_id):
    """Give each species in finds 5-10% of an already evolved land table, taken from the commonest
    species that has a slot to spare, then evolve the new slots by the usual rule."""
    out = [dict(m) for m in mons]
    for new in finds:
        share = Counter()
        for i, m in enumerate(out):
            share[m["species"]] += LAND_RATES[i]
        for species, _ in sorted(share.items(), key=lambda kv: -kv[1]):
            slots = [i for i, m in enumerate(out) if m["species"] == species]
            picks = [c for n in (1, 2, 3) for c in combinations(slots, n)
                     if len(c) < len(slots) and 5 <= sum(LAND_RATES[i] for i in c) <= 10]
            if picks and species not in finds:
                pick = min(picks, key=lambda c: (abs(sum(LAND_RATES[i] for i in c) - 9), len(c) != 2, -sum(c)))
                for i in pick:
                    out[i]["species"] = new
                out = evolve(out, LAND_RATES, [list(pick)], evos, map_id)
                break
        else:
            raise SystemExit(f"{map_id}: no slots free for {new} without removing a species")
    return out


def apply_picks(mons, name, table, sp, rates, evos, map_id):
    """Give the slots PICKS names for this map and table to their new species."""
    parent = {new: old for old, (_, new) in evos.items()}

    def family(species):
        while species in parent:
            species = parent[species]
        return species

    out = [dict(m) for m in mons]
    for maps, tables, slots in PICKS:
        if name not in maps or table not in tables:
            continue
        for i, new in slots.items():
            out[i]["species"] = sp(new)
        groups = [[i for i, s in slots.items() if s == new] for new in dict.fromkeys(slots.values())]
        out = evolve(out, rates, groups, evos, map_id)
    lost = {family(m["species"]) for m in mons} - {family(m["species"]) for m in out}
    if lost:
        raise SystemExit(f"PICKS: {name} ({table}) would lose {', '.join(sorted(lost))}")
    return out


def level_scale(lo_hi, levels):
    lo, hi = min(levels), max(levels)
    return lambda x: johto_levels.scale_range(x, x, lo, hi, *lo_hi)


def build(root):
    species = load_species()
    evos = load_level_evolutions()
    grass, water = read_grass(root), read_water(root)
    grass_rates = read_grass_rates(root)
    fish_groups, fish_by_map = read_fish(root)
    fish_groups_night, _ = read_fish(root, night=True)
    manifest = json.loads((REPO / "tools/ditto/import_crystal.manifest.json").read_text())["maps"]
    ids = {}
    for n in manifest:
        ids[json.loads((REPO / "data/maps" / n / "map.json").read_text())["id"]] = n
    layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if l}
    heads = "".join(f.read_text() for f in sorted((REPO / "src/data/tilesets").glob("*.h")))
    behaviors = load_behaviors()

    def sp(name):
        key = norm(name)
        if key not in species:
            raise SystemExit(f"Crystal species {name} has no species here (not in Gen 1-3?)")
        return species[key]

    missing = ({m for m, _, _ in ADDITIONS} | {m for maps, _, _ in PICKS for m in maps}) - set(manifest)
    if missing:
        raise SystemExit(f"ADDITIONS or PICKS names unknown maps: {missing}")
    entries, report, notes = [], [], []
    skipped = []
    time_diff = []
    for name in sorted(manifest):
        mj = json.loads((REPO / "data/maps" / name / "map.json").read_text())
        const = mj["id"][len("MAP_"):]
        if const not in grass and const not in water and not has_water(mj["layout"], layouts, heads, behaviors):
            continue
        stage = johto_levels.stage_of(name)
        lo_hi = johto_levels.wild_range(stage)
        entry = {"map": mj["id"], "base_label": LABEL_PREFIX + name}
        if const in grass:
            if lo_hi is None:
                raise SystemExit(f"{name} has wild Pokemon but stage {stage} has no wild levels")
            rate, day, morn, nite = grass[const]
            rates3 = grass_rates[const]

            def land_table(slots, pct, period):
                scale = level_scale(lo_hi, [l for l, _ in slots])
                chosen = pick_slots(GRASS_CRYSTAL, LAND_RATES)
                mons = [{"min_level": scale(slots[c][0])[0], "max_level": scale(slots[c][0])[1],
                         "species": sp(slots[c][1])} for c in chosen]
                finds = [sp(s) for m, s, when in ADDITIONS if m == name and when in ("all", period)]
                mons = evolve(mons, LAND_RATES, [list(range(12))], evos, mj["id"])
                mons = add_finds(mons, finds, evos, mj["id"])
                mons = apply_picks(mons, name, period, sp, LAND_RATES, evos, mj["id"])
                return {"encounter_rate": max(1, round(pct * CRYSTAL_TO_EMERALD_RATE)), "mons": mons}

            entry["land_mons"] = land_table(day, rate, "day")
            for key, slots, pct in (("land_mons_morning", morn, rates3[0]), ("land_mons_night", nite, rates3[2])):
                table = land_table(slots, pct, key[len("land_mons_"):])
                if table != entry["land_mons"]:
                    entry[key] = table
                    time_diff.append((name, key))
        if const in water:
            if lo_hi is None:
                raise SystemExit(f"{name} has surf Pokemon but stage {stage} has no wild levels")
            rate, wm = water[const]
            scale = level_scale(lo_hi, [l for l, _ in wm])
            chosen = pick_slots(WATER_CRYSTAL, WATER_RATES)
            mons = [{"min_level": scale(wm[c][0])[0], "max_level": scale(wm[c][0])[1], "species": sp(wm[c][1])}
                    for c in chosen]
            mons = evolve(mons, WATER_RATES, [list(range(5))], evos, mj["id"])
            mons = apply_picks(mons, name, "water", sp, WATER_RATES, evos, mj["id"])
            entry["water_mons"] = {"encounter_rate": max(1, round(rate * CRYSTAL_TO_EMERALD_RATE)), "mons": mons}
        group = fish_by_map.get(name) or fish_by_map.get(name.replace("Johto_", ""))
        if group and has_water(mj["layout"], layouts, heads, behaviors):
            if lo_hi is None:
                lo_hi_f = johto_levels.trainer_range(stage)  # a stage with only a gym: fish like its trainers
            else:
                lo_hi_f = lo_hi
            rods = fish_groups[group]
            all_levels = [r[2] for rod in rods.values() for r in rod]
            scale = level_scale(lo_hi_f, all_levels)
            mons, rates = [], []
            for rod, slots in FISH_GROUPS.items():
                rows = fish_slots(rods[rod], [FISH_RATES[i] for i in slots])
                for (_, s, l), i in zip(rows, slots):
                    a, b = scale(l)
                    mons.append({"min_level": a, "max_level": b, "species": sp(s)})
            mons = evolve(mons, FISH_RATES, list(FISH_GROUPS.values()), evos, mj["id"])
            entry["fishing_mons"] = {"encounter_rate": 10, "mons": mons}
            rods_n = fish_groups_night[group]
            mons_n = []
            for rod, slots in FISH_GROUPS.items():
                rows = fish_slots(rods_n[rod], [FISH_RATES[i] for i in slots])
                for (_, s, l), i in zip(rows, slots):
                    a, b = scale(l)
                    mons_n.append({"min_level": a, "max_level": b, "species": sp(s)})
            mons_n = evolve(mons_n, FISH_RATES, list(FISH_GROUPS.values()), evos, mj["id"])
            if mons_n != mons:
                entry["fishing_mons_night"] = {"encounter_rate": 10, "mons": mons_n}
                time_diff.append((name, "fishing_mons_night"))
        if len(entry) > 2:
            entries.append(entry)
            report.append((stage, name, entry))
    return entries, report, time_diff


def write(entries):
    """Replace the gJohto_ entries of gWildMonHeaders, touching no other text in the file."""
    text = WILD_JSON.read_text()
    data = json.loads(text)
    group = next(g for g in data["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")

    def body(encs):
        inner = ",\n".join("        " + json.dumps(e, indent=2).replace("\n", "\n        ") for e in encs)
        return '      "encounters": [\n' + inner + "\n      ]\n"

    old = body(group["encounters"])
    if old not in text:
        raise SystemExit("could not find gWildMonHeaders' encounter list in the expected layout")
    keep = [e for e in group["encounters"] if not e["base_label"].startswith(LABEL_PREFIX)]
    text = text.replace(old, body(keep + entries), 1)
    json.loads(text)
    WILD_JSON.write_text(text)
    return len(keep)


def summary(report):
    by_stage = defaultdict(list)
    for stage, name, entry in report:
        by_stage[stage].append((name, entry))
    for stage in johto_levels.STAGES:
        if stage not in by_stage:
            continue
        print(f"\n== {stage}  wild {johto_levels.wild_range(stage)}")
        for name, entry in by_stage[stage]:
            parts = []
            for t in ("land_mons", "water_mons", "fishing_mons"):
                if t not in entry:
                    continue
                lo = min(s["min_level"] for s in entry[t]["mons"])
                hi = max(s["max_level"] for s in entry[t]["mons"])
                sps = Counter(s["species"][len("SPECIES_"):].title() for s in entry[t]["mons"])
                parts.append(f"{t[:-5]} {lo}-{hi}: " + ", ".join(sps))
            print(f"  {name}: " + "; ".join(parts))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 1:
        raise SystemExit(__doc__)
    entries, report, time_diff = build(Path(args[0]).resolve())
    kept = write(entries)
    print(f"gJohto_ entries: {len(entries)} (after {kept} others); "
          f"land {sum('land_mons' in e for e in entries)}, water {sum('water_mons' in e for e in entries)}, "
          f"fishing {sum('fishing_mons' in e for e in entries)}")
    nl = sum('land_mons_morning' in e or 'land_mons_night' in e for e in entries)
    only = defaultdict(set)
    for e in entries:
        day = {m["species"] for m in e.get("land_mons", {}).get("mons", [])}
        for key in ("land_mons_morning", "land_mons_night"):
            if key in e:
                for m in e[key]["mons"]:
                    if m["species"] not in day:
                        only[key].add(m["species"][len("SPECIES_"):].title())
    print(f"maps with morning or night grass tables: {nl} (morning {sum('land_mons_morning' in e for e in entries)}, "
          f"night {sum('land_mons_night' in e for e in entries)}); night fishing tables: "
          f"{sum('fishing_mons_night' in e for e in entries)}")
    print("species met only in the morning table of some map, not its day table: " + ", ".join(sorted(only["land_mons_morning"])))
    print("species met only in the night table of some map, not its day table: " + ", ".join(sorted(only["land_mons_night"])))
    if "--summary" in sys.argv:
        summary(report)


if __name__ == "__main__":
    main()
