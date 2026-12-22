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
#include "constants/ditto_kanto_flags.h"
#include "constants/ditto_johto_story.h"

// Project Ditto: every one-time move tutor teaches three times in all instead of once. The count is
// per move, shared by the two tutors of a move where there are two.
#define TUTOR_LESSONS 3

static const struct { u8 tutor; u16 low, high; } sTutorCounts[] =
{
    {TUTOR_MOVE_SWAGGER, FLAG_MOVE_TUTOR_TAUGHT_SWAGGER, FLAG_JOHTO_TUTOR2_SWAGGER},
    {TUTOR_MOVE_ROLLOUT, FLAG_MOVE_TUTOR_TAUGHT_ROLLOUT, FLAG_JOHTO_TUTOR2_ROLLOUT},
    {TUTOR_MOVE_FURY_CUTTER, FLAG_MOVE_TUTOR_TAUGHT_FURY_CUTTER, FLAG_JOHTO_TUTOR2_FURY_CUTTER},
    {TUTOR_MOVE_SLEEP_TALK, FLAG_MOVE_TUTOR_TAUGHT_SLEEP_TALK, FLAG_JOHTO_TUTOR2_SLEEP_TALK},
    {TUTOR_MOVE_DYNAMIC_PUNCH, FLAG_MOVE_TUTOR_TAUGHT_DYNAMICPUNCH, FLAG_JOHTO_TUTOR2_DYNAMIC_PUNCH},
    {TUTOR_MOVE_SOFT_BOILED, FLAG_KANTO_TUTOR_SOFT_BOILED, FLAG_JOHTO_TUTOR2_SOFT_BOILED},
    {TUTOR_MOVE_COUNTER, FLAG_KANTO_TUTOR_COUNTER, FLAG_JOHTO_TUTOR2_COUNTER},
    {TUTOR_MOVE_BODY_SLAM, FLAG_KANTO_TUTOR_BODY_SLAM, FLAG_JOHTO_TUTOR2_BODY_SLAM},
    {TUTOR_MOVE_ROCK_SLIDE, FLAG_KANTO_TUTOR_ROCK_SLIDE, FLAG_JOHTO_TUTOR2_ROCK_SLIDE},
    {TUTOR_MOVE_MEGA_PUNCH, FLAG_KANTO_TUTOR_MEGA_PUNCH, FLAG_JOHTO_TUTOR2_MEGA_PUNCH},
    {TUTOR_MOVE_MEGA_KICK, FLAG_KANTO_TUTOR_MEGA_KICK, FLAG_JOHTO_TUTOR2_MEGA_KICK},
    {TUTOR_MOVE_SEISMIC_TOSS, FLAG_KANTO_TUTOR_SEISMIC_TOSS, FLAG_JOHTO_TUTOR2_SEISMIC_TOSS},
    {TUTOR_MOVE_THUNDER_WAVE, FLAG_KANTO_TUTOR_THUNDER_WAVE, FLAG_JOHTO_TUTOR2_THUNDER_WAVE},
    {TUTOR_MOVE_SWORDS_DANCE, FLAG_KANTO_TUTOR_SWORDS_DANCE, FLAG_JOHTO_TUTOR2_SWORDS_DANCE},
    {TUTOR_MOVE_DREAM_EATER, FLAG_KANTO_TUTOR_DREAM_EATER, FLAG_JOHTO_TUTOR2_DREAM_EATER},
    {TUTOR_MOVE_FRENZY_PLANT, FLAG_KANTO_STORY_TUTOR_FRENZY_PLANT, FLAG_JOHTO_TUTOR2_FRENZY_PLANT},
    {TUTOR_MOVE_BLAST_BURN, FLAG_KANTO_STORY_TUTOR_BLAST_BURN, FLAG_JOHTO_TUTOR2_BLAST_BURN},
    {TUTOR_MOVE_HYDRO_CANNON, FLAG_KANTO_STORY_TUTOR_HYDRO_CANNON, FLAG_JOHTO_TUTOR2_HYDRO_CANNON},
    {TUTOR_MOVE_DOUBLE_EDGE, FLAG_MOVE_TUTOR_TAUGHT_DOUBLE_EDGE, FLAG_KANTO_TUTOR_DOUBLE_EDGE},
    {TUTOR_MOVE_EXPLOSION, FLAG_MOVE_TUTOR_TAUGHT_EXPLOSION, FLAG_KANTO_TUTOR_EXPLOSION},
    {TUTOR_MOVE_METRONOME, FLAG_MOVE_TUTOR_TAUGHT_METRONOME, FLAG_KANTO_TUTOR_METRONOME},
    {TUTOR_MOVE_SUBSTITUTE, FLAG_MOVE_TUTOR_TAUGHT_SUBSTITUTE, FLAG_KANTO_TUTOR_SUBSTITUTE},
    {TUTOR_MOVE_MOONLIGHT, FLAG_DITTO_TUTOR_MOONLIGHT, FLAG_DITTO_TUTOR2_MOONLIGHT},
    {TUTOR_MOVE_MIMIC, FLAG_MOVE_TUTOR_TAUGHT_MIMIC, FLAG_KANTO_STORY_TUTOR_MIMIC},
};

