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
* Day and night (DAY_NIGHT below; Sasha, 2026-12-29): on most of the first visit's routes, in
  Viridian Forest and on two floors of Mt. Moon, the grass or cave table is replaced, last of all, by a hand-made
  one for the morning and day and another for the night (land_mons_night), given as species and
  chance. Levels stay the slot's own, raised only where a species does not exist that young.
  Every family FireRed and LeafGreen had there must be in one of the two.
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
from itertools import combinations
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

# (maps, by day and in the morning, at night); see "Day and night" above. Chances add up to 100.
DAY_NIGHT = [
    (["Route1"],
     "PIDGEOTTO 20 RATICATE 20 PIDGEY 10 RATTATA 10 NIDORAN_F 10 NIDORAN_M 10 MANKEY 10 DODUO 5 LEDIAN 5",
     "HOOTHOOT 20 RATICATE 20 RATTATA 10 NOCTOWL 10 ODDISH 10 VENONAT 10 MEOWTH 10 GASTLY 5 CLEFAIRY 5"),
    (["Route2"],
     "PIDGEOTTO 20 RATICATE 20 PIDGEY 10 RATTATA 10 BUTTERFREE 10 BEEDRILL 10 CATERPIE 5 WEEDLE 5 NIDORAN_F 5 NIDORAN_M 5",
     "RATICATE 20 HOOTHOOT 20 RATTATA 10 SPINARAK 10 VENONAT 10 NOCTOWL 10 ODDISH 10 ARIADOS 5 GASTLY 5"),
    (["ViridianForest"],
     "BUTTERFREE 20 BEEDRILL 20 CATERPIE 10 WEEDLE 10 METAPOD 10 KAKUNA 10 PIKACHU 10 PIDGEOTTO 5 PARAS 5",
     "SPINARAK 20 VENONAT 20 ODDISH 10 ARIADOS 10 PARAS 10 METAPOD 10 KAKUNA 10 PIKACHU 5 GASTLY 5"),
    (["Route22"],
     "MANKEY 20 RATICATE 20 NIDORAN_F 10 NIDORAN_M 10 PRIMEAPE 10 RATTATA 10 SPEAROW 10 FEAROW 5 PONYTA 5",
     "RATICATE 20 HOOTHOOT 20 RATTATA 10 MEOWTH 10 POLIWAG 10 ZUBAT 10 EKANS 10 NOCTOWL 5 HOUNDOUR 5"),
    (["Route3"],
     "FEAROW 20 PIDGEOTTO 20 JIGGLYPUFF 10 MANKEY 10 NIDORINO 10 SPEAROW 10 NIDORAN_M 5 NIDORAN_F 5 PIDGEY 5 NIDORINA 5",
     "JIGGLYPUFF 20 GOLBAT 20 ZUBAT 10 NOCTOWL 10 NIDORINO 10 NIDORINA 10 MEOWTH 10 CLEFAIRY 5 HOUNDOUR 5"),
    (["Route4"],
     "FEAROW 20 RATICATE 20 SPEAROW 10 SANDSHREW 10 SANDSLASH 10 MANKEY 10 PRIMEAPE 10 RATTATA 5 EKANS 5",
     "RATICATE 20 GOLBAT 20 EKANS 10 ARBOK 10 CLEFAIRY 10 ZUBAT 10 CUBONE 10 RATTATA 5 MURKROW 5"),
    (["Route24", "Route25"],
     "PIDGEOT 20 BELLSPROUT 20 CATERPIE 10 WEEDLE 10 BUTTERFREE 10 BEEDRILL 10 PIDGEY 10 ABRA 5 METAPOD 5",
     "VENONAT 20 GLOOM 20 ODDISH 10 KADABRA 10 VENOMOTH 10 NOCTOWL 10 POLIWHIRL 10 ABRA 5 KAKUNA 5"),
    (["Route5", "Route6"],
     "PIDGEOT 20 PERSIAN 20 BELLSPROUT 10 MEOWTH 10 PIDGEOTTO 10 JIGGLYPUFF 10 MANKEY 10 PIDGEY 5 GROWLITHE 5",
     "PERSIAN 20 GLOOM 20 ODDISH 10 MEOWTH 10 NOCTOWL 10 VENONAT 10 DROWZEE 10 VULPIX 5 MURKROW 5"),
    (["Route11"],
     "FEAROW 20 SANDSLASH 20 SANDSHREW 10 SPEAROW 10 ARBOK 10 RATICATE 10 DROWZEE 10 MAGNEMITE 5 MR_MIME 5",
     "HYPNO 20 ARBOK 20 DROWZEE 10 EKANS 10 RATICATE 10 NOCTOWL 10 GOLBAT 10 HAUNTER 5 HOUNDOOM 5"),
    (["Route9"],
     "FEAROW 20 RATICATE 20 SANDSLASH 10 SPEAROW 10 PRIMEAPE 10 NIDORINO 10 NIDORINA 10 SANDSHREW 5 RATTATA 5",
     "ARBOK 20 RATICATE 20 GOLBAT 10 EKANS 10 MAROWAK 10 VENOMOTH 10 NOCTOWL 10 CUBONE 5 HAUNTER 5"),
    (["Route10"],
     "FEAROW 20 ELECTRODE 20 VOLTORB 10 MAGNEMITE 10 SANDSLASH 10 SPEAROW 10 MAGNETON 10 SANDSHREW 5 ELECTABUZZ 5",
     "ELECTRODE 20 ARBOK 20 VOLTORB 10 MAGNETON 10 GOLBAT 10 EKANS 10 NOCTOWL 10 ELECTABUZZ 10"),
    (["Route7"],
     "PIDGEOT 20 GROWLITHE 20 BELLSPROUT 10 PIDGEY 10 PERSIAN 10 MEOWTH 10 WEEPINBELL 10 VULPIX 5 JIGGLYPUFF 5",
     "VULPIX 30 PERSIAN 20 GLOOM 10 ODDISH 10 MEOWTH 10 NOCTOWL 10 HAUNTER 5 MURKROW 5"),
    (["Route8"],
     "GROWLITHE 20 PIDGEOT 20 SANDSLASH 10 PIDGEY 10 PERSIAN 10 MEOWTH 10 KADABRA 10 VULPIX 5 SANDSHREW 5",
     "VULPIX 20 ARBOK 20 HAUNTER 10 PERSIAN 10 MEOWTH 10 GASTLY 10 NOCTOWL 10 EKANS 5 HOUNDOOM 5"),
    (["Route12", "Route13"],
     "PIDGEOT 20 WEEPINBELL 20 BELLSPROUT 10 PIDGEY 10 FARFETCHD 10 SLOWPOKE 10 PIDGEOTTO 10 DITTO 5 POLIWAG 5",
     "VENOMOTH 20 GLOOM 20 VENONAT 10 ODDISH 10 NOCTOWL 10 POLIWHIRL 10 QUAGSIRE 10 HAUNTER 5 DITTO 5"),
    (["Route14", "Route15"],
     "PIDGEOT 20 WEEPINBELL 20 BELLSPROUT 10 PIDGEY 10 DITTO 10 NIDORINO 10 NIDORINA 10 PIDGEOTTO 5 BUTTERFREE 5",
     "VENOMOTH 20 GLOOM 20 VENONAT 10 ODDISH 10 DITTO 10 NOCTOWL 10 HYPNO 10 HAUNTER 5 ARIADOS 5"),
    (["Route16", "Route17", "Route18"],
     "DODRIO 20 FEAROW 20 DODUO 10 SPEAROW 10 RATICATE 10 PONYTA 10 RAPIDASH 10 GRIMER 5 RATTATA 5",
     "RATICATE 20 MUK 20 GRIMER 10 RATTATA 10 MURKROW 10 HOUNDOOM 10 WEEZING 10 KOFFING 5 HAUNTER 5"),
    (["MtMoon_1F", "MtMoon_B2F"],
     "GOLBAT 20 GRAVELER 20 ZUBAT 10 GEODUDE 10 PARASECT 10 PARAS 10 SANDSHREW 10 CLEFAIRY 5 ONIX 5",
     "CLEFAIRY 30 GOLBAT 20 GRAVELER 10 GEODUDE 10 ZUBAT 10 PARASECT 10 PARAS 5 ONIX 5"),
]


