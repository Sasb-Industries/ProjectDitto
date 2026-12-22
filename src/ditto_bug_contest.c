#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "ditto_clock.h"
#include "event_data.h"
#include "item.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "text.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "ditto_bug_contest.h"

// Project Ditto: Crystal's Bug-Catching Contest (Area 3b), playable on any day, once a day.
//
// How it works (the player-visible rules are Crystal's; the engine parts are ours):
// - The contest is a normal wild battle. VAR_JOHTO_BUG_CONTEST_PHASE is 1 while it runs. As in Crystal
//   the start menu has RETIRE in place of SAVE, so a contest is never saved halfway.
// - Only the Pokemon that was first in the party at the start competes (found again by its personality
//   if the party is reordered). The others never leave the save block: for the length of a battle only
//   they are moved to EWRAM and their slots emptied, then put back on every exit. A battle cannot be
//   saved, so nothing is ever lost.
// - 20 PARK BALLS are 20 SAFARI BALLS in the bag; the bag is limited to them in a contest battle. The
//   ball count is the bag's count. The contest ends after a battle if none are left.
// - The time limit is steps (BUG_CONTEST_STEPS, in a saved var), the way the Safari Zone's is, because a
//   real-time limit would not work with a pinned test clock.
// - A caught Pokemon is not given to the player. It is written into the first free PC slot at once, with
//   its Crystal score, and the player is asked whether to swap it for the one already kept. At the end the kept Pokemon goes to the party if
//   there is room, otherwise it stays in the box.
// - Wild Pokemon come from sContestMons, Crystal's data/wild/bug_contest_mons.asm, levels scaled into
//   Whitney's wild band (56-59) the way import_crystal_wild.py scales a table: the table's lowest level
//   (7) becomes 56 and its highest (18) 59.
// - The computer contestants keep Crystal's scores (226 to 368), made for Pokemon of level 9 to 18. So
//   the player's catch is scored at the level it would have had in Crystal (ScoringCopy).

#define CATCH_BOX  (VarGet(VAR_JOHTO_BUG_CONTEST_CATCH) / IN_BOX_COUNT)
#define CATCH_SLOT (VarGet(VAR_JOHTO_BUG_CONTEST_CATCH) % IN_BOX_COUNT)
#define BUG_CONTEST_BALLS       20
#define BUG_CONTEST_STEPS       1500
#define NUM_CONTESTANTS         10
#define NUM_CONTEST_MONS        10
// Crystal: 20% a step on ordinary grass. Emerald's rate scale is rate * 16 / 2880.
#define BUG_CONTEST_ENCOUNTER_RATE (36 * 16)

EWRAM_DATA u8 gDittoBugContestBattle = FALSE;
static EWRAM_DATA u8 sEntrantSlot = 0;
static EWRAM_DATA struct Pokemon sEntrantRest[PARTY_SIZE] = {0}; // the party while a contest battle runs
static EWRAM_DATA u16 sCandidateScore = 0;

// Results of DittoBugContestCheckEntry
enum { ENTRY_OK, ENTRY_FAINTED, ENTRY_EGG, ENTRY_NO_BOX_ROOM, ENTRY_NO_BAG_ROOM };

struct ContestWildMon
{
    u8 percent;
    u16 species;
    u8 minLevel;
    u8 maxLevel;
};

static const struct ContestWildMon sContestMons[NUM_CONTEST_MONS] =
{
    { 20, SPECIES_CATERPIE,   56, 59 },
    { 20, SPECIES_WEEDLE,     56, 59 },
    { 10, SPECIES_METAPOD,    57, 59 },
    { 10, SPECIES_KAKUNA,     57, 59 },
    {  5, SPECIES_BUTTERFREE, 57, 58 },
    {  5, SPECIES_BEEDRILL,   57, 58 },
    { 10, SPECIES_VENONAT,    57, 58 },
    { 10, SPECIES_PARAS,      57, 59 },
    {  5, SPECIES_SCYTHER,    58, 58 },
    {  5, SPECIES_PINSIR,     58, 58 },
};

