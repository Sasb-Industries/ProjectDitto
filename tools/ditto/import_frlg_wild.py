#!/usr/bin/env python3
"""Import Kanto's wild Pokemon from a pret/pokefirered checkout.

Usage:
    python3 tools/ditto/import_frlg_wild.py /path/to/pokefirered [--summary]

Reads FireRed's src/data/wild_encounters.json and writes the Kanto mainland's tables
into this repo's src/data/wild_encounters.json. --summary also prints, per story stage,
the maps, species and levels written.

Rules (design calls already made; change them here, not by hand in the JSON):

* Scope: land, water, rock-smash and fishing tables of every Kanto mainland and Sevii
  Islands map that has them in FireRed. Altering Cave uses its first table. Map names follow tools/ditto/import_frlg.py (Kanto_SafariZone_North and
  Kanto_VictoryRoad_1F are renamed there to avoid clashing with Hoenn).
* Both versions: FireRed keeps separate FireRed and LeafGreen tables. They are merged so
  both games' exclusives appear in this single game. FireRed's table is the base. Each
  LeafGreen species that the FireRed table lacks takes some of the slots it holds in the
  LeafGreen table: of those slots, by encounter rate from high to low, FireRed keeps the
  first, LeafGreen the second, FireRed the third and so on, so FireRed keeps the
  higher-rate slot of each pair and the LeafGreen species gets the lower. If that would
  leave either species with no slot (two exclusives in one slot, like Victory Road's Arbok
  and Sandslash), the maps with that pair take turns in FireRed's table order: the first
  keeps FireRed's species, the next gets LeafGreen's, and so on (Victory Road 1F Arbok,
  2F Sandslash, 3F Arbok). A pair on one map only puts the LeafGreen species in the
  lowest-rate slot of a species holding two or more. Fishing tables are merged per rod;
  whether a species survives counts all three rods.
* Levels come from tools/ditto/kanto_levels.py, never from FireRed. Each table's original
  levels (FireRed and LeafGreen together) are scaled linearly into the map's stage range,
  so a table keeps its own spread (the Old Rod stays below the Super Rod).
* Evolution: a wild Pokemon far above its evolution level looks wrong, but base forms must
  stay catchable. In each table (each rod, for fishing), for a species with a plain level-up
  evolution (EVO_LEVEL in src/data/pokemon/evolution.h) at or below a slot's new minimum
  level: the lower-rate half of its slots (rounded down) keep the base form; with three
  or more slots the next one takes the middle form of a three-stage line; every
  higher-rate slot takes the most evolved form its minimum level allows. Species with
  one slot are unchanged. (Species in NEVER_EVOLVE are exempt: Magikarp stays Magikarp.)
  Graveler, Machoke, Haunter and Kadabra evolve here only if tools/ditto/trade_evolutions.py's
  may_evolve() says the family can be caught elsewhere.
  The evolved forms are the only species added beyond what FireRed and LeafGreen had on a
  map; no other Gen 2/3 placement happens here (that is a later design pass).
* Only Gen 1-3 species constants that exist in this repo; anything else stops the import.
* Safari Zone tables are imported as ordinary tables. The Kanto Safari Zone mechanic
  (balls, bait, step limit) is not ported yet, so they are normal wild battles for now.
* Land, water and rock-smash encounter rates are scaled by 2880/1600 (each engine's
  MAX_ENCOUNTER_RATE), so a step has the same chance of an encounter as in FireRed
  (Route 1's 21 becomes 38; FireRed's surfing 2 becomes Emerald's usual 4). FireRed's
  rising chance after encounter-free steps is not ported.
* The encounter slot layout is the same in both engines (12 land, 5 water, 5 rock smash,
  10 fishing in old/good/super rod groups 2/3/5, same rates); the import checks this.

Ownership and re-running: every entry this tool writes has a base_label starting with
"gKanto_" and sits at the end of gWildMonHeaders. Re-running removes all gKanto_ entries
and writes them again, so it is otherwise a no-op; Hoenn and Johto entries are never
touched. Do not hand-edit gKanto_ entries (or name a hand-made table gKanto_*): change
this file or kanto_levels.py and re-run. (A marker key would be dropped when Porymap
saves the file; base_label survives.)

Engine notes: GetCurrentMapWildMonHeaderId() walks gWildMonHeaders with a u16 index up to
the MAP_UNDEFINED terminator the template adds, so 124 + 66 headers is fine. Altering
Cave's tables are found by offset from its own header, so Kanto entries go after all
Hoenn ones. The Pokedex area screen only draws Hoenn map groups, so Kanto entries do not
show there; the roamer and Feebas code do not scan this table; match call only looks up
Hoenn rematch maps.
"""
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import import_frlg  # noqa: E402
import kanto_levels  # noqa: E402
from trade_evolutions import LEVEL_SOURCES, may_evolve, original_method  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
WILD_JSON = REPO / "src/data/wild_encounters.json"
LABEL_PREFIX = "gKanto_"
TYPES = ["land_mons", "water_mons", "rock_smash_mons", "fishing_mons"]
SLOTS = {"land_mons": 12, "water_mons": 5, "rock_smash_mons": 5, "fishing_mons": 10}
FR_TO_EM_RATE = 2880 / 1600  # MAX_ENCOUNTER_RATE in each engine
MAX_SPECIES = 411  # SPECIES_CHIMECHO; 252-276 are the unused SPECIES_OLD_UNOWN_* slots


