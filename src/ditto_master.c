// Project Ditto: KIYO, the KARATE KING, trains one Pokemon at a time (docs/ditto/iv_master.md).
//
// The player picks a Pokemon and a stat and fights five one-on-one bouts in a row; winning all five
// makes that stat's IV 31. Before the Indigo league he takes one pupil, ever, and none above
// MASTER_MAX_LEVEL; after it he takes anyone and his Pokemon are at level 100.
//
// A bout is a Trainer Tower battle (BATTLE_TYPE_EREADER_TRAINER: no experience, no money, no blackout)
// with the bag shut. The pupil fights as a healed copy, alone in the party; the real party waits in
// EWRAM and comes back untouched, so nothing a bout does (fainting, a lost held item) is kept.
// Nothing can be saved during a bout.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_transition.h"
#include "ditto_master.h"
#include "ditto_trainer_tower.h"
#include "event_data.h"
#include "main.h"
#include "overworld.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "constants/battle.h"
#include "constants/ditto_johto_story.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/party_menu.h"
#include "constants/songs.h"
#include "constants/species.h"

#define MASTER_BOUTS       5
#define MASTER_MAX_LEVEL   75
#define MASTER_FIRST_LEVEL 68 // then 2 more each bout
#define MASTER_LATE_LEVEL  100

struct MasterMon
{
    u16 species;
    u16 moves[MAX_MON_MOVES];
};

EWRAM_DATA u8 gDittoMasterBattle = FALSE;
static EWRAM_DATA struct Pokemon sWaitingParty[PARTY_SIZE] = {0};

// What the stat is trained against, in the order of MON_DATA_HP_IV.
static const struct MasterMon sMasterMons[NUM_STATS][MASTER_BOUTS] =
{
    { // HP
        {SPECIES_HARIYAMA, {MOVE_CROSS_CHOP, MOVE_KNOCK_OFF, MOVE_ROCK_TOMB, MOVE_BULK_UP}},
        {SPECIES_WAILORD, {MOVE_SURF, MOVE_ICE_BEAM, MOVE_REST, MOVE_SLEEP_TALK}},
        {SPECIES_LAPRAS, {MOVE_SURF, MOVE_ICE_BEAM, MOVE_CONFUSE_RAY, MOVE_SING}},
        {SPECIES_VAPOREON, {MOVE_SURF, MOVE_ICE_BEAM, MOVE_ACID_ARMOR, MOVE_REST}},
        {SPECIES_SNORLAX, {MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_CURSE, MOVE_REST}},
    },
    { // ATTACK
        {SPECIES_GOLEM, {MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_DEFENSE_CURL, MOVE_ROLLOUT}},
        {SPECIES_DONPHAN, {MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_DEFENSE_CURL, MOVE_ROLLOUT}},
        {SPECIES_CLOYSTER, {MOVE_SURF, MOVE_ICE_BEAM, MOVE_SPIKES, MOVE_PROTECT}},
        {SPECIES_SKARMORY, {MOVE_DRILL_PECK, MOVE_STEEL_WING, MOVE_SPIKES, MOVE_TOXIC}},
        {SPECIES_STEELIX, {MOVE_EARTHQUAKE, MOVE_IRON_TAIL, MOVE_ROCK_SLIDE, MOVE_SCREECH}},
    },
    { // DEFENSE
        {SPECIES_MACHAMP, {MOVE_CROSS_CHOP, MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_BULK_UP}},
        {SPECIES_URSARING, {MOVE_SLASH, MOVE_EARTHQUAKE, MOVE_BRICK_BREAK, MOVE_SWORDS_DANCE}},
        {SPECIES_FLYGON, {MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_DRAGON_CLAW}},
        {SPECIES_SALAMENCE, {MOVE_DRAGON_CLAW, MOVE_AERIAL_ACE, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE}},
        {SPECIES_METAGROSS, {MOVE_METEOR_MASH, MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_AGILITY}},
    },
    { // SPEED
        {SPECIES_DODRIO, {MOVE_DRILL_PECK, MOVE_TRI_ATTACK, MOVE_QUICK_ATTACK, MOVE_AGILITY}},
        {SPECIES_PERSIAN, {MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_AERIAL_ACE, MOVE_FAKE_OUT}},
        {SPECIES_JOLTEON, {MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_QUICK_ATTACK, MOVE_THUNDER_WAVE}},
        {SPECIES_CROBAT, {MOVE_SLUDGE_BOMB, MOVE_WING_ATTACK, MOVE_CONFUSE_RAY, MOVE_SHADOW_BALL}},
        {SPECIES_AERODACTYL, {MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_WING_ATTACK, MOVE_AGILITY}},
    },
    { // SP. ATK
        {SPECIES_UMBREON, {MOVE_FAINT_ATTACK, MOVE_CONFUSE_RAY, MOVE_MOONLIGHT, MOVE_TOXIC}},
        {SPECIES_MANTINE, {MOVE_SURF, MOVE_ICE_BEAM, MOVE_CONFUSE_RAY, MOVE_AERIAL_ACE}},
        {SPECIES_LUDICOLO, {MOVE_SURF, MOVE_GIGA_DRAIN, MOVE_ICE_BEAM, MOVE_LEECH_SEED}},
        {SPECIES_MILOTIC, {MOVE_SURF, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_TOXIC}},
        {SPECIES_BLISSEY, {MOVE_SEISMIC_TOSS, MOVE_SOFT_BOILED, MOVE_THUNDER_WAVE, MOVE_ICE_BEAM}},
    },
    { // SP. DEF
        {SPECIES_MAGNETON, {MOVE_THUNDERBOLT, MOVE_TRI_ATTACK, MOVE_THUNDER_WAVE, MOVE_METAL_SOUND}},
        {SPECIES_HOUNDOOM, {MOVE_FLAMETHROWER, MOVE_CRUNCH, MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP}},
        {SPECIES_STARMIE, {MOVE_SURF, MOVE_THUNDERBOLT, MOVE_ICE_BEAM, MOVE_RECOVER}},
        {SPECIES_GENGAR, {MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_SLUDGE_BOMB, MOVE_CONFUSE_RAY}},
        {SPECIES_ALAKAZAM, {MOVE_PSYCHIC, MOVE_FIRE_PUNCH, MOVE_ICE_PUNCH, MOVE_CALM_MIND}},
    },
};