// Crystal's computer contestants (data/events/bug_contest_winners.asm): who they are, and the
// three Pokemon and scores one of them may bring (one is picked at random, then 0-7 is added).
struct ContestContestant
{
    const u8 *name;
    struct { u16 species; u16 score; } mon[3];
};

static const u8 sName_Don[]     = _("BUG CATCHER DON");
static const u8 sName_Ed[]      = _("BUG CATCHER ED");
static const u8 sName_Nick[]    = _("COOLTRAINER NICK");
static const u8 sName_William[] = _("POKéFAN WILLIAM");
static const u8 sName_Benny[]   = _("BUG CATCHER BENNY");
static const u8 sName_Barry[]   = _("CAMPER BARRY");
static const u8 sName_Cindy[]   = _("PICNICKER CINDY");
static const u8 sName_Josh[]    = _("BUG CATCHER JOSH");
static const u8 sName_Samuel[]  = _("YOUNGSTER SAMUEL");
static const u8 sName_Kipp[]    = _("SCHOOLBOY KIPP");

static const struct ContestContestant sContestants[NUM_CONTESTANTS] =
{
    { sName_Don,     { { SPECIES_KAKUNA, 300 },     { SPECIES_METAPOD, 285 },    { SPECIES_CATERPIE, 226 } } },
    { sName_Ed,      { { SPECIES_BUTTERFREE, 286 }, { SPECIES_BUTTERFREE, 251 }, { SPECIES_CATERPIE, 237 } } },
    { sName_Nick,    { { SPECIES_SCYTHER, 357 },    { SPECIES_BUTTERFREE, 349 }, { SPECIES_PINSIR, 368 } } },
    { sName_William, { { SPECIES_PINSIR, 332 },     { SPECIES_BUTTERFREE, 324 }, { SPECIES_VENONAT, 321 } } },
    { sName_Benny,   { { SPECIES_BUTTERFREE, 318 }, { SPECIES_WEEDLE, 295 },     { SPECIES_CATERPIE, 285 } } },
    { sName_Barry,   { { SPECIES_PINSIR, 366 },     { SPECIES_VENONAT, 329 },    { SPECIES_KAKUNA, 314 } } },
    { sName_Cindy,   { { SPECIES_BUTTERFREE, 341 }, { SPECIES_METAPOD, 301 },    { SPECIES_CATERPIE, 264 } } },
    { sName_Josh,    { { SPECIES_SCYTHER, 326 },    { SPECIES_BUTTERFREE, 292 }, { SPECIES_METAPOD, 282 } } },
    { sName_Samuel,  { { SPECIES_WEEDLE, 270 },     { SPECIES_PINSIR, 282 },     { SPECIES_CATERPIE, 251 } } },
    { sName_Kipp,    { { SPECIES_VENONAT, 267 },    { SPECIES_PARAS, 254 },      { SPECIES_KAKUNA, 259 } } },
};

// The results of one judging: first, second, third place (index 0 = first). who: 0 = the player,
// else the contestant number + 1.
static struct
{
    u8 who;
    u16 species;
    u16 score;
} sPlaces[3];

static const u8 sText_Lv[] = _(" Lv. ");
static const u8 sText_Sunday[]    = _("Sunday");
static const u8 sText_Monday[]    = _("Monday");
static const u8 sText_Tuesday[]   = _("Tuesday");
static const u8 sText_Wednesday[] = _("Wednesday");
static const u8 sText_Thursday[]  = _("Thursday");
static const u8 sText_Friday[]    = _("Friday");
static const u8 sText_Saturday[]  = _("Saturday");
static const u8 *const sWeekdayNames[] =
{
    sText_Sunday, sText_Monday, sText_Tuesday, sText_Wednesday, sText_Thursday, sText_Friday, sText_Saturday,
};

extern const u8 DittoBugContest_EventScript_TimeUp[];
extern const u8 DittoBugContest_EventScript_Fainted[];
extern const u8 DittoBugContest_EventScript_Retire[];

