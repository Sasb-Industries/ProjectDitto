#!/usr/bin/env python3
"""Levels for late Hoenn (leg 5, the return: badges 6-8, the weather crisis and the league).

Writes src/data/trainer_parties.h (the boss teams in TEAMS are written whole, with their party
macros in src/data/trainers.h), the Hoenn entries of src/data/wild_encounters.json and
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
import editor_overrides  # noqa: E402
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

# Slots of finished wild tables given to another species (docs/ditto/legacy_spawns.md):
# table -> {slot: species}, written as they appear (no further evolving).
WILD_PICKS = {
    **{f"gShoalCave_LowTide{r}.land_mons": {2: "PILOSWINE", 6: "PILOSWINE"}                  # 15%
       for r in ("EntranceRoom", "InnerRoom", "StairsRoom", "LowerRoom")},
    "gShoalCave_LowTideIceRoom.land_mons": {2: "PILOSWINE", 8: "PILOSWINE", 10: "PILOSWINE"},  # 15%
    # Surf slots are 60, 30, 5, 4 and 1%: Tentacruel gets 30, so Pelipper has the 60.
    **{f"gRoute{n}.water_mons": {0: "PELIPPER", 1: "TENTACRUEL", 2: "TENTACOOL", 3: "WAILMER"}
       for n in range(124, 135)},
}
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
    if mon.get("item"):
        text = re.sub(r"(\.heldItem\s*=\s*)ITEM_\w+", lambda m: m[1] + "ITEM_" + mon["item"], text)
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


# Ordinary late teams with Emerald Legacy's Pokemon (Sasha, 2026-12-23) in place of Emerald's, raised by the
# same rules from the original top level. CALE keeps BEAUTIFLY: Legacy's second would be a second FLYGON.
# The party in trainer_parties.h must already hold as many Pokemon as the row here.
LEGACY_TEAMS = {
    "sParty_Marcel": "HERACROSS GIRAFARIG",
    "sParty_Jennifer": "SWALOT",
    "sParty_Sienna": "LUDICOLO PELIPPER",
    "sParty_Auron": "MANECTRIC GLALIE BANETTE",
    "sParty_Athena": "TENTACRUEL MANECTRIC LINOONE",
    "sParty_Paxton": "SWELLOW BRELOOM CHIMECHO",
    "sParty_Kent": "PINSIR",
    "sParty_Aidan": "TROPIUS SKARMORY",
    "sParty_GruntMagmaHideout6": "NINETALES",
    "sParty_GruntMagmaHideout14": "WEEZING",
    "sParty_Darcy": "ALTARIA CACTURNE CAMERUPT",
    "sParty_Makayla": "ROSELIA GLALIE MEDICHAM",
    "sParty_Cale": "TRAPINCH BEAUTIFLY",
    "sParty_Darius": "PELIPPER TROPIUS",
}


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
        if sym in LEGACY_TEAMS:
            top = max(m["lvl"] for m in snapshot["parties"][sym])
            return [{"lvl": top, "species": "SPECIES_" + sp, "moves": None} for sp in LEGACY_TEAMS[sym].split()]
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


# ------------------------------------------------------------------ hand teams

# The Legacy boss teams (docs/ditto/legacy_build.md, Part 7). Each replaces the raised Emerald team:
# (species, levels below the strongest, held item or None, moves). The ace comes last. The strongest
# is at the top level in TEAM_TOPS (or BOSSES), which keeps the level cap where it was. Rematch
# teams of the gym leaders are unused and stay as computed.
def _mon(species, below, moves, item=None):
    return (species, below, item, moves.split())


_MAXIE_HOUNDOOM = "FLAMETHROWER CRUNCH SLUDGE_BOMB WILL_O_WISP"
_MAXIE_SHIFTRY = "FAINT_ATTACK BRICK_BREAK GIGA_DRAIN EXTRASENSORY"
_MAXIE_CAMERUPT = "ERUPTION EARTHQUAKE ROCK_SLIDE BODY_SLAM"
_TABITHA_CROBAT = "AERIAL_ACE POISON_FANG STEEL_WING CONFUSE_RAY"
_TABITHA_AGGRON = "IRON_TAIL ROCK_SLIDE EARTHQUAKE BRICK_BREAK"
_TABITHA_ZANGOOSE = "SWORDS_DANCE CRUSH_CLAW BRICK_BREAK ROCK_SLIDE"
_SHELLY_SEVIPER = "SLUDGE_BOMB CRUNCH EARTHQUAKE FLAMETHROWER"
_SHELLY_GOREBYSS = "SURF ICE_BEAM PSYCHIC AMNESIA"
_MIGHTYENA = "CRUNCH IRON_TAIL DOUBLE_EDGE TAUNT"

_WALLY_DELCATTY = "BODY_SLAM SHADOW_BALL THUNDERBOLT SING"
_WALLY_AZUMARILL = "WATERFALL PLAY_ROUGH BRICK_BREAK ICE_PUNCH"
_WALLY_ALTARIA = "DRAGON_DANCE DRAGON_CLAW AERIAL_ACE EARTHQUAKE"
_WALLY_GARDEVOIR = "PSYCHIC MOONBLAST THUNDERBOLT CALM_MIND"


def _wally(first, fifth):
    """Wally's second team; the later ones swap the first and fifth places."""
    return [first,
            _mon("DELCATTY", 1, _WALLY_DELCATTY),
            _mon("AZUMARILL", 1, _WALLY_AZUMARILL, "MYSTIC_WATER"),
            _mon("ALTARIA", 1, _WALLY_ALTARIA, "SHARP_BEAK"),
            fifth,
            _mon("GARDEVOIR", 0, _WALLY_GARDEVOIR, "LEFTOVERS")]