# ------------------------------------------------------------------ repo data

def load_species():
    out = {}
    for name, val in re.findall(r"^#define\s+(SPECIES_\w+)\s+(\d+)\s*$",
                                (REPO / "include/constants/species.h").read_text(), re.M):
        v = int(val)
        if 1 <= v <= MAX_SPECIES and not name.startswith("SPECIES_OLD_UNOWN"):
            out[name] = v
    return out


def load_level_evolutions():
    """species -> (level, evolved species), for species whose only level-up evolution is
    a plain EVO_LEVEL."""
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


def kanto_map_ids():
    """FireRed map id -> (our map name, our map id), for the imported mainland maps."""
    ours = set(json.loads((REPO / "tools/ditto/import_frlg.manifest.json").read_text())["maps"])
    out = {}
    for name in ours:
        out[name] = json.loads((REPO / "data/maps" / name / "map.json").read_text())["id"]
    return ours, out


# ------------------------------------------------------------------ merging

def groups_for(etype, fields):
    if etype == "fishing_mons":
        return list(fields[etype]["groups"].values())
    return [list(range(SLOTS[etype]))]


def merge_versions(fr, lg, rates, groups, turn, log):
    """FireRed's slots with LeafGreen-only species worked in (see the module docstring).
    turn(fr_species, lg_species) settles a pair of exclusives that cannot share: True gives
    the slot to LeafGreen's species, False keeps FireRed's, None means no other map has
    the pair, so the LeafGreen species borrows a slot of a repeated species instead."""
    merged = [dict(s) for s in fr]
    everywhere = [i for idx in groups for i in idx]

    def count():
        return Counter(merged[i]["species"] for i in everywhere)

    for idx in groups:
        fr_set = {fr[i]["species"] for i in idx}
        lg_only = []
        for i in idx:
            s = lg[i]["species"]
            if s not in fr_set and s not in lg_only:
                lg_only.append(s)
        for s in lg_only:
            slots = sorted((i for i in idx if lg[i]["species"] == s), key=lambda i: (-rates[i], i))
            take = slots[1::2]
            left = count()
            for i in take:
                left[merged[i]["species"]] -= 1
            if not take or any(left[merged[i]["species"]] == 0 for i in take):
                # The species cannot share: a slot each would erase one of them.
                i = slots[-1]
                decision = turn(merged[i]["species"], s)
                if decision is False:
                    continue
                if decision is None:
                    spare = [j for j in idx if count()[merged[j]["species"]] > 1]
                    if not spare:
                        log.append(f"no slot for {s}")
                        continue
                    i = min(spare, key=lambda j: (rates[j], -j))
                take = [i]
            for i in take:
                merged[i] = dict(lg[i])
                merged[i]["species"] = s
    return merged


# Species that stay in their base form in the wild whatever the level.
# Magikarp: Old Rods should hook Magikarp, not Gyarados.
NEVER_EVOLVE = {"SPECIES_MAGIKARP"}


def evolve(mons, rates, groups, evos, map_id):
    """Apply the evolution rule (see the module docstring) to already-levelled slots."""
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
            slots.sort(key=lambda i: (rates[i], -i))  # lowest rate first; later slot first on ties
            n_base = len(slots) // 2
            for n, i in enumerate(slots):
                if n < n_base:
                    continue
                chain = line(species, mons[i]["min_level"])
                if len(chain) == 1:
                    continue
                if n == n_base and len(slots) >= 3 and len(chain) == 3:
                    out[i]["species"] = chain[1]
                else:
                    out[i]["species"] = chain[-1]
    return out


