"""Project Ditto made every trade evolution work without trading (src/data/pokemon/evolution.h).
The content tools that evolve wild and trainer Pokemon still treat them as trade evolutions, so
generated tables do not change. Whether they should is an open question for Sasha."""

LEVEL_SOURCES = {"SPECIES_KADABRA", "SPECIES_HAUNTER", "SPECIES_GRAVELER", "SPECIES_MACHOKE"}
TRADE_ITEMS = {"ITEM_KINGS_ROCK", "ITEM_METAL_COAT", "ITEM_DRAGON_SCALE", "ITEM_UP_GRADE",
               "ITEM_DEEP_SEA_TOOTH", "ITEM_DEEP_SEA_SCALE"}


def original_method(species, method, param):
    """The (method, param) the evolution had in Emerald."""
    if species in LEVEL_SOURCES and method == "EVO_LEVEL":
        return "EVO_TRADE", "0"
    if method == "EVO_ITEM" and param in TRADE_ITEMS:
        return "EVO_TRADE_ITEM", param
    return method, param
