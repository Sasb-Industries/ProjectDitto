"""Johto's level table: which story stage every Johto map belongs to, and the levels each
stage uses. Every Johto content tool (wild encounters, headbutt trees, and later trainers and
gym teams) reads its levels from here, so tune levels in this file and re-run those tools.

*** FIRST DRAFT FOR SASHA TO REVIEW (written 2026-12-20, not play-tested). ***
Every number below is a proposal that continues Kanto's curve; none is decided. The shape:

- Levels are fixed per area, authored along the story route. Never scale at runtime.
- route.md: Johto is leg 3, levels 55-72, after Kanto's first visit, which ends with Blaine's
  ace at 54 (tools/ditto/kanto_levels.py). The player arrives from Route 26/27 and Tohjo Falls
  at about level 55, so those and New Bark Town are the lowest stage, as Route 21 and Pallet
  Town are in Kanto, even though Crystal treats Routes 26-28 as late game.
- Eight gym leaders, in Crystal's order (Falkner, Bugsy, Whitney, Morty, Chuck, Jasmine,
  Pryce, Clair), aces 58, 60, 62, 64, 66, 68, 70, 72: two levels apart, ending at 72, where
  route.md closes the leg.
- Within a stage, wild Pokemon sit a few levels below the stage's ordinary trainers and
  those a few levels below the leader's ace: wild = ace-6 .. ace-3, trainers = ace-5 .. ace-2
  (Kanto's brock-to-blaine stages do the same, give or take a level).
- The first stage has no leader: its band follows Blaine's stage (wild 47-50, trainers 49-52) by
  four levels, and Violet City's follows by one more.
- The "postgame" stage is Route 28, Mt. Silver and the Silver Cave, the Battle Tower and the
  Fast Ship (all open only after the Hoenn league or the credits in Crystal). They sit above
  the leg: wild 78-82, trainers 80-84. Red (Mt. Silver's top) is level 100, set where he is
  scripted.
- Stages follow the order a player meets places in Crystal. A route that leads to a leader
  takes that leader's stage. Optional places (Ruins of Alph, Sprout Tower, Whirl Islands,
  Tin Tower, Burned Tower, Mt. Mortar) take the stage of the leader nearest in the route.
  Where Crystal's own order is loose (Cianwood can be reached from Olivine at once), the
  player's likely order is used and noted here.

Run this file to check that every Johto map has exactly one stage.
"""

from fnmatch import fnmatchcase

# stage: (wild min, wild max), (trainer min, trainer max), gym leader's ace (None: no gym)
# Listed in story order. None for wild or trainers: the stage has none of them.
STAGES = {
    "arrival":    ((51, 54), (52, 55), None),   # Route 26-27, Tohjo Falls, New Bark, Routes 29-31
    "falkner":    ((52, 55), (53, 56), 58),     # Violet City, Sprout Tower
    "bugsy":      ((54, 57), (55, 58), 60),     # Route 32-33, Union Cave, Ruins of Alph, Azalea, Slowpoke Well
    "whitney":    ((56, 59), (57, 60), 62),     # Ilex Forest, Routes 34-36, Goldenrod, National Park, Radio Tower
    "morty":      ((58, 61), (59, 62), 64),     # Route 37-39, Ecruteak, Burned Tower, Tin Tower
    "chuck":      ((60, 63), (61, 64), 66),     # Olivine, Lighthouse, Routes 40-41, Cianwood, Whirl Islands
    "jasmine":    (None,     (63, 66), 68),     # Olivine Gym (reached after the Lighthouse and Cianwood)
    "pryce":      ((64, 67), (65, 68), 70),     # Routes 42-43, Mt. Mortar, Mahogany, Lake of Rage, Rocket base
    "clair":      ((66, 69), (67, 70), 72),     # Routes 44-46, Ice Path, Blackthorn, Dragon's Den, Dark Cave
    "postgame":   ((78, 82), (80, 84), None),   # Route 28, Mt. Silver, Battle Tower, Fast Ship
}

