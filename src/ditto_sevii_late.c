// Project Ditto: small helpers for the hand scripts of Sevii Islands 4-7.
#include "global.h"
#include "data.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "fldeff.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "ditto_sevii_late.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/species.h"

extern const u8 EventScript_DittoCutDottedDoor[];

// ---- Selphy (Resort Gorgeous): the requested species is kept in VAR_RESORT_GORGEOUS_REQUEST ----

static bool8 IsSeen(u16 species)
{
    if (species > SPECIES_CELEBI && species < SPECIES_TREECKO) // the unused OLD_UNOWN slots
        return FALSE;
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN);
}

// Keeps a standing request, or picks a seen species; buffers its name in STR_VAR_1.
void DittoSelphyRequestMon(void)
{
    u16 species = VarGet(VAR_RESORT_GORGEOUS_REQUEST);

    if (species == SPECIES_NONE)
    {
        u16 i, count = 0, pick;

        for (i = 1; i < NUM_SPECIES; i++)
            count += IsSeen(i) != 0;
        species = SPECIES_PIDGEY;
        if (count != 0)
        {
            pick = Random() % count;
            for (i = 1; i < NUM_SPECIES; i++)
            {
                if (IsSeen(i) && pick-- == 0)
                {
                    species = i;
                    break;
                }
            }
        }
        VarSet(VAR_RESORT_GORGEOUS_REQUEST, species);
    }
    StringCopy(gStringVar1, gSpeciesNames[species]);
}

static bool8 PartyHasSpecies(u16 species, bool8 ownOnly)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];

        if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) == species
         && (!ownOnly || GetMonData(mon, MON_DATA_OT_ID) == T1_READ_32(gSaveBlock2Ptr->playerTrainerId)))
            return TRUE;
    }
    return FALSE;
}

u16 DittoSelphyPartyHasRequest(void)
{
    return PartyHasSpecies(VarGet(VAR_RESORT_GORGEOUS_REQUEST), FALSE);
}

// VAR_0x8004: a species the player's own party is checked for.
u16 DittoPartyHasOwnSpecies(void)
{
    return PartyHasSpecies(gSpecialVar_0x8004, TRUE);
}

// FireRed's odds: a LUXURY BALL 70% of the time, else one of six rarer things.
u16 DittoSelphyReward(void)
{
    static const u16 sRewards[] =
    {
        ITEM_BIG_PEARL, ITEM_PEARL, ITEM_STARDUST, ITEM_STAR_PIECE, ITEM_NUGGET, ITEM_RARE_CANDY,
    };

    if (Random() % 100 >= 30)
        return ITEM_LUXURY_BALL;
    return sRewards[Random() % ARRAY_COUNT(sRewards)];
}

// ---- Tanoby Ruins: no wild Unown until the Tanoby Key is solved ----

bool8 DittoTanobyLocked(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    if (FlagGet(FLAG_KANTO_STORY_UNLOCKED_TANOBY))
        return FALSE;
    return map == MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER
        || map == MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER
        || map == MAP_SEVEN_ISLAND_TANOBY_RUINS_WEEPTH_CHAMBER
        || map == MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER
        || map == MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER
        || map == MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER
        || map == MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER;
}

// ---- Cut on Dotted Hole's door, as in FireRed: used from the tile in front of it, facing north ----

bool8 DittoCanCutDottedDoor(void)
{
    return !FlagGet(FLAG_KANTO_STORY_CUT_RUIN_VALLEY_DOOR)
        && ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum) == MAP_SIX_ISLAND_RUIN_VALLEY
        && gSaveBlock1Ptr->pos.x == 24
        && gSaveBlock1Ptr->pos.y == 25
        && GetPlayerFacingDirection() == DIR_NORTH;
}

void FieldCallback_DittoCutDottedDoor(void)
{
    ScriptContext_SetupScript(EventScript_DittoCutDottedDoor);
}

// ---- Unown: FireRed's letters for each chamber's twelve grass slots (its sUnownLetterSlots) ----

// The letter for a wild Unown of this slot on this map, plus 1; 0 outside the chambers.
u8 DittoUnownLetterForSlot(u8 slot)
{
    static const u16 sChambers[] =
    {
        MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER, MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER,
        MAP_SEVEN_ISLAND_TANOBY_RUINS_WEEPTH_CHAMBER, MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER,
        MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER, MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER,
        MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER,
    };
    // Letters as 0 = A .. 25 = Z, 26 = !, 27 = ?
    static const u8 sLetters[ARRAY_COUNT(sChambers)][12] =
    {
        { 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 27}, // A and ?
        { 2,  2,  2,  3,  3,  3,  7,  7,  7, 20, 20, 14}, // C D H U O
        {13, 13, 13, 13, 18, 18, 18, 18,  8,  8,  4,  4}, // N S I E
        {15, 15, 11, 11,  9,  9, 17, 17, 17, 16, 16, 16}, // P L J R Q
        {24, 24, 19, 19,  6,  6,  6,  5,  5,  5, 10, 10}, // Y T G F K
        {21, 21, 21, 22, 22, 22, 23, 23, 12, 12,  1,  1}, // V W X M B
        {25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 26}, // Z and !
    };
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sChambers); i++)
    {
        if (map == sChambers[i] && slot < 12)
            return sLetters[i][slot] + 1;
    }
    return 0;
}