def day_night_mons(spec, base, rates, evos):
    """The 12 slots for "SPECIES chance ..." with the levels of the slots in base."""
    words = spec.split()
    chances = [("SPECIES_" + s, int(c)) for s, c in zip(words[::2], words[1::2])]
    chances.sort(key=lambda x: -x[1])
    grown_at = {to: level for level, to in evos.values()}
    # the slots, in the units the tables are written in: the last four pair up to 5% each
    units = [([i], rates[i]) for i in range(8)] + [([8, 10], rates[8] + rates[10]), ([9, 11], rates[9] + rates[11])]
    top = max(m["max_level"] for m in base)

    def place(n, free):
        if n == len(chances):
            return [] if not free else None
        for size in range(1, 4):
            for pick in combinations(free, size):
                if sum(units[u][1] for u in pick) == chances[n][1]:
                    rest = place(n + 1, [u for u in free if u not in pick])
                    if rest is not None:
                        return [(chances[n][0], pick)] + rest
        return None

    placed = place(0, list(range(len(units))))
    if placed is None:
        raise SystemExit(f"DAY_NIGHT: these chances do not fit the slots: {spec}")
    out = [None] * len(base)
    for species, pick in placed:
        youngest = grown_at.get(species, 1)
        if youngest > top:
            raise SystemExit(f"DAY_NIGHT: {species} does not exist at level {top}")
        for u in pick:
            for i in units[u][0]:
                lo = max(base[i]["min_level"], youngest)
                out[i] = {"min_level": lo, "max_level": max(base[i]["max_level"], lo), "species": species}
    return out


