#!/usr/bin/env python3
"""Levels for late Hoenn (leg 5, the return: badges 6-8, the weather crisis and the league).

Writes src/data/trainer_parties.h, the Hoenn entries of src/data/wild_encounters.json and
Steven's partner team in src/battle_tower.c. The levels are FIRST DRAFTS for Sasha: tune
STAGES and BOSSES here and re-run (a second run changes nothing).

    python3 tools/ditto/hoenn_levels.py            # write
    python3 tools/ditto/hoenn_levels.py --summary  # write, and print every late party and table
    python3 tools/ditto/hoenn_levels.py --check    # every late map with trainers or wild data has a stage

The Emerald originals (levels, species, moves) are kept in hoenn_levels.original.json the
first time a party or table is touched; every run computes from that snapshot, never from
the current files. A map that can be visited before the return keeps Emerald's levels
(tools/ditto/check_hoenn_reach.py says which), except the wild tables in EARLY_MAP_WILD and the few trainers in EARLY_MAP_TRAINERS,
who stand where only the return can go.

Species evolve by the Kanto tools' rules: wild slots as import_frlg_wild.py (half the slots of
a species with two or more evolve), trainers as import_frlg_trainers.py. Graveler, Machoke,
Haunter and Kadabra evolve only where trade_evolutions.may_evolve() allows it. A boss only evolves a
Pokemon if the team has no member of the evolved species already, to keep Emerald's team.
"""
import json
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_hoenn_reach as H  # noqa: E402
import import_frlg_trainers as T  # noqa: E402
import import_frlg_wild as W  # noqa: E402
import kanto_levels  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
PARTIES = REPO / "src/data/trainer_parties.h"
WILD = REPO / "src/data/wild_encounters.json"
TOWER = REPO / "src/battle_tower.c"
SNAPSHOT = Path(__file__).resolve().parent / "hoenn_levels.original.json"
CAP = 90                      # nothing here goes above the league
MAX_SPREAD = 3                # an ordinary party's lowest is at most this far below its top
BOSS_SPREAD = 4

# stage: (wild band), (ordinary trainers' band), the stage's gym ace (None: no gym). In story order.
STAGES = {
    "fortree":      ((78, 79), (78, 79), 80),
    "mt_pyre":      ((78, 80), (78, 80), None),
    "lilycove":     ((82, 84), (83, 85), None),
    "mossdeep":     ((83, 85), (84, 86), 86),
    "seafloor":     ((84, 86), (85, 87), 88),
    "east_sea":     ((84, 86), (85, 87), None),
    "victory_road": ((86, 88), (87, 89), None),
    "league":       (None, (87, 89), 90),
    "postgame":     ((86, 90), (87, 90), None),   # after the credits
}

# Maps of each stage (folder names; * matches interiors). Anything not listed keeps Emerald's levels.
STAGE_MAPS = {
    "fortree": ["Route119", "Route119_*", "Route120", "FortreeCity", "FortreeCity_*"],
    # Magma Hideout is opened by the Magma Emblem from Mt. Pyre, on a mountain reached early.
    "mt_pyre": ["Route121", "Route121_*", "Route122", "SafariZone_*", "MtPyre_*", "MagmaHideout_*"],
    "lilycove": ["LilycoveCity", "LilycoveCity_*", "AquaHideout_*", "Route124", "Route124_*",
                 "Underwater_Route124"],
    "mossdeep": ["MossdeepCity", "MossdeepCity_*", "Route125", "Route126", "Route127", "ShoalCave_*",
                 "Underwater_Route105", "Underwater_Route125", "Underwater_Route126", "Underwater_Route127",
                 "AbandonedShip_HiddenFloor*"],
    "seafloor": ["Route128", "SeafloorCavern_*", "SootopolisCity", "SootopolisCity_*", "CaveOfOrigin_*",
                 "SkyPillar_*", "Underwater_Route128", "Underwater_SeafloorCavern", "Underwater_SootopolisCity",
                 "Route110_TrickHousePuzzle6"],   # opens with the 7th badge
    "east_sea": ["Route129", "Route130", "Route131", "Route132", "Route133", "PacifidlogTown",
                 "PacifidlogTown_*", "SealedChamber_*", "Underwater_Route129", "Underwater_Route134",
                 "Underwater_SealedChamber"],
    "victory_road": ["VictoryRoad_*", "EverGrandeCity", "Route110_TrickHousePuzzle7"],  # 8th badge
    "league": ["EverGrandeCity_*"],
    "postgame": ["MeteorFalls_StevensCave", "SSTidal*", "MarineCave_*", "TerraCave_*", "Underwater_MarineCave",
                 "ArtisanCave_*", "Route110_TrickHousePuzzle8"],
}

