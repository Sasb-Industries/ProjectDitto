#!/usr/bin/env python3
"""Write a spreadsheet of every Pokemon's stats and locations, read from the game's own data.

Usage: python3 tools/ditto/export_dex_sheet.py [out.xlsx]     (needs openpyxl; default build/ditto-dex.xlsx)

Stats: base stats, their total, and the highest each stat can reach (formulas over the four settings
at the top; the formula is CalculateMonStats and ModifyStatByNature in src/pokemon.c).
Locations: one row per Pokemon, place and method. Wild rows have the chances the Pokedex's PLACES
page shows (names from gen_dex_places.py); gifts, trades, eggs and evolutions come from check_dex.py,
with its limits: it does not know what story point a place opens at.
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dex  # noqa: E402
import gen_dex_places as places  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
LAND = (20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1)
WATER = (60, 30, 5, 4, 1)
METHODS = (  # name, table, slots, their chances
    ("Walking", "land_mons", range(12), LAND),
    ("Surfing", "water_mons", range(5), WATER),
    ("Rock Smash", "rock_smash_mons", range(5), WATER),
    ("Old Rod", "fishing_mons", range(0, 2), (70, 30)),
    ("Good Rod", "fishing_mons", range(2, 5), (60, 20, 20)),
    ("Super Rod", "fishing_mons", range(5, 10), (40, 40, 15, 4, 1)),
)
TIMES = ("_morning", "", "_night")
EVOLUTIONS = {
    "EVO_LEVEL_DAY": "at Lv {}, morning or day", "EVO_LEVEL_NIGHT": "at Lv {}, at night",
    "EVO_LEVEL_ATK_GT_DEF": "at Lv {}, Attack above Defense", "EVO_LEVEL_ATK_LT_DEF": "at Lv {}, Defense above Attack",
    "EVO_LEVEL_ATK_EQ_DEF": "at Lv {}, Attack equal to Defense", "EVO_LEVEL_SHEDINJA": "at Lv {}, with a free party slot and a ball",
    "EVO_BEAUTY": "with Beauty of {} or more",
}


def read(rel):
    return (REPO / rel).read_text()


def pretty(name):
    return name.replace("_", " ").title().replace("Pokemon", "Pokémon")


def names_in(path, prefix):
    return dict(re.findall(rf"\[{prefix}(\w+)\]\s*=\s*_\(\"([^\"]*)\"\)", read(path)))


def stats(species):
    abilities = names_in("src/data/text/abilities.h", "ABILITY_")
    out = {}
    for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\n    \{(.*?)\n    \}", read("src/data/pokemon/species_info.h"), re.S):
        body = m.group(2)
        if m.group(1) not in species:
            continue
        base = [int(re.search(rf"\.base{k}\s*=\s*(\d+)", body).group(1))
                for k in ("HP", "Attack", "Defense", "SpAttack", "SpDefense", "Speed")]
        types = [t.capitalize() for t in re.findall(r"TYPE_(\w+)", re.search(r"\.types\s*=(.*)", body).group(1))]
        abil = [abilities[a] for a in re.findall(r"ABILITY_(\w+)", re.search(r"\.abilities\s*=(.*)", body).group(1)) if a != "NONE"]
        out[m.group(1)] = (types[0], types[1] if len(types) > 1 and types[1] != types[0] else "", ", ".join(dict.fromkeys(abil)), base)
    return out


def wild_rows(reach):
    table = {p["map"]: p for p in places.build()}
    rows = {}

    def put(sp, p, method, shares, levels, note=""):
        key = (sp, p["region"], p["name"], method, shares, note)
        old = rows.get(key)
        rows[key] = (min(levels[0], old[0]), max(levels[1], old[1])) if old else levels

    altering = False
    for e in json.loads(read("src/data/wild_encounters.json"))["wild_encounter_groups"][0]["encounters"]:
        p = table.get(e["map"])
        if p is None or e["map"] not in reach:
            continue
        if e["map"] == "MAP_ALTERING_CAVE":  # its other tables needed a Mystery Event
            if altering:
                continue
            altering = True
        for method, key, slots, chances in METHODS:
            if key not in e:
                continue
            found = {}
            for t, time in enumerate(TIMES):
                mons = e.get(key + time, e[key])["mons"]
                for slot, chance in zip(slots, chances):
                    m = mons[slot]
                    f = found.setdefault(m["species"][8:], ([0, 0, 0], []))
                    f[0][t] += chance
                    f[1].extend((m["min_level"], m["max_level"]))
            if method == "Surfing" and "DEX_PLACE_DIVE" in p["flags"]:
                method = "Diving"
            for sp, (shares, lv) in found.items():
                put(sp, p, method, tuple(shares), (min(lv), max(lv)))
    text = read("src/data/johto_field_moves.h")
    sets = re.findall(r"\{ (sTreeMons_\w+), (sTreeMons_\w+) \}", text)
    for mid, i in re.findall(r"MAP_GROUP\((MAP_\w+)\), MAP_NUM\(\1\), (\d+)", text):
        p = table.get(mid)
        if p is None or "DEX_PLACE_TREES" not in p["flags"] or mid not in reach:
            continue
        for method, name in zip(("Headbutt, most trees", "Headbutt, rare trees"), sets[int(i)]):
            body = re.search(rf"TreeMon {name}\[\] =\s*\{{(.*?)\}};", text, re.S).group(1)
            found = {}
            for pct, sp, lv in re.findall(r"\{ (\d+), SPECIES_(\w+), (\d+) \}", body):
                if int(pct):
                    f = found.setdefault(sp, [0, []])
                    f[0] += int(pct)
                    f[1].append(int(lv))
            for sp, (pct, lv) in found.items():
                put(sp, p, method, (pct,) * 3, (min(lv), max(lv)))
    return rows


def other_rows(report, shown):
    """Everything that is not a plain wild encounter: (species, region, place, method, levels, note)."""
    d = report.d
    groups = json.loads(read("data/maps/map_groups.json"))
    region = {m: next((r for r in places.REGIONS[1:] if g.startswith("gMapGroup_" + r.capitalize())), "HOENN")
              for g in groups["group_order"] for m in groups[g]}
    parents = report.all.parents
    for s in d.sources:
        if s.kind.startswith("wild ") or s.kind == "headbutt":
            continue
        if s.kind == "gift egg" and parents.get(s.species):
            continue  # the script's variable also holds the evolved form; the egg is the first stage
        folder = d.maps.name[s.mid]
        method, _, note = s.kind.partition(" (")
        note = note.rstrip(")")
        if method.startswith("trade for "):
            method, note = "Trade", "for " + shown[method[10:]]
        elif method == "fossil revival":
            method, note = "Fossil", "from the " + pretty(note)
        elif method == "Odd Egg":
            note = "one of seven at random"
        elif method == "roamer":
            note = "roams Hoenn, if you chose this one"
            folder = "Hoenn"
        elif note.startswith("the one that"):
            note = "if the other one roams; fly from Route 115's lookout with that one in the party"
            folder = "SouthernIsland"
        elif method == "fishing":
            method, note = "Any rod", "six hidden spots, half of all bites there"
        elif method == "static battle":
            note = "waits in one place"
        const = re.search(rf"\.equ {s.level}, (\d+)", read(f"data/maps/{folder}/scripts.inc")) if s.level.isupper() else None
        level = [int(const.group(1))] if const else [int(n) for n in re.findall(r"\d+", s.level)] if re.fullmatch(r"[\d-]+", s.level) else []
        if s.species == "FEEBAS" and folder == "Route119":
            level = [int(n) for n in re.search(r"sWildFeebas = \{(\d+), (\d+)", read("src/wild_encounter.c")).groups()]
        elif s.level == "set in C":
            level = [int(re.search(r"#define MANIA_SHUCKLE_LEVEL (\d+)", read("src/ditto_johto_area5.c")).group(1))]
        place = "ROAMING" if folder == "Hoenn" else places.place_name(folder)
        place = re.sub(r"\b(BILL|FAMILY|BIRCH|OAK|ELM|MANIA|KYLE|EMY|STEVEN)S\b", r"\1'S", place)
        yield (s.species, region.get(folder, "HOENN"), place, method[0].upper() + method[1:],
               (min(level), max(level)) if level else None, note)
    for sp in d.species:
        for a, m, p in parents.get(sp, []):
            how = EVOLUTIONS.get(m, "at Lv {}").format(p) if m != "EVO_ITEM" else "with the " + pretty(p[5:])
            yield sp, "", "", "Evolution", None, f"from {shown[a]} {how}"
        if report.all.best.get(sp, (0, ""))[1].startswith("breed "):
            yield sp, "", "", "Breeding", None, "hatches from an egg at a Day-Care"


def build():
    report = check_dex.Report()
    shown = names_in("src/data/text/species_names.h", "SPECIES_")
    dex = [n for n in re.findall(r"NATIONAL_DEX_(\w+)", re.search(r"enum \{(.*?)\}", read("include/constants/pokedex.h"), re.S).group(1)) if n != "NONE"]
    number = {n: i + 1 for i, n in enumerate(dex)}
    info = stats(set(report.d.species))
    stat_rows = sorted(((number[sp], shown[sp], *v) for sp, v in info.items()), key=lambda r: (-sum(r[5]), r[0]))
    rows = []
    for (sp, region, place, method, shares, note), lv in wild_rows(report.d.maps.reach).items():
        rows.append((number[sp], shown[sp], region, place, method, *shares, *lv, note))
    for sp, region, place, method, lv, note in dict.fromkeys(other_rows(report, shown)):
        rows.append((number[sp], shown[sp], region, place, method, None, None, None, *(lv or (None, None)), note))
    regions = [*places.REGIONS, ""]

    def order(r):
        m = re.match(r"ROUTE (\d+)", r[3])
        return r[0], regions.index(r[2]), r[5] is None, int(m.group(1)) if m else 999, r[3], r[4]
    return stat_rows, sorted(rows, key=order)


def write(out):
    from openpyxl import Workbook
    from openpyxl.comments import Comment
    from openpyxl.styles import Alignment, Font, PatternFill
    from openpyxl.utils import get_column_letter as col
    stat_rows, rows = build()
    font, bold = Font(name="Arial", size=10), Font(name="Arial", size=10, bold=True)
    head, fill = Font(name="Arial", size=10, bold=True, color="FFFFFF"), PatternFill("solid", fgColor="1F3864")
    center = Alignment(horizontal="center", vertical="center")
    wb = Workbook()
    ws = wb.active
    ws.title = "Stats"
    ws["A1"], ws["F1"], ws["M1"] = "Pokémon", "Base stats", "Highest stat (each on its own)"
    ws.merge_cells("A1:E1"), ws.merge_cells("F1:L1"), ws.merge_cells("M1:R1")
    short = ["HP", "Attack", "Defense", "Sp. Atk", "Sp. Def", "Speed"]
    ws.append(["No.", "Name", "Type 1", "Type 2", "Abilities", *short, "Total", *short])
    settings = (("Level", 100), ("IV", 31), ("EV", 252), ("Nature %", 110))  # T2:W2; frozen, so a filter never hides them
    for i, (label, value) in enumerate(settings):
        ws.cell(1, 20 + i, label).font = bold
        ws.cell(2, 20 + i, value).font = Font(name="Arial", size=10, color="0000FF")
        ws.cell(1, 20 + i).alignment = ws.cell(2, 20 + i).alignment = center
    ws["X1"] = "Settings for the highest stats. Change a blue number and they follow. Nature does not affect HP."
    ws["X2"] = "One Pokémon has 510 EVs in all and one raised stat, so it cannot reach every column at once."
    ws["X1"].font = ws["X2"].font = font
    for r, (n, name, t1, t2, abil, base) in enumerate(stat_rows, 3):
        hp = 1 if name == "SHEDINJA" else f"=INT((2*F{r}+$U$2+INT($V$2/4))*$T$2/100)+$T$2+10"
        rest = [f"=INT((INT((2*{c}{r}+$U$2+INT($V$2/4))*$T$2/100)+5)*$W$2/100)" for c in "GHIJK"]
        for i, v in enumerate([n, name, t1, t2, abil, *base, f"=SUM(F{r}:K{r})", hp, *rest]):
            c = ws.cell(r, i + 1, v)
            c.font = font
            if i == 0 or i > 4:
                c.alignment = center
    last = 2 + len(stat_rows)
    ws.auto_filter.ref = f"A2:R{last}"
    ws.freeze_panes = "C3"
    ws["A2"].comment = Comment("Source: Project Ditto's src/data/pokemon/species_info.h, read by tools/ditto/export_dex_sheet.py", "Project Ditto")
    for i, w in enumerate((6, 14, 10, 10, 28, *(9,) * 6, 9, *(9,) * 6, 3, *(10,) * 4)):
        ws.column_dimensions[col(i + 1)].width = w
    wl = wb.create_sheet("Locations")
    wl.append(["No.", "Name", "Region", "Place", "Method", "Morning", "Day", "Night", "Lowest Lv", "Highest Lv", "Notes"])
    for row in rows:
        wl.append([v if v != "" else None for v in (*row[:5], *(None if s is None else s / 100 for s in row[5:8]), *row[8:])])
    for r in wl.iter_rows(min_row=2):
        for i, c in enumerate(r):
            c.font = font
            if i == 0 or 5 <= i <= 9:
                c.alignment = center
            if 5 <= i <= 7:
                c.number_format = '0%;-0%;"-"'
    wl.auto_filter.ref = f"A1:K{len(rows) + 1}"
    wl.freeze_panes = "C2"
    wl["A1"].comment = Comment("Source: Project Ditto's encounter tables and map scripts, read by tools/ditto/export_dex_sheet.py. "
                               "Chances are the share of encounters by that method; morning is 4:00 to 9:59, day 10:00 to 17:59, night 18:00 to 3:59.", "Project Ditto")
    for i, w in enumerate((6, 14, 10, 26, 22, 10, 10, 10, 11, 11, 44)):
        wl.column_dimensions[col(i + 1)].width = w
    for sheet, top in ((ws, 2), (wl, 1)):
        for r in range(1, top + 1):
            for c in sheet[r][:18]:
                c.font, c.fill, c.alignment = head, fill, center
    assert len(stat_rows) == len({r[0] for r in rows}) == 386
    wb.save(out)
    print(f"{len(stat_rows)} Pokemon, {len(rows)} location rows, {len({r[0] for r in rows})} species with a row: {out}")


if __name__ == "__main__":
    write(sys.argv[1] if len(sys.argv) > 1 else str(REPO / "build/ditto-dex.xlsx"))