static u8 EntrantSlot(void);
static bool8 EntrantCanBattle(void);
extern const u8 DittoBugContest_EventScript_AfterBattle[];

// Contestant n's hide flags (generated, contiguous): the A objects in the park, the B ones in the gate.
#define CONTESTANT_FLAG_A(n) (FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_1A + (n))
#define CONTESTANT_FLAG_B(n) (FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_1B + (n))

bool8 DittoBugContestActive(void)
{
    return VarGet(VAR_JOHTO_BUG_CONTEST_PHASE) == BUG_CONTEST_PHASE_RUNNING;
}

// ---- Step timer ----

bool8 DittoBugContestTakeStep(void)
{
    u16 steps;

    if (!DittoBugContestActive())
        return FALSE;
    steps = VarGet(VAR_JOHTO_BUG_CONTEST_STEPS);
    if (steps > 0)
        steps--;
    VarSet(VAR_JOHTO_BUG_CONTEST_STEPS, steps);
    if (!EntrantCanBattle()) // poison in the field: the contest is over for the player
    {
        ScriptContext_SetupScript(DittoBugContest_EventScript_Fainted);
        return TRUE;
    }
    if (steps == 0)
    {
        ScriptContext_SetupScript(DittoBugContest_EventScript_TimeUp);
        return TRUE;
    }
    return FALSE;
}

void DittoBugContestRetirePrompt(void)
{
    ScriptContext_SetupScript(DittoBugContest_EventScript_Retire);
}

// ---- Wild Pokemon ----

void DittoBugContestPickWildMon(u16 *species, u8 *level)
{
    u8 roll = Random() % 100;
    u8 i;
    const struct ContestWildMon *mon;

    for (i = 0; i < NUM_CONTEST_MONS - 1; i++)
    {
        if (roll < sContestMons[i].percent)
            break;
        roll -= sContestMons[i].percent;
    }
    mon = &sContestMons[i];
    *species = mon->species;
    *level = mon->minLevel + Random() % (mon->maxLevel - mon->minLevel + 1);
}

static u8 EntrantSlot(void)
{
    u16 id = VarGet(VAR_JOHTO_BUG_CONTEST_ENTRANT);
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
         && (u16)GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY) == id)
            return i;
    return 0;
}

static bool8 EntrantCanBattle(void)
{
    return GetMonData(&gPlayerParty[EntrantSlot()], MON_DATA_HP) != 0;
}

bool8 DittoBugContestEncounterRoll(void)
{
    if (!EntrantCanBattle())
        return FALSE;
    return (Random() % 2880) < BUG_CONTEST_ENCOUNTER_RATE;
}

// ---- Battle ----

// Called when a wild battle begins in a contest: the competing Pokemon is left alone in slot 0.
void DittoBugContestStartBattle(void)
{
    u8 i;

    gDittoBugContestBattle = TRUE;
    sEntrantSlot = EntrantSlot();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        sEntrantRest[i] = gPlayerParty[i];
        if (i != 0)
            ZeroMonData(&gPlayerParty[i]);
    }
    gPlayerParty[0] = sEntrantRest[sEntrantSlot];
    CalculatePlayerPartyCount();
}

// Called when a contest battle ends, on every exit (before anything else reads the party).
void DittoBugContestEndBattle(void)
{
    struct Pokemon shedinja;
    u8 i, count;

    if (!gDittoBugContestBattle)
        return;
    gDittoBugContestBattle = FALSE;
    sEntrantRest[sEntrantSlot] = gPlayerParty[0]; // its HP, experience and level from the battle
    // A NINCADA that evolved after the battle left its SHEDINJA in the empty slot 1: keep it if the
    // real party has a free slot (vanilla's rule).
    shedinja = gPlayerParty[1];
    for (i = 0; i < PARTY_SIZE; i++)
        gPlayerParty[i] = sEntrantRest[i];
    count = CalculatePlayerPartyCount();
    if (GetMonData(&shedinja, MON_DATA_SPECIES) != SPECIES_NONE && count < PARTY_SIZE)
    {
        gPlayerParty[count] = shedinja;
        CalculatePlayerPartyCount();
    }
}