# Maps of each stage. A pattern with * covers a town's or route's interiors; an exact name
# always wins over a pattern.
STAGE_MAPS = {
    "arrival": [
        "Route26", "Route26HealHouse", "Route27", "Route27SandstormHouse", "TohjoFalls", "VictoryRoadGate",
        "NewBarkTown", "ElmsLab", "ElmsHouse", "PlayersHouse*", "PlayersNeighborsHouse",
        "Route29", "Route29Route46Gate", "CherrygroveCity", "Cherrygrove*", "Route30", "Route30BerryHouse",
        "Route31", "MrPokemonsHouse", "GuideGentsHouse", "DarkCaveVioletEntrance",
        "PokecomCenterAdminOfficeMobile",
    ],
    "falkner": [
        "VioletCity", "Violet*", "Route31VioletGate", "SproutTower*", "EarlsPokemonAcademy",
    ],
    "bugsy": [
        "Route32", "Route32Pokecenter1F", "Route32RuinsOfAlphGate", "RuinsOfAlph*", "UnionCave*",
        "Route33", "AzaleaTown", "Azalea*", "SlowpokeWell*", "CharcoalKiln",
    ],
    "whitney": [
        "IlexForest", "IlexForestAzaleaGate", "Route34", "Route34IlexForestGate", "GoldenrodCity", "Goldenrod*",
        "DayCare", "Route35", "Route35GoldenrodGate", "Route35NationalParkGate", "NationalPark",
        "NationalParkBugContest", "Route36", "Route36NationalParkGate", "Route36RuinsOfAlphGate",
        "RadioTower*", "MoveDeletersHouse", "DayOfWeekSiblingsHouse",
    ],
    "morty": [
        "Route37", "Route38", "Route38EcruteakGate", "Route39", "Route39Barn", "Route39Farmhouse",
        "EcruteakCity", "Ecruteak*", "BillsFamilysHouse", "BurnedTower*", "TinTower*", "DanceTheater", "KurtsHouse",
        "Route42EcruteakGate",
    ],
    "chuck": [
        "OlivineCity", "OlivineCafe", "OlivineGoodRodHouse", "OlivineHouseBeta", "OlivineLighthouse*",
        "OlivineMart", "OlivinePokecenter1F", "OlivinePort", "OlivinePortPassage", "OlivinePunishmentSpeechHouse",
        "OlivineTimsHouse", "Route40", "Route40BattleTowerGate", "Route41", "CianwoodCity", "Cianwood*",
        "WhirlIsland*", "PokeSeersHouse", "ManiasHouse",
    ],
    "jasmine": ["OlivineGym"],
    "pryce": [
        "Route42", "Route43", "Route43Gate", "Route43MahoganyGate", "MahoganyTown", "Mahogany*",
        "MountMortar*", "LakeOfRage", "LakeOfRage*", "TeamRocketBase*", "WiseTriosRoom",
    ],
    "clair": [
        "Route44", "Route45", "Route46", "IcePath*", "BlackthornCity", "Blackthorn*", "DragonsDen*",
        "DragonShrine", "DarkCaveBlackthornEntrance",
    ],
    "postgame": [
        "Route28", "Route28SteelWingHouse", "SilverCave*", "BattleTower*", "FastShip*",
    ],
}

# Gym maps are named for the leader's stage by an exact entry: the gym is at the leader's stage.
GYM_MAPS = {
    "VioletGym": "falkner", "AzaleaGym": "bugsy", "GoldenrodGym": "whitney", "EcruteakGym": "morty",
    "CianwoodGym": "chuck", "OlivineGym": "jasmine", "MahoganyGym": "pryce",
    "BlackthornGym1F": "clair", "BlackthornGym2F": "clair",
}


# The Radio Tower and Goldenrod Underground takeover (Sasha, 2026-12-21): the Rockets there are at
# 65-70, although the maps belong to the whitney stage. Grunts are scaled into this band by their
# Crystal levels; the executives are set in tools/ditto/johto_trainer_teams.py (68-70).
TAKEOVER_GRUNT_RANGE = (65, 68)
TAKEOVER_GRUNTS = tuple(f"GRUNTM_{n}" for n in (3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 24, 25)) \
    + tuple(f"GRUNTF_{n}" for n in (2, 3, 4)) \
    + ("MARC", "RICH")  # the Radio Tower's two scientists


def stage_of(map_name):
    """The stage of a Johto map (folder name in data/maps). KeyError if it has none."""
    if map_name in GYM_MAPS:
        return GYM_MAPS[map_name]
    for stage, pats in STAGE_MAPS.items():
        if map_name in pats:
            return stage
    hits = [s for s, pats in STAGE_MAPS.items() if any(fnmatchcase(map_name, p) for p in pats if "*" in p)]
    if len(hits) != 1:
        raise KeyError(f"{map_name}: {'no stage' if not hits else 'several stages ' + str(hits)}")
    return hits[0]


def wild_range(stage):
    return STAGES[stage][0]


def trainer_range(stage):
    return STAGES[stage][1]


def gym_ace(stage):
    return STAGES[stage][2]


def scale_range(lo, hi, table_lo, table_hi, new_lo, new_hi):
    """Map one slot's original level range (lo..hi), from a table whose original levels span
    table_lo..table_hi, into new_lo..new_hi, keeping its relative place in the table: the
    table's lowest level becomes new_lo and its highest new_hi. A table with a single
    original level uses the whole new range."""
    if table_hi <= table_lo:
        return new_lo, new_hi

    def f(x):
        return new_lo + round((x - table_lo) * (new_hi - new_lo) / (table_hi - table_lo))

    a, b = f(lo), f(hi)
    return min(a, b), max(a, b)


def _check():
    import json
    from pathlib import Path
    repo = Path(__file__).resolve().parents[2]
    maps = json.loads((repo / "tools/ditto/import_crystal.manifest.json").read_text())["maps"]
    bad = []
    count = {s: 0 for s in STAGES}
    for m in maps:
        try:
            count[stage_of(m)] += 1
        except KeyError as e:
            bad.append(str(e))
    unused = [p for pats in STAGE_MAPS.values() for p in pats
              if not any(fnmatchcase(m, p) for m in maps)]
    assert set(STAGE_MAPS) == set(STAGES), "STAGES and STAGE_MAPS name different stages"
    for s, (w, t, a) in STAGES.items():
        print(f"{s:10} maps {count[s]:3}  wild {w}  trainers {t}  ace {a}")
    if unused:
        print("patterns matching no map:", unused)
    if bad:
        raise SystemExit("\n".join(bad))
    print(f"all {len(maps)} Johto maps have one stage")


if __name__ == "__main__":
    _check()