_WALLY_2 = _wally(_mon("MAWILE", 2, "PLAY_ROUGH CRUNCH BRICK_BREAK ROCK_SLIDE", "QUICK_CLAW"),
                  _mon("MINUN", 2, "THUNDERBOLT SWIFT THUNDER_WAVE ENCORE"))
_WALLY_4 = _wally(_mon("SWELLOW", 2, "AERIAL_ACE FACADE STEEL_WING QUICK_ATTACK", "QUICK_CLAW"),
                  _mon("MEGANIUM", 2, "GIGA_DRAIN EARTHQUAKE BODY_SLAM LIGHT_SCREEN"))

TEAMS = {
    "WINONA_1": [
        _mon("SWELLOW", 2, "AERIAL_ACE FACADE STEEL_WING QUICK_ATTACK"),
        _mon("TROPIUS", 2, "SUNNY_DAY SOLAR_BEAM EARTHQUAKE AERIAL_ACE"),
        _mon("PELIPPER", 2, "SURF ICE_BEAM SHOCK_WAVE AERIAL_ACE"),
        _mon("SKARMORY", 1, "DRILL_PECK STEEL_WING ROCK_SLIDE SPIKES", "QUICK_CLAW"),
        _mon("ALTARIA", 0, "DRAGON_DANCE DRAGON_CLAW AERIAL_ACE EARTHQUAKE", "LUM_BERRY"),
    ],
    "TATE_AND_LIZA_1": [
        _mon("MEDICHAM", 2, "FAKE_OUT HI_JUMP_KICK ROCK_SLIDE ICE_PUNCH"),
        _mon("CHIMECHO", 2, "PSYCHIC DAZZLING_GLEAM SHOCK_WAVE REFLECT"),
        _mon("CLAYDOL", 1, "EARTHQUAKE PSYCHIC ICE_BEAM LIGHT_SCREEN"),
        _mon("XATU", 1, "PSYCHIC GIGA_DRAIN SHADOW_BALL CALM_MIND"),
        _mon("LUNATONE", 0, "PSYCHIC ICE_BEAM SHADOW_BALL CALM_MIND", "SITRUS_BERRY"),
        _mon("SOLROCK", 0, "ROCK_SLIDE EARTHQUAKE FLAMETHROWER SUNNY_DAY", "SITRUS_BERRY"),
    ],
    "JUAN_1": [
        _mon("LUVDISC", 4, "RAIN_DANCE SURF ICE_BEAM SWEET_KISS"),
        _mon("WHISCASH", 4, "WATERFALL EARTHQUAKE ROCK_SLIDE AMNESIA"),
        _mon("WALREIN", 3, "SURF ICE_BEAM BODY_SLAM ENCORE"),
        _mon("CRAWDAUNT", 3, "CRABHAMMER BRICK_BREAK BODY_SLAM TAUNT", "MYSTIC_WATER"),
        _mon("KINGDRA", 0, "SURF ICE_BEAM DRAGON_BREATH REST", "CHESTO_BERRY"),
    ],
    "SIDNEY": [
        _mon("MIGHTYENA", 3, "CRUNCH DOUBLE_EDGE IRON_TAIL ROAR", "QUICK_CLAW"),
        _mon("MURKROW", 3, "DRILL_PECK FAINT_ATTACK STEEL_WING THUNDER_WAVE"),
        _mon("SHIFTRY", 1, "FAINT_ATTACK BRICK_BREAK GIGA_DRAIN EXTRASENSORY"),
        _mon("CRAWDAUNT", 1, "CRABHAMMER BRICK_BREAK BODY_SLAM SWORDS_DANCE", "SCOPE_LENS"),
        _mon("ABSOL", 0, "SWORDS_DANCE FAINT_ATTACK AERIAL_ACE ROCK_SLIDE", "SITRUS_BERRY"),
    ],
    "PHOEBE": [
        _mon("SABLEYE", 3, "FAKE_OUT FAINT_ATTACK SHADOW_BALL CONFUSE_RAY", "SITRUS_BERRY"),
        _mon("BANETTE", 2, "SHADOW_PUNCH FAINT_ATTACK THUNDERBOLT WILL_O_WISP"),
        _mon("NINETALES", 2, "FLAMETHROWER IRON_TAIL FAINT_ATTACK CONFUSE_RAY"),
        _mon("MISDREAVUS", 1, "SHADOW_BALL THUNDERBOLT DAZZLING_GLEAM CALM_MIND"),
        _mon("DUSCLOPS", 0, "SHADOW_PUNCH EARTHQUAKE ICE_PUNCH CURSE", "LEFTOVERS"),
    ],
    "GLACIA": [
        _mon("GLALIE", 3, "HAIL BLIZZARD CRUNCH EARTHQUAKE"),
        _mon("SNEASEL", 2, "SLASH ICE_PUNCH BRICK_BREAK FAINT_ATTACK", "SCOPE_LENS"),
        _mon("CASTFORM", 3, "HAIL BLIZZARD THUNDERBOLT FLAMETHROWER"),
        _mon("PILOSWINE", 1, "EARTHQUAKE ROCK_SLIDE BLIZZARD REST", "CHESTO_BERRY"),
        _mon("WALREIN", 0, "SURF ICE_BEAM EARTHQUAKE BODY_SLAM", "LEFTOVERS"),
    ],
    "DRAKE": [
        _mon("FLYGON", 2, "EARTHQUAKE DRAGON_CLAW ROCK_SLIDE FIRE_PUNCH", "QUICK_CLAW"),
        _mon("ALTARIA", 1, "DRAGON_DANCE AERIAL_ACE DRAGON_CLAW EARTHQUAKE", "SHARP_BEAK"),
        _mon("DRAGONITE", 3, "THUNDER_PUNCH WATERFALL AERIAL_ACE THUNDER_WAVE"),
        _mon("KINGDRA", 1, "DRAGON_DANCE WATERFALL BODY_SLAM DRAGON_BREATH"),
        _mon("SALAMENCE", 0, "DRAGON_CLAW EARTHQUAKE ROCK_SLIDE FLAMETHROWER", "LEFTOVERS"),
    ],
    "ARCHIE": [
        _mon("MIGHTYENA", 2, _MIGHTYENA),
        _mon("WAILORD", 3, "WATER_SPOUT ICE_BEAM EARTHQUAKE BODY_SLAM"),
        _mon("MACHAMP", 2, "CROSS_CHOP ROCK_SLIDE EARTHQUAKE BULK_UP"),
        _mon("CROBAT", 2, "AERIAL_ACE POISON_FANG STEEL_WING CONFUSE_RAY"),
        _mon("SHARPEDO", 0, "CRUNCH WATERFALL EARTHQUAKE ICE_BEAM", "LUM_BERRY"),
    ],
    "MATT": [
        _mon("ELECTRODE", 2, "THUNDERBOLT SWIFT THUNDER_WAVE EXPLOSION"),
        _mon("CRAWDAUNT", 1, "CRABHAMMER BRICK_BREAK BODY_SLAM SWORDS_DANCE"),
        _mon("MACHAMP", 2, "CROSS_CHOP ROCK_SLIDE EARTHQUAKE ICE_PUNCH"),
        _mon("HUNTAIL", 0, "WATERFALL CRUNCH ICE_BEAM BODY_SLAM"),
    ],
    "SHELLY_WEATHER_INSTITUTE": [
        _mon("CASTFORM", 1, "RAIN_DANCE THUNDER WATER_PULSE ICE_BEAM"),
        _mon("SEVIPER", 2, _SHELLY_SEVIPER),
        _mon("GOREBYSS", 0, _SHELLY_GOREBYSS),
    ],
    "SHELLY_SEAFLOOR_CAVERN": [
        _mon("MIGHTYENA", 1, _MIGHTYENA),
        _mon("SEVIPER", 2, _SHELLY_SEVIPER),
        _mon("GOREBYSS", 0, _SHELLY_GOREBYSS),
    ],
    "MAXIE_MAGMA_HIDEOUT": [
        _mon("HOUNDOOM", 3, _MAXIE_HOUNDOOM),
        _mon("SHIFTRY", 2, _MAXIE_SHIFTRY),
        _mon("AGGRON", 2, _TABITHA_AGGRON),
        _mon("CROBAT", 1, _TABITHA_CROBAT),
        _mon("CAMERUPT", 0, _MAXIE_CAMERUPT, "QUICK_CLAW"),
    ],
    # With Tabitha, against the player and Steven: three each, which is all a side may have.
    "MAXIE_MOSSDEEP": [
        _mon("HOUNDOOM", 1, _MAXIE_HOUNDOOM),
        _mon("SHIFTRY", 1, _MAXIE_SHIFTRY),
        _mon("CAMERUPT", 0, _MAXIE_CAMERUPT),
    ],
    "TABITHA_MAGMA_HIDEOUT": [
        _mon("CROBAT", 1, _TABITHA_CROBAT),
        _mon("AGGRON", 2, _TABITHA_AGGRON),
        _mon("CACTURNE", 2, "NEEDLE_ARM FAINT_ATTACK THUNDER_PUNCH SPIKES"),
        _mon("ZANGOOSE", 0, _TABITHA_ZANGOOSE),
    ],
    "TABITHA_MOSSDEEP": [
        _mon("CROBAT", 1, _TABITHA_CROBAT),
        _mon("AGGRON", 2, _TABITHA_AGGRON),
        _mon("ZANGOOSE", 0, _TABITHA_ZANGOOSE),
    ],
    "WALLY_VR_1": [
        _mon("DELCATTY", 2, _WALLY_DELCATTY),
        _mon("AZUMARILL", 2, _WALLY_AZUMARILL),
        _mon("ALTARIA", 1, _WALLY_ALTARIA),
        _mon("ROSELIA", 2, "GIGA_DRAIN SLUDGE_BOMB DAZZLING_GLEAM LEECH_SEED"),
        _mon("MAGNETON", 1, "THUNDERBOLT TRI_ATTACK THUNDER_WAVE REFLECT"),
        _mon("GARDEVOIR", 0, _WALLY_GARDEVOIR, "LEFTOVERS"),
    ],
    "WALLY_VR_2": _WALLY_2,
    "WALLY_VR_3": _WALLY_2,
    "WALLY_VR_4": _WALLY_4,
    "WALLY_VR_5": _WALLY_4,
}
# Wally's later teams are not in BOSSES (their tops come from EXTRA_REMATCHES otherwise).
TEAM_TOPS = {"WALLY_VR_2": 89, "WALLY_VR_3": 90, "WALLY_VR_4": 90, "WALLY_VR_5": 90}
# Items added to a team that is otherwise the raised Emerald one.
EXTRA_ITEMS = {"WALLACE": {"LUDICOLO": "LEFTOVERS", "GYARADOS": "LUM_BERRY"}}
TRAINERS_H = REPO / "src/data/trainers.h"