const u8 *DittoBugContestAfterBattleScript(void)
{
    return DittoBugContest_EventScript_AfterBattle;
}

// ---- Scores ----

// The catch as Crystal would have had it: level 56..59 goes back to 9, 11, 14, 17, HP in proportion.
static void ScoringCopy(struct Pokemon *mon, struct Pokemon *copy)
{
    u8 level = 9 + (GetMonData(mon, MON_DATA_LEVEL) - 56) * 8 / 3;
    u32 exp = gExperienceTables[gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate][level];
    u32 hp = GetMonData(mon, MON_DATA_HP);
    u32 maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    u16 scaledHp;

    *copy = *mon;
    SetMonData(copy, MON_DATA_EXP, &exp);
    CalculateMonStats(copy);
    scaledHp = hp * GetMonData(copy, MON_DATA_MAX_HP) / maxHp;
    SetMonData(copy, MON_DATA_HP, &scaledHp);
}

static u16 ComputeScore(struct Pokemon *caught)
{
    struct Pokemon scoring, *mon = &scoring;
    u32 score = 0;
    u8 atkDv, defDv, spdDv, spcDv;

    ScoringCopy(caught, &scoring);
    atkDv = GetMonData(mon, MON_DATA_ATK_IV) >> 1;
    defDv = GetMonData(mon, MON_DATA_DEF_IV) >> 1;
    spdDv = GetMonData(mon, MON_DATA_SPEED_IV) >> 1;
    spcDv = GetMonData(mon, MON_DATA_SPATK_IV) >> 1;

    // Crystal's ContestScore: Max HP x4, the five other stats, one point or more for the DVs'
    // second bit (Gen 3 IVs halved make a DV), remaining HP / 8 and one for a held item.
    score += GetMonData(mon, MON_DATA_MAX_HP) * 4;
    score += GetMonData(mon, MON_DATA_ATK);
    score += GetMonData(mon, MON_DATA_DEF);
    score += GetMonData(mon, MON_DATA_SPEED);
    score += GetMonData(mon, MON_DATA_SPATK);
    score += GetMonData(mon, MON_DATA_SPDEF);
    score += 16 * ((defDv >> 1) & 1) + 8 * ((atkDv >> 1) & 1) + 4 * ((spcDv >> 1) & 1) + ((spdDv >> 1) & 1);
    score += GetMonData(mon, MON_DATA_HP) / 8;
    if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
        score += 1;
    return score;
}

// ---- The officer ----

// VAR_RESULT: ENTRY_*. gStringVar2 gets the first Pokemon's name.
void DittoBugContestCheckEntry(void)
{
    struct Pokemon *first = &gPlayerParty[0];
    u8 box;

    GetMonData(first, MON_DATA_NICKNAME, gStringVar2);
    StringGet_Nickname(gStringVar2);
    gSpecialVar_Result = ENTRY_OK;
    if (GetMonData(first, MON_DATA_IS_EGG))
    {
        gSpecialVar_Result = ENTRY_EGG;
        return;
    }
    if (GetMonData(first, MON_DATA_HP) == 0)
    {
        gSpecialVar_Result = ENTRY_FAINTED;
        return;
    }
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        if (GetFirstFreeBoxSpot(box) != -1)
            break;
    }
    if (box == TOTAL_BOXES_COUNT)
        gSpecialVar_Result = ENTRY_NO_BOX_ROOM;
    else if (!CheckBagHasSpace(ITEM_SAFARI_BALL, BUG_CONTEST_BALLS))
        gSpecialVar_Result = ENTRY_NO_BAG_ROOM;
}

void DittoBugContestWeekdayName(void)
{
    StringCopy(gStringVar1, sWeekdayNames[GetDittoWeekdayValue()]);
}

