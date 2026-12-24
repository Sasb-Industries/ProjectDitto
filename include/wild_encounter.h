#ifndef GUARD_WILD_ENCOUNTER_H
#define GUARD_WILD_ENCOUNTER_H

#include "constants/wild_encounter.h"

struct WildPokemon
{
    u8 minLevel;
    u8 maxLevel;
    u16 species;
};

struct WildPokemonInfo
{
    u8 encounterRate;
    const struct WildPokemon *wildPokemon;
};

struct WildPokemonHeader
{
    u8 mapGroup;
    u8 mapNum;
    const struct WildPokemonInfo *landMonsInfo;
    const struct WildPokemonInfo *waterMonsInfo;
    const struct WildPokemonInfo *rockSmashMonsInfo;
    const struct WildPokemonInfo *fishingMonsInfo;
    // Project Ditto: optional time-of-day versions (Johto, from Crystal). NULL means the
    // plain table above is used in that period. Land: morning and night (the plain table
    // is the day table). Fishing: night only (Crystal's fishing groups have day and night).
    const struct WildPokemonInfo *landMonsInfoMorning;
    const struct WildPokemonInfo *landMonsInfoNight;
    const struct WildPokemonInfo *fishingMonsInfoNight;
};

extern const struct WildPokemonHeader gWildMonHeaders[];

// The land and fishing tables to use right now: the morning or night version if the map
// has one and it is that time of day, else the plain table.
const struct WildPokemonInfo *GetLandMonsInfoForNow(const struct WildPokemonHeader *header);
const struct WildPokemonInfo *GetFishingMonsInfoForNow(const struct WildPokemonHeader *header);

// Project Ditto: how often a species turns up in one table of a map, for the Pokedex.
enum { WILD_METHOD_LAND, WILD_METHOD_WATER, WILD_METHOD_ROCKS, WILD_METHOD_OLD_ROD, WILD_METHOD_GOOD_ROD, WILD_METHOD_SUPER_ROD, WILD_METHOD_COUNT };
void DittoGetFeebasLevels(u8 *minLevel, u8 *maxLevel);
u32 DittoGetWildShare(const struct WildPokemonHeader *header, u32 method, u32 timeOfDay, u16 species, u8 *minLevel, u8 *maxLevel);

void DisableWildEncounters(bool8 disabled);
bool8 StandardWildEncounter(u16 curMetatileBehavior, u16 prevMetatileBehavior);
bool8 SweetScentWildEncounter(void);
bool8 DoesCurrentMapHaveFishingMons(void);
void FishingWildEncounter(u8 rod);
u16 GetLocalWildMon(bool8 *isWaterMon);
u16 GetLocalWaterMon(void);
bool8 UpdateRepelCounter(void);

#endif // GUARD_WILD_ENCOUNTER_H