def apply_day_night(entries, our_names, rates, evos, species_ok):
    before = {to: frm for frm, (_, to) in evos.items()}

    def family(species):
        while species in before:
            species = before[species]
        return species

    by_name = {our_names[e["map"]]: e for e in entries}
    for maps, day, night in DAY_NIGHT:
        for name in maps:
            entry = by_name[name]
            base = entry["land_mons"]
            tables = [day_night_mons(spec, base["mons"], rates["land_mons"], evos) for spec in (day, night)]
            now = {m["species"] for t in tables for m in t}
            if now - set(species_ok):
                raise SystemExit(f"DAY_NIGHT {name}: unknown species {now - set(species_ok)}")
            lost = {family(m["species"]) for m in base["mons"]} - {family(s) for s in now}
            if lost:
                raise SystemExit(f"DAY_NIGHT {name}: {sorted(lost)} would be gone from the map")
            entry["land_mons"] = {"encounter_rate": base["encounter_rate"], "mons": tables[0]}
            entry["land_mons_night"] = {"encounter_rate": base["encounter_rate"], "mons": tables[1]}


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
    apply_day_night(entries, {our_id[n]: n for n in ours}, rates, evos, species_ok)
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
            for t in TYPES + ["land_mons_night"]:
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
    species = {s["species"] for e in entries for t in TYPES + ["land_mons_night"] if t in e for s in e[t]["mons"]}
    print(f"Kanto wild tables: {len(entries)} maps, {len(species)} species "
          f"(kept {kept} other headers; skipped {len(skipped)} non-mainland FireRed maps)")
    for line in log:
        print("  warning:", line)
    if "--summary" in sys.argv:
        summary(report, seen)


if __name__ == "__main__":
    main()