// Five of the ten contestants take part: the A objects (in the park) of the others are hidden.
static void SelectContestants(void)
{
    u8 i, n;

    for (i = 0; i < NUM_CONTESTANTS; i++)
        FlagClear(CONTESTANT_FLAG_A(i));
    for (n = 0; n < 5; )
    {
        i = Random() % NUM_CONTESTANTS;
        if (!FlagGet(CONTESTANT_FLAG_A(i)))
        {
            FlagSet(CONTESTANT_FLAG_A(i));
            n++;
        }
    }
}

void DittoBugContestBegin(void)
{
    AddBagItem(ITEM_SAFARI_BALL, BUG_CONTEST_BALLS);
    VarSet(VAR_JOHTO_BUG_CONTEST_STEPS, BUG_CONTEST_STEPS);
    VarSet(VAR_JOHTO_BUG_CONTEST_CATCH, 0);
    VarSet(VAR_JOHTO_BUG_CONTEST_ENTRANT, GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY));
    VarSet(VAR_JOHTO_BUG_CONTEST_SCORE, 0);
    FlagClear(FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON);
    VarSet(VAR_JOHTO_BUG_CONTEST_PHASE, BUG_CONTEST_PHASE_RUNNING);
    SelectContestants();
}

// ---- After a battle ----