static u32 LessonsGiven(u32 i)
{
    return FlagGet(sTutorCounts[i].low) + 2 * FlagGet(sTutorCounts[i].high);
}

// Lessons left for the tutor move in VAR_0x8005 (0-3).
u16 DittoTutorLessonsLeft(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTutorCounts); i++)
    {
        if (sTutorCounts[i].tutor == gSpecialVar_0x8005)
            return TUTOR_LESSONS - LessonsGiven(i);
    }
    return 0;
}

// Counts one lesson of the tutor move in VAR_0x8005.
void DittoTutorCountLesson(void)
{
    u32 i, n;

    for (i = 0; i < ARRAY_COUNT(sTutorCounts); i++)
    {
        if (sTutorCounts[i].tutor != gSpecialVar_0x8005)
            continue;
        n = LessonsGiven(i);
        if (n >= TUTOR_LESSONS)
            return;
        n++;
        if (n & 1)
            FlagSet(sTutorCounts[i].low);
        else
            FlagClear(sTutorCounts[i].low);
        if (n & 2)
            FlagSet(sTutorCounts[i].high);
    }
}

// Project Ditto: FireRed's Cape Brink check. TRUE if the lead is a VENUSAUR, CHARIZARD or
// BLASTOISE with full friendship whose move still has lessons left; VAR_0x8005 is then its
// tutor id and STR_VAR_1 / STR_VAR_2 the Pokemon's species name and the move.
bool8 DittoCapeBrinkMoveForLead(void)
{
    static const struct { u16 species, move; u8 tutor; } sMoves[] =
    {
        {SPECIES_VENUSAUR, MOVE_FRENZY_PLANT, TUTOR_MOVE_FRENZY_PLANT},
        {SPECIES_CHARIZARD, MOVE_BLAST_BURN, TUTOR_MOVE_BLAST_BURN},
        {SPECIES_BLASTOISE, MOVE_HYDRO_CANNON, TUTOR_MOVE_HYDRO_CANNON},
    };
    struct Pokemon *mon = &gPlayerParty[GetLeadMonIndex()];
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMoves); i++)
    {
        if (sMoves[i].species != species)
            continue;
        gSpecialVar_0x8005 = sMoves[i].tutor;
        if (GetMonData(mon, MON_DATA_FRIENDSHIP) != MAX_FRIENDSHIP || DittoTutorLessonsLeft() == 0)
            return FALSE;
        StringCopy(gStringVar2, gMoveNames[sMoves[i].move]);
        return TRUE;
    }
    return FALSE;
}