def team_top(t):
    return TEAM_TOPS[t] if t in TEAM_TOPS else BOSSES[t][1]


def team_items(t):
    return any(item for _, _, item, _ in TEAMS[t])


def team_party(t, sym, body):
    """The whole party definition of a hand team. The ivs stay the party's own: the ace's and the rest's."""
    ivs = re.findall(r"\.iv\s*=\s*(\d+)", body)
    mons = []
    for i, (species, below, item, moves) in enumerate(TEAMS[t]):
        lines = [f"    .iv = {ivs[-1] if i == len(TEAMS[t]) - 1 else ivs[0]},",
                 f"    .lvl = {team_top(t) - below},",
                 f"    .species = SPECIES_{species},"]
        if team_items(t):
            lines.append(f"    .heldItem = ITEM_{item or 'NONE'},")
        lines.append("    .moves = {" + ", ".join("MOVE_" + m for m in moves) + "}")
        mons.append("    {\n" + "\n".join(lines) + "\n    }")
    kind = "TrainerMonItemCustomMoves" if team_items(t) else "TrainerMonNoItemCustomMoves"
    return f"static const struct {kind} {sym}[] = {{\n" + ",\n".join(mons) + "\n};"


def team_macros(text):
    """trainers.h: the party macro that matches each hand team."""
    for t in TEAMS:
        macro = "ITEM_CUSTOM_MOVES" if team_items(t) else "NO_ITEM_CUSTOM_MOVES"
        text, n = re.subn(r"(\[TRAINER_%s\] =\s*\{(?:(?!\n    \}).)*?\.party = )\w+\(" % t,
                          lambda m: m[1] + macro + "(", text, flags=re.S)
        if n != 1:
            die(f"{t}: no party line in trainers.h")
    return text