// VAR_RESULT: 0 nothing to ask, 1 the first catch was kept, 2 ask whether to swap it for the new one.
// gStringVar1 is the new Pokemon's name, gStringVar2 the kept one's, 3 and 4 their levels and
// gStringVar... see the script. VAR_0x8004 is 1 if there are no balls left.
void DittoBugContestAfterBattle(void)
{
    struct Pokemon *mon = &gEnemyParty[0];

    gSpecialVar_Result = 0;
    gSpecialVar_0x8004 = !CheckBagHasItem(ITEM_SAFARI_BALL, 1);
    if (gBattleOutcome != B_OUTCOME_CAUGHT)
        return;

    sCandidateScore = ComputeScore(mon);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    if (!FlagGet(FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON))
    {
        s16 slot;
        u8 box;

        for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        {
            slot = GetFirstFreeBoxSpot(box);
            if (slot != -1)
                break;
        }
        if (box == TOTAL_BOXES_COUNT)
            return; // cannot happen: the officer checked for room
        VarSet(VAR_JOHTO_BUG_CONTEST_CATCH, box * IN_BOX_COUNT + slot);
        VarSet(VAR_JOHTO_BUG_CONTEST_SCORE, sCandidateScore);
        DittoBugContestStoreCandidate();
        FlagSet(FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON);
        gSpecialVar_Result = 1;
    }
    else
    {
        struct Pokemon kept;
        u8 *str;

        // gStringVar1: the kept one's name; 2: "<name> Lv. n" for the kept one; 3: the same for the new one
        BoxMonAtToMon(CATCH_BOX, CATCH_SLOT, &kept);
        GetMonData(&kept, MON_DATA_NICKNAME, gStringVar1);
        StringGet_Nickname(gStringVar1);
        str = StringCopy(gStringVar2, gStringVar1);
        str = StringAppend(str, sText_Lv);
        ConvertIntToDecimalStringN(str, GetMonData(&kept, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
        GetMonData(mon, MON_DATA_NICKNAME, gStringVar3);
        StringGet_Nickname(gStringVar3);
        str = StringAppend(gStringVar3, sText_Lv);
        ConvertIntToDecimalStringN(str, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
        gSpecialVar_Result = 2;
    }
}

// Writes the Pokemon just caught (gEnemyParty[0]) into the contest slot, as the player's own.
void DittoBugContestStoreCandidate(void)
{
    struct Pokemon mon = gEnemyParty[0];

    SetMonData(&mon, MON_DATA_OT_NAME, gSaveBlock2Ptr->playerName);
    SetMonData(&mon, MON_DATA_OT_GENDER, &gSaveBlock2Ptr->playerGender);
    SetMonData(&mon, MON_DATA_OT_ID, gSaveBlock2Ptr->playerTrainerId);
    SetBoxMonAt(CATCH_BOX, CATCH_SLOT, &mon.box);
}

// The player chose to swap: the new Pokemon replaces the kept one in the same slot.
void DittoBugContestKeepNew(void)
{
    VarSet(VAR_JOHTO_BUG_CONTEST_SCORE, sCandidateScore);
    DittoBugContestStoreCandidate();
}

// ---- The end ----

// Takes the PARK BALLS back and moves to the results.
static void FinishRun(void)
{
    u16 balls = CountTotalItemQuantityInBag(ITEM_SAFARI_BALL);

    if (balls != 0)
        RemoveBagItem(ITEM_SAFARI_BALL, balls);
    VarSet(VAR_JOHTO_BUG_CONTEST_STEPS, 0);
    VarSet(VAR_JOHTO_BUG_CONTEST_PHASE, BUG_CONTEST_PHASE_RESULTS);
}

void DittoBugContestFinish(void)
{
    FinishRun();
}

// A blackout in the park: no money is lost (Crystal), the party is healed, and the player is taken to the
// results at the Route 36 gate instead of the last Pokemon Center.
bool8 DittoBugContestHandleWhiteOut(void)
{
    if (!DittoBugContestActive())
        return FALSE;
    FinishRun();
    SetWarpDestination(MAP_GROUP(MAP_ROUTE_36_NATIONAL_PARK_GATE), MAP_NUM(MAP_ROUTE_36_NATIONAL_PARK_GATE), WARP_ID_NONE, 1, 5);
    return TRUE;
}

// Sets up the Route 36 gate: VAR_TEMP_1 (VAR_RESULT) is 1 when the player walks in during a contest
// (asks to finish), 2 when the results are due. For the results, the contestants who took part
// appear (their B objects are shown).
void DittoBugContestGateSetup(void)
{
    u8 i;
    u16 phase = VarGet(VAR_JOHTO_BUG_CONTEST_PHASE);

    gSpecialVar_Result = 0;
    if (phase == BUG_CONTEST_PHASE_RUNNING)
        gSpecialVar_Result = 1;
    else if (phase == BUG_CONTEST_PHASE_RESULTS)
        gSpecialVar_Result = 2;
    for (i = 0; i < NUM_CONTESTANTS; i++)
    {
        // Crystal: a B object is shown while the results are read if its A object was in the park.
        if (phase == BUG_CONTEST_PHASE_RESULTS && !FlagGet(CONTESTANT_FLAG_A(i)))
            FlagClear(CONTESTANT_FLAG_B(i));
        else if (phase != BUG_CONTEST_PHASE_RESULTS)
            FlagSet(CONTESTANT_FLAG_B(i));
    }
}

// ---- Judging ----

static u8 PlaceOfPlayer(void)
{
    u8 i;

    for (i = 0; i < 3; i++)
        if (sPlaces[i].who == 0)
            return i + 1;
    return 0;
}

static void ConsiderPlace(u8 who, u16 species, u16 score)
{
    u8 i, j;

    // Crystal's DetermineContestWinners: a tie goes to whoever is already placed.
    for (i = 0; i < 3; i++)
    {
        if (score > sPlaces[i].score)
        {
            for (j = 2; j > i; j--)
                sPlaces[j] = sPlaces[j - 1];
            sPlaces[i].who = who;
            sPlaces[i].species = species;
            sPlaces[i].score = score;
            return;
        }
    }
}

// Judges the contest: VAR_RESULT is the player's place (1 to 3), or 0 if the player did not place.
void DittoBugContestJudge(void)
{
    u8 i;

    for (i = 0; i < 3; i++)
    {
        sPlaces[i].who = 0xFF;
        sPlaces[i].species = SPECIES_NONE;
        sPlaces[i].score = 0;
    }
    for (i = 0; i < NUM_CONTESTANTS; i++)
    {
        u8 pick;

        if (FlagGet(CONTESTANT_FLAG_A(i)))
            continue; // not in this contest
        pick = Random() % 3;
        ConsiderPlace(i + 1, sContestants[i].mon[pick].species, sContestants[i].mon[pick].score + (Random() & 7));
    }
    // The player goes in last, so a tie is lost to a computer contestant (Crystal does the same).
    if (FlagGet(FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON))
    {
        struct Pokemon kept;

        BoxMonAtToMon(CATCH_BOX, CATCH_SLOT, &kept);
        ConsiderPlace(0, GetMonData(&kept, MON_DATA_SPECIES), VarGet(VAR_JOHTO_BUG_CONTEST_SCORE));
    }
    gSpecialVar_Result = PlaceOfPlayer();
}

// Loads place VAR_0x8004 (1 to 3) into gStringVar1 (who), 2 (the Pokemon) and 3 (the score).
void DittoBugContestLoadPlace(void)
{
    u8 i = gSpecialVar_0x8004 - 1;

    if (sPlaces[i].who == 0xFF) // nobody placed (only when a test leaves fewer than three in)
    {
        gStringVar1[0] = gStringVar2[0] = gStringVar3[0] = EOS;
        return;
    }
    if (sPlaces[i].who == 0)
        StringCopy(gStringVar1, gSaveBlock2Ptr->playerName);
    else
        StringCopy(gStringVar1, sContestants[sPlaces[i].who - 1].name);
    StringCopy(gStringVar2, gSpeciesNames[sPlaces[i].species]);
    ConvertIntToDecimalStringN(gStringVar3, sPlaces[i].score, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Hands the kept Pokemon over. VAR_RESULT: 0 none was caught, 1 it joined the party, 2 the party was
// full and it stays in its box.
void DittoBugContestDeliver(void)
{
    struct Pokemon mon;
    u8 box, slot;
    u8 count;

    gSpecialVar_Result = 0;
    if (!FlagGet(FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON))
        return;
    box = CATCH_BOX;
    slot = CATCH_SLOT;
    count = CalculatePlayerPartyCount();
    if (count >= PARTY_SIZE)
    {
        gSpecialVar_Result = 2;
        return;
    }
    BoxMonAtToMon(box, slot, &mon);
    ZeroBoxMonAt(box, slot);
    gPlayerParty[count] = mon;
    CalculatePlayerPartyCount();
    gSpecialVar_Result = 1;
}

// Closes the contest for the day: all the contestants gone, the state cleared, today's entry used up.
void DittoBugContestCleanup(void)
{
    u8 i;

    for (i = 0; i < NUM_CONTESTANTS; i++)
    {
        FlagSet(CONTESTANT_FLAG_A(i));
        FlagSet(CONTESTANT_FLAG_B(i));
    }
    FlagClear(FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON);
    VarSet(VAR_JOHTO_BUG_CONTEST_CATCH, 0);
    VarSet(VAR_JOHTO_BUG_CONTEST_ENTRANT, 0);
    VarSet(VAR_JOHTO_BUG_CONTEST_SCORE, 0);
    VarSet(VAR_JOHTO_BUG_CONTEST_STEPS, 0);
    VarSet(VAR_JOHTO_BUG_CONTEST_PHASE, BUG_CONTEST_PHASE_NONE);
    FlagSet(FLAG_DITTO_BUG_CONTEST_DONE_TODAY);
}

// For the prize: gStringVar2 = the item's name, VAR_RESULT = the item (0 = the consolation berry).
void DittoBugContestPrize(void)
{
    u16 item;

    switch (gSpecialVar_0x8004)
    {
    case 1: item = ITEM_SUN_STONE; break;
    case 2: item = ITEM_EVERSTONE; break;
    case 3: item = ITEM_SITRUS_BERRY; break;
    default: item = ITEM_ORAN_BERRY; break;
    }
    CopyItemName(item, gStringVar2);
    gSpecialVar_Result = item;
}