# Trainers on maps (partly) reached early who stand where only the return can go, or whom the
# story only brings out then. Their map's wild table stays early.
EARLY_MAP_TRAINERS = {
    "mt_pyre": ["WENDY", "BRAXTON", "CAMERON_1", "JACKI_1", "KINDRA", "JONAS", "KAYLEY", "ED", "FERNANDO_1",
                "ALBERTO", "FREDRICK"],                                  # eastern Route 123
    "east_sea": ["JACK", "LAUREL", "AARON", "ALEX", "HITOSHI", "MARLEY", "KELVIN", "REYNA", "HUDSON"],  # Route 134
}

# Wild tables of maps reached early that get a late stage all the same (decided 2026-12-21).
EARLY_MAP_WILD = {"Route123": "mt_pyre", "Route134": "east_sea"}
# Bosses above CAP.
BOSS_CAPS = {"STEVEN": 95}

# Bosses: trainer -> (stage, level of the strongest Pokemon). Emerald's team, raised.
BOSSES = {
    "WINONA_1": ("fortree", 80),
    "TATE_AND_LIZA_1": ("mossdeep", 86),
    "JUAN_1": ("seafloor", 88),
    "SIDNEY": ("league", 87), "PHOEBE": ("league", 88), "GLACIA": ("league", 88), "DRAKE": ("league", 89),
    "WALLACE": ("league", 90),
    "SHELLY_WEATHER_INSTITUTE": ("fortree", 80),
    "TABITHA_MAGMA_HIDEOUT": ("mt_pyre", 80), "MAXIE_MAGMA_HIDEOUT": ("mt_pyre", 81),
    "MATT": ("lilycove", 85),
    "TABITHA_MOSSDEEP": ("mossdeep", 85), "MAXIE_MOSSDEEP": ("mossdeep", 87),
    "SHELLY_SEAFLOOR_CAVERN": ("seafloor", 87), "ARCHIE": ("seafloor", 88),
    "WALLY_VR_1": ("victory_road", 89),
    "STEVEN": ("postgame", 95),
    **{f"{r}_ROUTE_119_{s}": ("fortree", 80) for r in ("BRENDAN", "MAY") for s in ("TREECKO", "TORCHIC", "MUDKIP")},
    **{f"{r}_LILYCOVE_{s}": ("lilycove", 85) for r in ("BRENDAN", "MAY") for s in ("TREECKO", "TORCHIC", "MUDKIP")},
}
# Rematch teams outside gRematchTable: variant -> (base, rematches above it)
EXTRA_REMATCHES = {f"WALLY_VR_{i}": ("WALLY_VR_1", i - 1) for i in range(2, 6)}

# Boss moves that sit on the weak attack stat since the physical/special split:
# trainer -> {(species, Emerald's move): ours}. Rematch teams follow their base trainer.
BOSS_SWAPS = {
    "DIANNE": {("LANTURN", "EARTHQUAKE"): "SURF"},       # not a boss: she had a move Lanturn cannot learn
    "TATE_AND_LIZA_1": {("SOLROCK", "SOLAR_BEAM"): "ROCK_SLIDE"},
    "SIDNEY": {("CRAWDAUNT", "SURF"): "WATERFALL", ("ABSOL", "RAZOR_WIND"): "BODY_SLAM"},
    "STEVEN": {("AGGRON", "THUNDER"): "IRON_TAIL", ("ARMALDO", "WATER_PULSE"): "ROCK_SLIDE"},
}
STEVEN_PARTNER_LEVELS = [85, 86, 87]     # Metang, Skarmory, Aggron at the Space Center (battle_tower.c)
NEVER_WILD = ("BattlePyramid", "AlteringCave")
# The Trick House's first four puzzles open with badges 1 to 5, on the first leg.
EARLY_PUZZLES = tuple(f"Route110_TrickHousePuzzle{i}" for i in range(1, 6))


def floor_of(stage):
    """The lowest level a late trainer's Pokemon is given in a stage."""
    return 78 if stage in ("fortree", "mt_pyre") else 82


def die(msg):
    sys.exit("hoenn_levels: " + msg)


