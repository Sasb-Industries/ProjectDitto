#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "pokedex.h"
#include "event_data.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "ditto_balls.h"

extern const struct PokedexEntry gPokedexEntries[];
extern const struct Evolution gEvolutionTable[NUM_SPECIES][EVOS_PER_MON];

// Project Ditto: Kurt's balls, with Gen 2's catch rules as later generations fixed them.
//   Level: x8 if the user's level is over 4x the target's, x4 over 2x, x2 over the target's, else x1 (Gen 2's rule).
//   Lure: x3 when the battle began by fishing (Gen 2 / Gen 3 fishing rule).
//   Moon: x4 on a species that evolves with a Moon Stone (Gen 2's table lookup was buggy; this is the intent).
//   Friend: x1; the caught Pokémon's friendship is set to 200.
//   Fast: x4 on a species with base Speed of 100 or more (Gen 4's fix for Gen 2's three-species flee list).
//   Heavy: catch rate -20 (min 1) under 204.8 kg, +0 up to 307.1 kg, +20 up to 409.5 kg, +30 beyond, max 255 (Gen 2's weights).
//   Love: x8 on the same species as the user, opposite gender, neither genderless (Gen 2's intent; it was buggy).

bool8 gDittoFishingBattle;

static bool8 EvolvesWithMoonStone(u16 species)
{
    u32 i;

    for (i = 0; i < EVOS_PER_MON; i++)
    {
        if (gEvolutionTable[species][i].method == EVO_ITEM && gEvolutionTable[species][i].param == ITEM_MOON_STONE)
            return TRUE;
    }
    return FALSE;
}

u8 DittoGetJohtoBallMultiplier(u16 ball)
{
    u8 target = BATTLE_OPPOSITE(gBattlerAttacker);
    u16 targetSpecies = gBattleMons[target].species;
    u8 userLevel = gBattleMons[gBattlerAttacker].level;
    u8 targetLevel = gBattleMons[target].level;

    switch (ball)
    {
    case ITEM_LEVEL_BALL:
        if (userLevel > targetLevel * 4)
            return 80;
        if (userLevel > targetLevel * 2)
            return 40;
        if (userLevel > targetLevel)
            return 20;
        return 10;
    case ITEM_LURE_BALL:
        return gDittoFishingBattle ? 30 : 10;
    case ITEM_MOON_BALL:
        return EvolvesWithMoonStone(targetSpecies) ? 40 : 10;
    case ITEM_FAST_BALL:
        return gSpeciesInfo[targetSpecies].baseSpeed >= 100 ? 40 : 10;
    case ITEM_LOVE_BALL:
    {
        u8 userGender, targetGender;

        if (gBattleMons[gBattlerAttacker].species != targetSpecies)
            return 10;
        userGender = GetGenderFromSpeciesAndPersonality(gBattleMons[gBattlerAttacker].species, gBattleMons[gBattlerAttacker].personality);
        targetGender = GetGenderFromSpeciesAndPersonality(targetSpecies, gBattleMons[target].personality);
        if (userGender == MON_GENDERLESS || targetGender == MON_GENDERLESS || userGender == targetGender)
            return 10;
        return 80;
    }
    case ITEM_FRIEND_BALL:
    case ITEM_HEAVY_BALL:
    default:
        return 10;
    }
}

u8 DittoAdjustCatchRateForBall(u16 ball, u8 catchRate)
{
    if (ball == ITEM_HEAVY_BALL)
    {
        u16 species = gBattleMons[BATTLE_OPPOSITE(gBattlerAttacker)].species;
        u16 weight = gPokedexEntries[SpeciesToNationalPokedexNum(species)].weight; // hectograms
        s16 rate = catchRate;

        if (weight < 2048)
            rate -= 20;
        else if (weight >= 4096)
            rate += 30;
        else if (weight >= 3072)
            rate += 20;
        if (rate < 1)
            rate = 1;
        if (rate > 255)
            rate = 255;
        return rate;
    }
    return catchRate;
}

u16 DittoStoredBallItem(u16 ball)
{
    if (IS_JOHTO_BALL_ITEM(ball))
        return ITEM_POKE_BALL;
    return ball;
}

void DittoOnBallCatch(struct Pokemon *mon, u16 ball)
{
    if (ball == ITEM_FRIEND_BALL)
    {
        u8 friendship = 200;
        SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    }
}