def emerald_rate(fr_rate):
    """FireRed rolls a step's encounter chance out of 1600, Emerald out of 2880, both as
    rate * 16. Scale so a step has FireRed's chance. (FireRed also raises the chance a
    little after every step without an encounter; that is not ported.)"""
    return max(1, round(fr_rate * FR_TO_EM_RATE))


# ------------------------------------------------------------------ main

def build(frlg):
    species_ok = load_species()
    evos = load_level_evolutions()
    ours, our_id = kanto_map_ids()

    fr_json = json.loads((frlg / "src/data/wild_encounters.json").read_text())
    em_json = json.loads(WILD_JSON.read_text())
    fr_group = fr_json["wild_encounter_groups"][0]
    em_group = next(g for g in em_json["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")
    fields = {f["type"]: f for f in fr_group["fields"]}
    # Project Ditto's optional time-of-day fields (Johto only) are not part of the comparison.
    em_fields = [f for f in em_group["fields"] if f["type"] in fields]
    if fr_group["fields"] != em_fields:
        raise SystemExit("FireRed's and Emerald's encounter slot layouts differ; the merge assumes they match")
    rates = {t: fields[t]["encounter_rates"] for t in TYPES}

    fr_names = {}
    for p in (frlg / "data/maps").glob("*/map.json"):
        m = json.loads(p.read_text())
        fr_names[m["id"]] = m["name"]

    tables = {}  # FireRed map id -> {"FireRed": entry, "LeafGreen": entry}
    order = []
    for e in fr_group["encounters"]:
        version = e["base_label"].rsplit("_", 1)[1]
        if e["map"] not in tables:
            order.append(e["map"])
        # Altering Cave has one table per Mystery Gift setting (cut); the first is used.
        tables.setdefault(e["map"], {}).setdefault(version, e)

    def run(turn_for, order):
        entries, report, log = [], [], []
        seen_species, skipped = set(), []
        for fr_map in order:
            name = fr_names[fr_map]
            ours_name = name if name in ours else f"Kanto_{name}" if f"Kanto_{name}" in ours else None
            if ours_name is None:
                skipped.append(name)
                continue
            stage = kanto_levels.stage_of(ours_name)
            lo_hi = kanto_levels.wild_range(stage)
            if lo_hi is None:
                raise SystemExit(f"{ours_name} has wild Pokemon in FireRed but stage {stage} has no wild levels")
            fr, lg = tables[fr_map]["FireRed"], tables[fr_map]["LeafGreen"]
            label = LABEL_PREFIX + (ours_name[len("Kanto_"):] if ours_name.startswith("Kanto_") else ours_name)
            entry = {"map": our_id[ours_name], "base_label": label}
            for t in TYPES:
                if (t in fr) != (t in lg):
                    raise SystemExit(f"{name}: {t} only in one version")
                if t not in fr:
                    continue
                fmons, lmons = fr[t]["mons"], lg[t]["mons"]
                if len(fmons) != SLOTS[t] or len(lmons) != SLOTS[t]:
                    raise SystemExit(f"{name}: {t} has an unexpected slot count")
                for s in fmons + lmons:
                    seen_species.add(s["species"])
                groups = groups_for(t, fields)
                mlog = []
                mons = merge_versions(fmons, lmons, rates[t], groups, turn_for(ours_name), mlog)
                log += [f"{ours_name} {t}: {x}" for x in mlog]
                tlo = min(s["min_level"] for s in fmons + lmons)
                thi = max(s["max_level"] for s in fmons + lmons)
                for s in mons:
                    s["min_level"], s["max_level"] = kanto_levels.scale_range(
                        s["min_level"], s["max_level"], tlo, thi, *lo_hi)
                mons = evolve(mons, rates[t], groups, evos, our_id[ours_name])
                for s in mons:
                    if s["species"] not in species_ok:
                        raise SystemExit(f"{ours_name} {t}: {s['species']} is not a Gen 1-3 species in this repo")
                mons = [{"min_level": s["min_level"], "max_level": s["max_level"], "species": s["species"]}
                        for s in mons]
                rate = fr[t]["encounter_rate"]
                if t != "fishing_mons":  # neither engine reads a fishing table's rate
                    rate = emerald_rate(rate)
                entry[t] = {"encounter_rate": rate, "mons": mons}
            entries.append(entry)
            report.append((stage, ours_name, entry))
        return entries, report, log, seen_species, skipped

    # Pass 1 finds the pairs of exclusives that cannot share a slot, and on which maps;
    # pass 2 lets those maps take turns (first map FireRed's species, next LeafGreen's, ...).
    chosen, fr_maps, _, _ = import_frlg.choose_maps(frlg)
    sevii_fr = import_frlg.sevii_names(chosen)
    main_order = [m for m in order if fr_names[m] not in sevii_fr]
    sevii_order = [m for m in order if fr_names[m] in sevii_fr]
    pairs = defaultdict(list)

    def record(map_name):
        def turn(fr_species, lg_species):
            if map_name not in pairs[(fr_species, lg_species)]:
                pairs[(fr_species, lg_species)].append(map_name)
            return False
        return turn

    def alternate(map_name):
        def turn(fr_species, lg_species):
            maps = pairs[(fr_species, lg_species)]
            if len(maps) < 2 or map_name not in maps:
                return None
            return maps.index(map_name) % 2 == 1
        return turn

    # The mainland and Sevii are settled separately, so Sevii maps never change the
    # turns the mainland's maps take.
    entries, report, log, seen_species, skipped = [], [], [], set(), []
    for part in (main_order, sevii_order):
        pairs.clear()
        run(record, part)
        e, r, l, seen, skip = run(alternate, part)
        entries += e
        report += r
        log += l
        seen_species |= seen
        skipped += skip
    return em_json, em_group, entries, report, log, seen_species, skipped


def write(em_json, em_group, entries):
    """Replace the gKanto_ entries of gWildMonHeaders, touching no other text in the file."""
    text = WILD_JSON.read_text()

    def body(encs):
        inner = ",\n".join("        " + json.dumps(e, indent=2).replace("\n", "\n        ") for e in encs)
        return '      "encounters": [\n' + inner + "\n      ]\n"

    old = body(em_group["encounters"])
    if old not in text:
        raise SystemExit("could not find gWildMonHeaders' encounter list in the expected layout")
    # Johto's entries (import_crystal_wild.py) stay after Kanto's, so the two tools' run order does not matter.
    rest = [e for e in em_group["encounters"] if not e["base_label"].startswith(LABEL_PREFIX)]
    keep = [e for e in rest if not e["base_label"].startswith("gJohto_")]
    johto = [e for e in rest if e["base_label"].startswith("gJohto_")]
    new = body(keep + entries + johto)
    text = text.replace(old, new, 1)
    json.loads(text)  # still valid
    WILD_JSON.write_text(text)
    return len(keep)


def summary(report, seen_species):
    by_stage = defaultdict(list)
    for stage, name, entry in report:
        by_stage[stage].append((name, entry))
    final = set()
    for stage in kanto_levels.STAGES:
        if stage not in by_stage:
            continue
        print(f"\n== {stage}  wild {kanto_levels.wild_range(stage)}")
        for name, entry in by_stage[stage]:
            parts = []
            for t in TYPES:
                if t not in entry:
                    continue
                lv = Counter()
                lo = min(s["min_level"] for s in entry[t]["mons"])
                hi = max(s["max_level"] for s in entry[t]["mons"])
                for i, s in enumerate(entry[t]["mons"]):
                    lv[s["species"][8:].title()] += 1
                    final.add(s["species"])
                parts.append(f"{t.split('_mons')[0]} {lo}-{hi}: " + ", ".join(lv))
            print(f"  {name}")
            for p in parts:
                print(f"      {p}")
    lost = sorted(seen_species - final)
    print(f"\n{len(report)} maps, {len(final)} species")
    print("FireRed/LeafGreen mainland species with no wild slot here:", lost or "none")


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 1:
        raise SystemExit(__doc__)
    frlg = Path(args[0]).resolve()
    em_json, em_group, entries, report, log, seen, skipped = build(frlg)
    kept = write(em_json, em_group, entries)
    species = {s["species"] for e in entries for t in TYPES if t in e for s in e[t]["mons"]}
    print(f"Kanto wild tables: {len(entries)} maps, {len(species)} species "
          f"(kept {kept} other headers; skipped {len(skipped)} non-mainland FireRed maps)")
    for line in log:
        print("  warning:", line)
    if "--summary" in sys.argv:
        summary(report, seen)


if __name__ == "__main__":
    main()