def stage_of(map_name):
    for stage, pats in STAGE_MAPS.items():
        if map_name in pats:
            return stage
    hits = [s for s, pats in STAGE_MAPS.items() if any(W_match(map_name, p) for p in pats if "*" in p)]
    if len(hits) > 1:
        die(f"{map_name}: several stages {hits}")
    return hits[0] if hits else None


def W_match(name, pat):
    return kanto_levels.fnmatchcase(name, pat)


def map_folders():
    """map id -> folder name, for Hoenn maps."""
    return {json.loads((REPO / "data/maps" / n / "map.json").read_text())["id"]: n for n in H.hoenn_names()}


def trainers():
    """{TRAINER_X without prefix: party symbol}"""
    text = (REPO / "src/data/trainers.h").read_text()
    out = {}
    for m in re.finditer(r"\[TRAINER_(\w+)\] =\s*\{(.*?)\n    \}", text, re.S):
        p = re.search(r"\b(sParty_\w+)\b", m[2])
        if p:
            out[m[1]] = p[1]
    return out


def rematches():
    """base trainer -> [variant, ...] from gRematchTable."""
    text = (REPO / "src/battle_setup.c").read_text()
    out = {}
    for m in re.finditer(r"REMATCH\(([^)]*)\)", text):
        names = [n.strip()[len("TRAINER_"):] for n in m[1].split(",")[:-1]]
        out[names[0]] = [n for n in dict.fromkeys(names[1:]) if n != names[0]]
    return out


def trainer_maps():
    """{trainer: map folder that starts the battle}, for trade_evolutions.may_evolve()."""
    out = {}
    for name in sorted(map_folders().values()):
        p = REPO / "data/maps" / name / "scripts.inc"
        if p.exists():
            for t in re.findall(r"trainerbattle\w*[ \t]+(?:TRAINER_BATTLE_\w+, )?TRAINER_(\w+)", p.read_text()):
                out.setdefault(t, name)
    return out


def late_trainers():
    """{trainer: stage} for every late trainer (the rematch teams are handled apart)."""
    out = {}
    for name in sorted(map_folders().values()):
        p = REPO / "data/maps" / name / "scripts.inc"
        stage = stage_of(name)
        if not stage or not p.exists():
            continue
        for t in re.findall(r"trainerbattle\w*[ \t]+(?:TRAINER_BATTLE_\w+, )?TRAINER_(\w+)", p.read_text()):
            out.setdefault(t, stage)
    for stage, names in EARLY_MAP_TRAINERS.items():
        for t in names:
            out[t] = stage
    for t, (stage, _) in BOSSES.items():
        out[t] = stage
    return out


# ------------------------------------------------------------------ parties

PARTY_RE = re.compile(r"(static const struct \w+ (sParty_\w+)\[\] = \{\n)(.*?)(\n\};)", re.S)
MON_RE = re.compile(r"\{\s*\.iv.*?\n    \}", re.S)


def parse_mon(text):
    mv = re.search(r"\.moves\s*=\s*\{(.*?)\}", text)
    return {"lvl": int(re.search(r"\.lvl\s*=\s*(\d+)", text)[1]),
            "species": re.search(r"\.species\s*=\s*(SPECIES_\w+)", text)[1],
            "moves": re.findall(r"MOVE_\w+", mv[1]) if mv else None}


def write_mon(text, mon):
    text = re.sub(r"(\.lvl\s*=\s*)\d+", lambda m: m[1] + str(mon["lvl"]), text)
    text = re.sub(r"(\.species\s*=\s*)SPECIES_\w+", lambda m: m[1] + mon["species"], text)
    if mon["moves"] is not None:
        text = re.sub(r"(\.moves\s*=\s*\{).*?(\})", lambda m: m[1] + ", ".join(mon["moves"]) + m[2], text)
    return text


def clamp(x, lo, hi):
    return max(lo, min(hi, x))


def build_party(dex, orig, top, spread, boss, floor, map_name, cap=CAP):
    """A party raised so that its strongest is `top`."""
    old_top = max(m["lvl"] for m in orig)
    out = []
    for m in orig:
        lvl = clamp(top - min(old_top - m["lvl"], spread), floor, cap)
        sp = T.evolve(dex, m["species"], lvl, False, map_name)
        if boss and sp != m["species"]:
            family = {sp}
            if any(o["species"] in family for o in orig) or any(o["species"] == sp for o in out):
                sp = m["species"]
        moves = m["moves"]
        if moves is not None:
            # leave a boss swap's move for swap_moves(), or it would be there twice
            avoid = {"MOVE_" + new for s in BOSS_SWAPS.values() for (species, old), new in s.items()
                     if "SPECIES_" + species == sp and "MOVE_" + old in moves}
            moves = T.update_moves(dex, m["species"], m["lvl"], sp, lvl, moves, avoid)
        out.append({"lvl": lvl, "species": sp, "moves": moves})
    return out


