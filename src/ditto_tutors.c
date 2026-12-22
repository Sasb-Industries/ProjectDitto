#include "global.h"
#include "event_data.h"
#include "field_specials.h"
#include "pokemon.h"
#include "string_util.h"
#include "data.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/species.h"
#include "constants/flags.h"
#include "constants/ditto_kanto_story.h"

// Project Ditto: FireRed's Cape Brink check. TRUE if the lead is a VENUSAUR, CHARIZARD or
// BLASTOISE with full friendship whose move has not been taught yet; VAR_0x8005 is then its
// tutor id and STR_VAR_1 / STR_VAR_2 the Pokemon's species name and the move.
bool8 DittoCapeBrinkMoveForLead(void)
{
    static const struct { u16 species, move, flag; u8 tutor; } sMoves[] =
    {
        {SPECIES_VENUSAUR, MOVE_FRENZY_PLANT, FLAG_KANTO_STORY_TUTOR_FRENZY_PLANT, TUTOR_MOVE_FRENZY_PLANT},
        {SPECIES_CHARIZARD, MOVE_BLAST_BURN, FLAG_KANTO_STORY_TUTOR_BLAST_BURN, TUTOR_MOVE_BLAST_BURN},
        {SPECIES_BLASTOISE, MOVE_HYDRO_CANNON, FLAG_KANTO_STORY_TUTOR_HYDRO_CANNON, TUTOR_MOVE_HYDRO_CANNON},
    };
    struct Pokemon *mon = &gPlayerParty[GetLeadMonIndex()];
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMoves); i++)
    {
        if (sMoves[i].species != species)
            continue;
        if (GetMonData(mon, MON_DATA_FRIENDSHIP) != MAX_FRIENDSHIP || FlagGet(sMoves[i].flag))
            return FALSE;
        gSpecialVar_0x8005 = sMoves[i].tutor;
        StringCopy(gStringVar2, gMoveNames[sMoves[i].move]);
        return TRUE;
    }
    return FALSE;
}