static bool32 TakesAnyone(void)
{
    return FlagGet(FLAG_DITTO_INDIGO_CLEARED);
}

static u16 PupilId(struct Pokemon *mon)
{
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);

    return personality ^ (personality >> 16);
}

// VAR_0x8004: the party slot from ChoosePartyMon. Its nickname goes to STR_VAR_1.
void DittoMasterCheckPupil(void)
{
    struct Pokemon *mon;
    u32 i;

    gSpecialVar_Result = MASTER_PUPIL_NONE;
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    mon = &gPlayerParty[gSpecialVar_0x8004];
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        gSpecialVar_Result = MASTER_PUPIL_EGG;
        return;
    }
    if (!TakesAnyone() && FlagGet(FLAG_DITTO_MASTER_HAS_PUPIL) && VarGet(VAR_DITTO_MASTER_PUPIL) != PupilId(mon))
    {
        gSpecialVar_Result = MASTER_PUPIL_OTHER;
        return;
    }
    for (i = 0; i < NUM_STATS; i++)
        if (GetMonData(mon, MON_DATA_HP_IV + i) != MAX_PER_STAT_IVS)
            break;
    if (i == NUM_STATS)
        gSpecialVar_Result = MASTER_PUPIL_DONE;
    else if (!TakesAnyone() && GetMonData(mon, MON_DATA_LEVEL) > MASTER_MAX_LEVEL)
        gSpecialVar_Result = MASTER_PUPIL_TOO_HIGH;
    else if (!TakesAnyone() && !FlagGet(FLAG_DITTO_MASTER_HAS_PUPIL))
        gSpecialVar_Result = MASTER_PUPIL_FIRST;
    else
        gSpecialVar_Result = MASTER_PUPIL_OK;
}

// VAR_0x8005: the stat, in the order of MON_DATA_HP_IV. TRUE if it is already perfect.
void DittoMasterStatIsPerfect(void)
{
    gSpecialVar_Result = GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_HP_IV + gSpecialVar_0x8005) == MAX_PER_STAT_IVS;
}

// The first pupil is the only one until the Indigo league is beaten.
void DittoMasterTakePupil(void)
{
    if (TakesAnyone() || FlagGet(FLAG_DITTO_MASTER_HAS_PUPIL))
        return;
    VarSet(VAR_DITTO_MASTER_PUPIL, PupilId(&gPlayerParty[gSpecialVar_0x8004]));
    FlagSet(FLAG_DITTO_MASTER_HAS_PUPIL);
}

static void CB2_EndMasterBout(void)
{
    u32 i;

    gDittoMasterBattle = FALSE;
    gDittoTowerBattle = FALSE;
    for (i = 0; i < PARTY_SIZE; i++)
        gPlayerParty[i] = sWaitingParty[i];
    CalculatePlayerPartyCount();
    gSpecialVar_Result = (gBattleOutcome == B_OUTCOME_WON);
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_StartMasterBout(u8 taskId)
{
    if (IsBattleTransitionDone() == TRUE)
    {
        gMain.savedCallback = CB2_EndMasterBout;
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_InitBattle);
        DestroyTask(taskId);
    }
}

static void CreateMasterMon(u32 stat, u32 bout)
{
    const struct MasterMon *src = &sMasterMons[stat][bout];
    struct Pokemon *mon = &gEnemyParty[0];
    u8 level = TakesAnyone() ? MASTER_LATE_LEVEL : MASTER_FIRST_LEVEL + 2 * bout;
    u8 ev = MAX_TOTAL_EVS / NUM_STATS;
    u32 i;

    ZeroEnemyPartyMons();
    CreateMon(mon, src->species, level, MAX_PER_STAT_IVS, TRUE, 0, OT_ID_RANDOM_NO_SHINY, 0);
    for (i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &ev);
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, src->moves[i], i);
    CalculateMonStats(mon);
    i = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &i);
}

// VAR_0x8004: party slot, VAR_0x8005: stat, VAR_0x8006: bout 0-4. VAR_RESULT: TRUE if won.
void DittoMasterStartBout(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
        sWaitingParty[i] = gPlayerParty[i];
    ZeroPlayerPartyMons();
    gPlayerParty[0] = sWaitingParty[gSpecialVar_0x8004];
    CalculatePlayerPartyCount();
    HealPlayerParty();
    CreateMasterMon(gSpecialVar_0x8005, gSpecialVar_0x8006);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_EREADER_TRAINER;
    gTrainerBattleOpponent_A = TRAINER_JOHTO_BLACKBELT_T_KIYO; // for his music, class, name and picture
    gDittoTowerBattle = TRUE;
    gDittoMasterBattle = TRUE;
    CreateTask(Task_StartMasterBout, 1);
    PlayMapChosenOrBattleBGM(0);
    BattleTransition_StartOnField(GetSpecialBattleTransition(B_TRANSITION_GROUP_E_READER));
}

void DittoMasterPerfectStat(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u8 iv = MAX_PER_STAT_IVS;

    SetMonData(mon, MON_DATA_HP_IV + gSpecialVar_0x8005, &iv);
    CalculateMonStats(mon);
}