def swap_moves(party, trainer):
    for m in party:
        for (species, old), new in BOSS_SWAPS.get(trainer, {}).items():
            if m["species"] == "SPECIES_" + species and m["moves"]:
                m["moves"] = ["MOVE_" + new if mv == "MOVE_" + old else mv for mv in m["moves"]]
    return party


def plan_parties(dex, snapshot, current):
    party_of = trainers()
    where = trainer_maps()
    # Project Ditto's own trainers (trainer_parties_ditto.h) are levelled by hand.
    late = {t: s for t, s in late_trainers().items() if not party_of.get(t, "").startswith("sParty_Ditto")}
    missing = [t for t in late if t not in party_of]
    if missing:
        die(f"no party for {missing}")

    def original(t):
        sym = party_of[t]
        if sym not in snapshot["parties"]:
            snapshot["parties"][sym] = current[sym]
        return snapshot["parties"][sym]

    # the span of original top levels in each stage, to keep relative strength
    spans = {}
    for t, stage in late.items():
        if t not in BOSSES:
            tops = max(m["lvl"] for m in original(t))
            lo, hi = spans.get(stage, (tops, tops))
            spans[stage] = (min(lo, tops), max(hi, tops))

    result, tops = {}, {}
    for t, stage in late.items():
        orig = original(t)
        if t in BOSSES:
            top, spread, boss, floor = BOSSES[t][1], BOSS_SPREAD, True, floor_of(stage)
        else:
            old = max(m["lvl"] for m in orig)
            _, top = kanto_levels.scale_range(old, old, *spans[stage], *STAGES[stage][1])
            spread, boss, floor = MAX_SPREAD, False, floor_of(stage)
        result[party_of[t]] = swap_moves(build_party(dex, orig, top, spread, boss, floor, where.get(t),
                                                  BOSS_CAPS.get(t, CAP)), t)
        tops[t] = top

    pairs = {}
    table = rematches()
    for t in late:
        for i, v in enumerate(table.get(t, []), 1):
            pairs[v] = (t, i)
    pairs.update({v: b for v, b in EXTRA_REMATCHES.items() if b[0] in late})
    for v, (base, i) in pairs.items():
        if v in late or v not in party_of:
            continue
        top = min(CAP, tops[base] + i)
        boss = base in BOSSES
        result[party_of[v]] = swap_moves(build_party(dex, original(v), top, BOSS_SPREAD if boss else MAX_SPREAD,
                                                     boss, floor_of(late[base]), where.get(base)), base)
        tops[v] = top
    return result, tops, late


# ------------------------------------------------------------------ wild

def plan_wild(snapshot, data):
    folders = map_folders()
    group = data["wild_encounter_groups"][0]
    fields = {f["type"]: f for f in group["fields"]}
    evos = W.load_level_evolutions()
    done = []
    for e in group["encounters"]:
        label = e["base_label"]
        if label.startswith(("gKanto_", "gJohto_", "gSevii")):
            continue
        name = folders.get(e["map"])
        stage = name and (EARLY_MAP_WILD.get(name) or stage_of(name))
        if not stage or name.startswith(NEVER_WILD):
            continue
        band = STAGES[stage][0]
        if band is None:
            die(f"{name}: stage {stage} has no wild band")
        for etype in [k for k in e if k.endswith(("_mons", "_mons_morning", "_mons_night"))]:
            base = re.sub(r"_(morning|night)$", "", etype)
            key = f"{label}.{etype}"
            if key not in snapshot["wild"]:
                snapshot["wild"][key] = [dict(m) for m in e[etype]["mons"]]
            orig = snapshot["wild"][key]
            lo, hi = min(m["min_level"] for m in orig), max(m["max_level"] for m in orig)
            mons = []
            for m in orig:
                a, b = kanto_levels.scale_range(m["min_level"], m["max_level"], lo, hi, *band)
                mons.append({"min_level": a, "max_level": b, "species": m["species"]})
            rates = fields[base]["encounter_rates"]
            mons = W.evolve(mons, rates, W.groups_for(base, fields), evos, e["map"])
            e[etype]["mons"] = mons
        done.append((stage, name, label))
    return done