# ------------------------------------------------------------------ wild

def plan_wild(snapshot, data):
    folders = map_folders()
    group = data["wild_encounter_groups"][0]
    fields = {f["type"]: f for f in group["fields"]}
    evos = W.load_level_evolutions()
    done, unused = [], set(WILD_PICKS)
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
            for i, species in WILD_PICKS.get(key, {}).items():
                mons[i]["species"] = "SPECIES_" + species
            unused.discard(key)
            e[etype]["mons"] = mons
        done.append((stage, name, label))
    if unused:
        die(f"WILD_PICKS names tables that are not late Hoenn's: {sorted(unused)}")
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

    editor_overrides.restore_trainers("hoenn")   # computed from the originals, put back below
    text = PARTIES.read_text()
    current = {m[2]: [parse_mon(x) for x in MON_RE.findall(m[3])] for m in PARTY_RE.finditer(text)}
    plan, tops, late = plan_parties(dex, snapshot, current)

    party_of = trainers()
    hand = {party_of[t]: t for t in TEAMS}
    for t, sym in party_of.items():
        if t in EXTRA_ITEMS:
            for m in plan[sym]:
                m["item"] = EXTRA_ITEMS[t].get(m["species"][8:])
    for sym, t in hand.items():
        plan[sym] = [{"lvl": team_top(t) - below, "species": "SPECIES_" + sp, "moves": ["MOVE_" + mv for mv in moves]}
                     for sp, below, _, moves in TEAMS[t]]
        tops[t] = team_top(t)

    def rewrite(m):
        if m[2] in hand:
            return team_party(hand[m[2]], m[2], m[3])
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
    TRAINERS_H.write_text(team_macros(TRAINERS_H.read_text()))
    editor_overrides.apply_trainers("hoenn")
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
