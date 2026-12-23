"""Project Ditto made every trade evolution work without trading (src/data/pokemon/evolution.h).

Kadabra and Haunter evolve at 42, Graveler and Machoke at 38 (LEVEL_SOURCES); the others use
their trade item like a stone (TRADE_ITEMS). The content tools keep the item ones as trade
evolutions. For the four level ones the rule is Sasha's (design.md, 2026-12-21): a high-level
wild or trainer Pokemon appears evolved ONLY IF the family's pre-evolution can be caught
elsewhere at an appropriate level. may_evolve(species, map_id) is that rule, defined here
once; every generator of wild or trainer Pokemon asks it:

    from trade_evolutions import may_evolve
    may_evolve("SPECIES_KADABRA", "MAP_ROUTE119")   # may a Kadabra there be an Alakazam?

It answers True when some wild slot (any kind or time of day, src/data/wild_encounters.json),
on ANOTHER map that can be reached and comes NO LATER in the story than map_id, has the
species (min level below its evolution level) or its base form (below that one's). Species
not in LEVEL_SOURCES: always True. The answer does not depend on the slots it changes, which
are all at or above the evolution level. Hoenn generators call it the same way (a Hoenn map
is ordered by its story leg, then by the top level of its land table, as Hoenn has no stage
table).
"""
import json
import re
from functools import lru_cache
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
LEVEL_SOURCES = {"SPECIES_KADABRA", "SPECIES_HAUNTER", "SPECIES_GRAVELER", "SPECIES_MACHOKE"}
TRADE_ITEMS = {"ITEM_KINGS_ROCK", "ITEM_METAL_COAT", "ITEM_DRAGON_SCALE", "ITEM_UP_GRADE",
               "ITEM_DEEP_SEA_TOOTH", "ITEM_DEEP_SEA_SCALE"}


# Friendship evolutions that are by level here (design.md, 2026-12-22). The content tools still
# see them as friendship evolutions, so no wild slot or trainer Pokemon changes because of it.
FRIENDSHIP_SOURCES = {"SPECIES_GOLBAT", "SPECIES_CHANSEY", "SPECIES_PICHU", "SPECIES_CLEFFA",
                      "SPECIES_IGGLYBUFF", "SPECIES_TOGEPI", "SPECIES_AZURILL"}
FRIENDSHIP_METHODS = {"EVO_LEVEL_DAY": "EVO_FRIENDSHIP_DAY", "EVO_LEVEL_NIGHT": "EVO_FRIENDSHIP_NIGHT"}


def original_method(species, method, param):
    """The (method, param) the evolution had in Emerald."""
    if species in FRIENDSHIP_SOURCES and method == "EVO_LEVEL":
        return "EVO_FRIENDSHIP", "0"
    if method in FRIENDSHIP_METHODS:
        return FRIENDSHIP_METHODS[method], "0"
    if species in LEVEL_SOURCES and method == "EVO_LEVEL":
        return "EVO_TRADE", "0"
    if method == "EVO_ITEM" and param in TRADE_ITEMS:
        return "EVO_TRADE_ITEM", param
    return method, param


@lru_cache(maxsize=None)
def level_evolutions():
    """species -> (level, evolved species) for every plain EVO_LEVEL in evolution.h."""
    text = (REPO / "src/data/pokemon/evolution.h").read_text()
    parts = re.split(r"\[(SPECIES_\w+)\]\s*=", text)
    out = {}
    for src, body in zip(parts[1::2], parts[2::2]):
        for level, target in re.findall(r"\{EVO_LEVEL,\s*(\d+),\s*(SPECIES_\w+)\}", body):
            out[src] = (int(level), target)
    return out


def evolution_level(species):
    """The level a LEVEL_SOURCES species evolves at."""
    return level_evolutions()[species][0]


def _families(species):
    """species and the forms before it, each with the level it evolves at."""
    evos = level_evolutions()
    prevo = {t: s for s, (_, t) in evos.items()}
    out = {species: evos[species][0]}
    while species in prevo:
        species = prevo[species]
        out[species] = evos[species][0]
    return out


# Story order: (leg, stage). Kanto's and Johto's stage tables give the order inside a leg;
# Sevii 1-3 sit with Cinnabar in the first Kanto visit and 4-7 in the return (route.md).
@lru_cache(maxsize=None)
def _maps():
    """map id -> (folder name, story order), for the maps that can be reached."""
    import check_dex  # late: it reads every map and script
    import johto_levels
    import kanto_levels

    maps = check_dex.Maps(check_dex.Scripts())
    kanto = list(kanto_levels.STAGES)
    johto = list(johto_levels.STAGES)
    wild = json.loads((REPO / "src/data/wild_encounters.json").read_text())
    group = next(g for g in wild["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")
    top = {}
    for e in group["encounters"]:
        if "land_mons" in e and not e["base_label"].startswith(("gKanto_", "gJohto_")):
            top[e["map"]] = max(m["max_level"] for m in e["land_mons"]["mons"])
    out = {}
    for mid in maps.reach:
        folder = maps.name[mid]
        leg = maps.leg(mid)
        order = (leg, top.get(mid, 0))
        group_name = maps.group[folder]
        if group_name.startswith(("gMapGroup_Kanto", "gMapGroup_Sevii")):
            stage = kanto_levels.stage_of(folder)
            if stage == "sevii_123":
                order = (2, kanto.index("blaine"))
            elif stage == "sevii_4567":
                order = (4, kanto.index("indigo") + 0.5)
            else:
                order = (4 if stage in ("return_road", "viridian_gym", "indigo", "cerulean_cave") else 2,
                         kanto.index(stage))
        elif group_name.startswith("gMapGroup_Johto"):
            stage = johto_levels.stage_of(folder)
            order = (6 if stage == "postgame" else 3, johto.index(stage))
        out[mid] = (folder, order)
    return out


@lru_cache(maxsize=None)
def _catches(species):
    """Maps with a wild slot of the species' family below its evolution level."""
    forms = _families(species)
    wild = json.loads((REPO / "src/data/wild_encounters.json").read_text())
    group = next(g for g in wild["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")
    found = set()
    altering = 0
    for e in group["encounters"]:
        if e["map"] == "MAP_ALTERING_CAVE":
            altering += 1
            if altering > 1:  # the other tables need a Mystery Event, which was cut
                continue
        for table in e.values():
            if isinstance(table, dict) and any(m["species"] in forms and m["min_level"] < forms[m["species"]]
                                               for m in table["mons"]):
                found.add(e["map"])
    return frozenset(found)


def may_evolve(species, map_id):
    """Whether a high-level `species` on map_id (or a map folder name) may appear evolved."""
    if species not in LEVEL_SOURCES:
        return True
    maps = _maps()
    if map_id not in maps:
        map_id = next((i for i, (folder, _) in maps.items() if folder == map_id), map_id)
    if map_id not in maps:
        raise KeyError(f"may_evolve: {map_id} is not a reachable map")
    here = maps[map_id][1]
    return any(m != map_id and m in maps and maps[m][1] <= here for m in _catches(species))