def wild_text(text, old_data, new_data):
    """Replace only the encounters that changed, keeping every other byte of the file."""
    def body(e):
        return "        " + json.dumps(e, indent=2).replace("\n", "\n        ")
    for old, new in zip(old_data["wild_encounter_groups"][0]["encounters"],
                        new_data["wild_encounter_groups"][0]["encounters"]):
        if old != new:
            if body(old) not in text:
                die(f"{old['base_label']}: not in the expected layout")
            text = text.replace(body(old), body(new), 1)
    json.loads(text)
    return text


# ------------------------------------------------------------------ main

def steven(text):
    start = text.index("sStevenMons[MULTI_PARTY_SIZE] =")
    end = text.index("\n};", start)
    levels = iter(STEVEN_PARTNER_LEVELS)
    block = re.sub(r"(\.level = )\d+", lambda m: m[1] + str(next(levels)), text[start:end])
    return text[:start] + block + text[end:]


def check():
    folders = map_folders()
    world = H.HoennWorld()
    reached = {world.maps[i].name for i in H.search(world).maps_reached()}
    bad = []
    wild = {folders.get(e["map"]) for e in json.loads(WILD.read_text())["wild_encounter_groups"][0]["encounters"]
            if not e["base_label"].startswith(("gKanto_", "gJohto_", "gSevii"))}
    for name in folders.values():
        p = REPO / "data/maps" / name / "scripts.inc"
        content = name in wild or (p.exists() and "trainerbattle" in p.read_text())
        if content and name not in reached and not stage_of(name) and not name.startswith(NEVER_WILD + ("TrainerHill",) + EARLY_PUZZLES):
            bad.append(f"{name}: only on the return, has trainers or wild Pokemon, no stage")
        stage = stage_of(name)
        if stage and name in reached and not name.startswith(("MagmaHideout", "Route110_TrickHouse")):
            bad.append(f"{name}: stage {stage}, but reachable before the return")
    print("\n".join(bad) or "every late map has a stage; no early map has one")
    return 1 if bad else 0


def main():
    if "--check" in sys.argv:
        sys.exit(check())
    snapshot = json.loads(SNAPSHOT.read_text()) if SNAPSHOT.exists() else {"parties": {}, "wild": {}}
    dex = T.Dex()

    text = PARTIES.read_text()
    current = {m[2]: [parse_mon(x) for x in MON_RE.findall(m[3])] for m in PARTY_RE.finditer(text)}
    plan, tops, late = plan_parties(dex, snapshot, current)

    def rewrite(m):
        if m[2] not in plan:
            return m[0]
        mons = iter(plan[m[2]])
        return m[1] + MON_RE.sub(lambda x: write_mon(x[0], next(mons)), m[3]) + m[4]
    new_parties = PARTY_RE.sub(rewrite, text)

    wild_raw = WILD.read_text()
    old_data, data = json.loads(wild_raw), json.loads(wild_raw)
    done = plan_wild(snapshot, data)

    PARTIES.write_text(new_parties)
    WILD.write_text(wild_text(wild_raw, old_data, data))
    TOWER.write_text(steven(TOWER.read_text()))
    SNAPSHOT.write_text(json.dumps(snapshot, indent=1, sort_keys=True) + "\n")

    illegal = []
    for t, sym in trainers().items():
        if sym in plan:
            for m in plan[sym]:
                legal = dex.legal_moves(m["species"], m["lvl"])
                illegal += [f"{t}: {m['species']} {mv} at {m['lvl']}" for mv in m["moves"] or []
                            if mv != "MOVE_NONE" and mv not in legal]
    print(f"{len(plan)} parties, {len(done)} wild tables; {len(illegal)} moves not found legal")
    for line in sorted(set(illegal)):
        print("  " + line)
    if "--summary" in sys.argv:
        party_of = trainers()
        for t in sorted(tops, key=lambda t: (list(STAGES).index(late.get(t, "postgame")), t)):
            print(f"{late.get(t, 'rematch'):13} {t:32}", ", ".join(
                f"{m['species'][8:]} {m['lvl']}" for m in plan[party_of[t]]))
        print(Counter(s for s, _, _ in done))
        for stage, name, label in done:
            print(stage, name)


if __name__ == "__main__":
    main()
