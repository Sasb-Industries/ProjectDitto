"""Kanto's level table: which story stage every Kanto and Sevii map belongs to, and the
levels each stage uses. Every Kanto content tool (wild encounters, trainers, gym teams)
reads its levels from here, so tune levels in this file and re-run those tools.

Rules (docs/ditto/route.md):
- Levels are fixed per area, authored along the story route. Never scale at runtime.
- The player reaches Kanto by sea at Route 21 / Pallet Town at about level 30, after five
  Hoenn gyms, and leaves the first visit at about 55 after seven Kanto gyms (Brock, Misty,
  Surge, Erika, Koga, Sabrina, Blaine). Viridian Gym, Route 23, Victory Road, Indigo and
  Cerulean Cave belong to the Kanto return (leg 4, levels 72-82).
- Stages follow FireRed's own order of progress, except that Route 21 and Pallet Town are
  where the player arrives, so they are the lowest stage even though FireRed treats Route 21
  as late game. Route 22 (and the gatehouse on it that leads to Johto later) stays with
  Viridian; Route 22's north gate (to Route 23) is return-visit.
- Within a stage, wild Pokemon sit a few levels below the stage's ordinary trainers, and
  ordinary trainers a few levels below the stage's gym leader's ace.
- Seafoam Islands' Articuno floor (B4F) is part of the first-visit path through the islands,
  so it is not separable here; Articuno's own level is set where Articuno is placed.

Run this file to check that every Kanto and Sevii map has exactly one stage.
"""

from fnmatch import fnmatchcase

# stage: (wild min, wild max), (trainer min, trainer max), gym leader's ace (None: no gym)
# Listed in story order. None for wild or trainers: the stage has none of them.
STAGES = {
    # ---------------------------------------------------------------- leg 2, first visit
    "arrival":       ((28, 31), (29, 31), None),   # off the sea link from Hoenn
    "brock":         ((29, 32), (30, 33), 34),
    "misty":         ((32, 35), (33, 36), 38),
    "surge":         ((35, 38), (37, 40), 42),
    "erika":         ((38, 41), (40, 43), 45),
    "koga":          ((41, 44), (43, 46), 48),
    "sabrina":       ((44, 47), (46, 49), 51),
    "blaine":        ((47, 50), (49, 52), 54),
    # ---------------------------------------------------------------- leg 4, Kanto return
    "return_road":   ((70, 74), (72, 76), None),   # Route 23, Victory Road
    "viridian_gym":  (None,     (73, 77), 78),     # Giovanni's last stand
    "indigo":        (None,     (76, 80), 82),     # Elite Four 76-80; the champion's ace 82
    "cerulean_cave": ((76, 80), None,     None),   # after Indigo
    # ---------------------------------------------------------------- Sevii Islands
    # FIRST DRAFT for Sasha (docs/ditto/route.md): islands 1-3 sit at the Cinnabar stage of
    # leg 2, islands 4-7 (and Navel Rock, Birth Island, Trainer Tower) in the Kanto return.
    "sevii_123":     ((49, 52), (51, 54), 55),
    "sevii_4567":    ((72, 76), (74, 78), 80),
}

# Maps of each stage. A pattern with * covers a town's or route's interiors; an exact name
# always wins over a pattern (so ViridianCity_Gym is return-visit, the rest of Viridian not).
STAGE_MAPS = {
    "arrival": [
        "Route21_North", "Route21_South", "PalletTown", "PalletTown_*",
    ],
    "brock": [
        "Route1", "ViridianCity", "ViridianCity_*", "Route22",
        "Route2", "Route2_*", "ViridianForest", "PewterCity", "PewterCity_*",
    ],
    "misty": [
        "Route3", "MtMoon_*", "Route4", "Route4_*", "CeruleanCity", "CeruleanCity_*",
    ],
    "surge": [
        "Route24", "Route25", "Route25_*", "Route5", "Route5_*", "Route6", "Route6_*",
        "UndergroundPath_NorthEntrance", "UndergroundPath_NorthSouthTunnel",
        "UndergroundPath_SouthEntrance",
        "VermilionCity", "VermilionCity_*", "SSAnne_*", "Route11", "Route11_*", "DiglettsCave_*",
    ],
    "erika": [
        "Route9", "Route10", "Route10_*", "RockTunnel_*", "LavenderTown", "LavenderTown_*",
        "Route8", "Route8_*", "Route7", "Route7_*",
        "UndergroundPath_WestEntrance", "UndergroundPath_EastWestTunnel",
        "UndergroundPath_EastEntrance",
        "CeladonCity", "CeladonCity_*", "RocketHideout_*", "PokemonTower_*",
    ],
    "koga": [
        "Route16", "Route16_*", "Route17", "Route18", "Route18_*",
        "Route12", "Route12_*", "Route13", "Route14", "Route15", "Route15_*",
        "FuchsiaCity", "FuchsiaCity_*", "SafariZone_*", "Kanto_SafariZone_North",
    ],
    "sabrina": [
        "SaffronCity", "SaffronCity_*", "SilphCo_*",
    ],
    "blaine": [
        # FireRed reaches these with Surf, late; here the player has Surf on arrival.
        "Route19", "Route19_*", "Route20", "SeafoamIslands_*",
        "CinnabarIsland", "CinnabarIsland_*", "PokemonMansion_*", "PowerPlant",
    ],
    "return_road": [
        "Route22_NorthEntrance", "Route23", "Route23_*",
        "Kanto_VictoryRoad_1F", "VictoryRoad_2F", "VictoryRoad_3F",
    ],
    "viridian_gym": ["ViridianCity_Gym"],
    "indigo": ["IndigoPlateau_*", "PokemonLeague_*"],
    "cerulean_cave": ["CeruleanCave_*"],
    "sevii_123": ["OneIsland*", "TwoIsland*", "ThreeIsland*", "MtEmber_*"],
    "sevii_4567": [
        "FourIsland*", "FiveIsland*", "SixIsland*", "SevenIsland*", "TrainerTower_*",
        "NavelRock_*", "Kanto_NavelRock_*", "Kanto_BirthIsland_*",
        # Mt. Ember's RUBY PATH opens only after INDIGO (CELIO's errand), unlike the mountain above it.
        "MtEmber_RubyPath_1F", "MtEmber_RubyPath_B1F", "MtEmber_RubyPath_B1F_Stairs", "MtEmber_RubyPath_B2F",
        "MtEmber_RubyPath_B2F_Stairs", "MtEmber_RubyPath_B3F", "MtEmber_RubyPath_B4F", "MtEmber_RubyPath_B5F",
    ],
}


def stage_of(map_name):
    """The stage of a Kanto map (folder name in data/maps). KeyError if it has none."""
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
    maps = json.loads((repo / "tools/ditto/import_frlg.manifest.json").read_text())["maps"]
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
        print(f"{s:14} maps {count[s]:3}  wild {w}  trainers {t}  ace {a}")
    if unused:
        print("patterns matching no map:", unused)
    if bad:
        raise SystemExit("\n".join(bad))
    print(f"all {len(maps)} Kanto maps have one stage")


if __name__ == "__main__":
    _check()
