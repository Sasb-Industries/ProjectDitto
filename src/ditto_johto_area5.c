#include "global.h"
#include "pokemon.h"
#include "pokedex.h"
#include "string_util.h"
#include "event_data.h"
#include "constants/items.h"
#include "constants/species.h"
#include "constants/party_menu.h"
#include "constants/flags.h"

// Project Ditto: Johto area 5 (Olivine, Cianwood).
//
// Mania's Shuckle (Crystal's GiveShuckle and ReturnShuckie, engine/events/shuckle.asm). The mon is
// SHUCKLE "SHUCKIE", OT MANIA, ID 518, holding a berry, at the top of its stage's wild band
// (tools/ditto/johto_levels.py "chuck": 60-63), not Crystal's level 15.

#define MANIA_SHUCKLE_LEVEL 63
#define MANIA_OT_ID 518
#define MANIA_HAPPY_FRIENDSHIP 150

// Results of DittoManiaCheckShuckle (keep in step with include/constants/ditto_johto_story.h)
#define SHUCKIE_WRONG_MON 0
#define SHUCKIE_REFUSED   1
#define SHUCKIE_HAPPY     2
#define SHUCKIE_FAINTED   3
#define SHUCKIE_RETURNED  4

static const u8 sText_ShuckieName[] = _("SHUCKIE");
static const u8 sText_ManiaOtName[] = _("MANIA");

// Puts the Shuckle in the party. gSpecialVar_Result: TRUE if it was given, FALSE if the party is full.
void DittoGiveManiaShuckle(void)
{
    struct Pokemon mon;
    u8 count = CalculatePlayerPartyCount();
    u16 item = ITEM_ORAN_BERRY;
    u8 gender = MALE;

    if (count >= PARTY_SIZE)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    CreateMon(&mon, SPECIES_SHUCKLE, MANIA_SHUCKLE_LEVEL, USE_RANDOM_IVS, FALSE, 0, OT_ID_PRESET, MANIA_OT_ID);
    SetMonData(&mon, MON_DATA_NICKNAME, sText_ShuckieName);
    SetMonData(&mon, MON_DATA_OT_NAME, sText_ManiaOtName);
    SetMonData(&mon, MON_DATA_OT_GENDER, &gender);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    gPlayerParty[count] = mon;
    CalculatePlayerPartyCount();
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_SHUCKLE), FLAG_SET_SEEN);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_SHUCKLE), FLAG_SET_CAUGHT);
    FlagSet(FLAG_UNUSED_0x95E); // FLAG_DITTO_GOT_SHUCKIE_TODAY
    gSpecialVar_Result = TRUE;
}

// gSpecialVar_0x8004 is the party slot the player picked (PARTY_NOTHING_CHOSEN: backed out). Takes the
// Shuckle back when it is Mania's, alive and not yet fond of the player. Result: SHUCKIE_*.
void DittoManiaCheckShuckle(void)
{
    u8 slot = gSpecialVar_0x8004;
    struct Pokemon *mon;
    u8 otName[PLAYER_NAME_LENGTH + 1];
    u8 i;

    if (slot >= PARTY_SIZE)
    {
        gSpecialVar_Result = SHUCKIE_REFUSED;
        return;
    }
    mon = &gPlayerParty[slot];
    GetMonData(mon, MON_DATA_OT_NAME, otName);
    if (GetMonData(mon, MON_DATA_SPECIES, NULL) != SPECIES_SHUCKLE
     || GetMonData(mon, MON_DATA_OT_ID, NULL) != MANIA_OT_ID
     || StringCompare(otName, sText_ManiaOtName) != 0)
    {
        gSpecialVar_Result = SHUCKIE_WRONG_MON;
        return;
    }
    if (GetMonData(mon, MON_DATA_HP, NULL) == 0)
    {
        gSpecialVar_Result = SHUCKIE_FAINTED;
        return;
    }
    if (GetMonData(mon, MON_DATA_FRIENDSHIP, NULL) >= MANIA_HAPPY_FRIENDSHIP)
    {
        gSpecialVar_Result = SHUCKIE_HAPPY;
        return;
    }
    for (i = slot; i < PARTY_SIZE - 1; i++)
        gPlayerParty[i] = gPlayerParty[i + 1];
    ZeroMonData(&gPlayerParty[PARTY_SIZE - 1]);
    CalculatePlayerPartyCount();
    gSpecialVar_Result = SHUCKIE_RETURNED;
}
