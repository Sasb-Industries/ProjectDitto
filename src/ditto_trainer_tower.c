// Project Ditto: FireRed's Trainer Tower (pokefirered src/trainer_tower.c), without the e-Reader
// sets and without level scaling. The floors are generated: tools/ditto/import_frlg_tower.py.
// Everything a climb needs is in gSaveBlock1Ptr->dittoTower, so a save made inside the tower
// resumes where it was.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_tower.h"
#include "battle_transition.h"
#include "ditto_bag.h"
#include "ditto_master.h"
#include "data.h"
#include "ditto_trainer_tower.h"
#include "easy_chat.h"
#include "event_data.h"
#include "item.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "pokemon.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/battle.h"
#include "constants/ditto_johto_story.h"
#include "constants/easy_chat.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/trainers.h"

#define DITTO_TOWER_MODES    4
#define DITTO_TOWER_FLOORS   8
#define DITTO_TOWER_MAX_TIME (60 * 60 * 60 - 1) // 59 min. 59.99 sec.

enum { DITTO_TOWER_SINGLE, DITTO_TOWER_DOUBLE, DITTO_TOWER_KNOCKOUT, DITTO_TOWER_MIXED };

struct DittoTowerTrainer
{
    u8 name[11];
    u8 trainerClass;
    u8 trainerPic;
    u16 objGfx;
    u16 encounterMusic;
    u16 speechBefore[EASY_CHAT_BATTLE_WORDS_COUNT];
    u16 speechWin[EASY_CHAT_BATTLE_WORDS_COUNT];
    u16 speechLose[EASY_CHAT_BATTLE_WORDS_COUNT];
    u16 speechAfter[EASY_CHAT_BATTLE_WORDS_COUNT];
    struct BattleTowerPokemon mons[6];
};

struct DittoTowerFloor
{
    u8 challengeType;
    u16 prize;
    struct DittoTowerTrainer trainers[3];
};

#include "data/ditto_trainer_tower.h"

#define TOWER gSaveBlock1Ptr->dittoTower

// Which of a trainer's six Pokemon fight, by floor (FireRed's tables).
static const u8 sSingleMons[DITTO_TOWER_FLOORS][2] = {{0, 2}, {1, 3}, {2, 4}, {3, 5}, {4, 1}, {5, 2}, {0, 3}, {1, 4}};
static const u8 sDoubleMons[DITTO_TOWER_FLOORS][2] = {{0, 1}, {1, 3}, {2, 0}, {3, 4}, {4, 2}, {5, 2}, {0, 3}, {1, 5}};
static const u8 sKnockoutMons[DITTO_TOWER_FLOORS][3] = {
    {0, 2, 4}, {1, 3, 5}, {2, 3, 1}, {3, 4, 0}, {4, 1, 2}, {5, 0, 3}, {0, 5, 2}, {1, 4, 5}
};

#define FLOOR_LAYOUTS(n) {LAYOUT_TRAINER_TOWER_##n##F, LAYOUT_TRAINER_TOWER_##n##F_DOUBLES, LAYOUT_TRAINER_TOWER_##n##F_KNOCKOUT}
static const u16 sFloorLayouts[DITTO_TOWER_FLOORS][3] = {
    FLOOR_LAYOUTS(1), FLOOR_LAYOUTS(2), FLOOR_LAYOUTS(3), FLOOR_LAYOUTS(4),
    FLOOR_LAYOUTS(5), FLOOR_LAYOUTS(6), FLOOR_LAYOUTS(7), FLOOR_LAYOUTS(8),
};

// Prizes are given once for each challenge, as in FireRed.
static const u16 sPrizeFlags[DITTO_TOWER_MODES] = {
    FLAG_DITTO_TOWER_PRIZE_SINGLE, FLAG_DITTO_TOWER_PRIZE_DOUBLE,
    FLAG_DITTO_TOWER_PRIZE_KNOCKOUT, FLAG_DITTO_TOWER_PRIZE_MIXED,
};

static const u8 sText_MasterSilence[] = _("…"); // KIYO speaks after the bout
static const u8 sText_TimeBoard[] = _("TIME BOARD");
static const u8 sText_Time[] = _("{STR_VAR_1} min. {STR_VAR_2}.{STR_VAR_3} sec.");
static const u8 sText_Single[] = _("SINGLE");
static const u8 sText_Double[] = _("DOUBLE");
static const u8 sText_Knockout[] = _("KNOCKOUT");
static const u8 sText_Mixed[] = _("MIXED");
static const u8 *const sModeNames[DITTO_TOWER_MODES] = {sText_Single, sText_Double, sText_Knockout, sText_Mixed};

static const struct WindowTemplate sBoardWindow = {
    .bg = 0, .tilemapLeft = 3, .tilemapTop = 1, .width = 24, .height = 17, .paletteNum = 15, .baseBlock = 0x001
};

EWRAM_DATA u8 gDittoTowerBattle = FALSE;
static EWRAM_DATA const struct DittoTowerTrainer *sOpponent = NULL;
static EWRAM_DATA u8 sBoardWindowId = 0;

static u32 FloorIndex(void)
{
    u32 floor = gSaveBlock1Ptr->location.mapNum - MAP_NUM(MAP_TRAINER_TOWER_1F);

    return floor < DITTO_TOWER_FLOORS ? floor : 0;
}

static const struct DittoTowerFloor *CurrFloor(void)
{
    return sDittoTowerFloors[TOWER.mode % DITTO_TOWER_MODES][FloorIndex()];
}

static void CapTimer(void)
{
    if (TOWER.timer >= DITTO_TOWER_MAX_TIME)
    {
        ClearTrainerHillVBlankCounter();
        TOWER.timer = DITTO_TOWER_MAX_TIME;
    }
}

// The counter is dropped whenever the save blocks move (battles, continuing a save).
static void RunTimer(void)
{
    CapTimer();
    if (TOWER.active && !TOWER.spokeToOwner && TOWER.timer < DITTO_TOWER_MAX_TIME)
        SetTrainerHillVBlankCounter(&TOWER.timer);
    else
        ClearTrainerHillVBlankCounter();
}

void DittoTowerResumeBattleTimer(void)
{
    if (gDittoTowerBattle && !gDittoMasterBattle)
        RunTimer();
}

static void EndChallenge(void)
{
    TOWER.active = FALSE;
    ClearTrainerHillVBlankCounter();
}

bool32 DittoTowerHandleWhiteOut(void)
{
    if (!TOWER.active)
        return FALSE;
    EndChallenge();
    // A blackout from poison on the stairs: the lobby nurse, as in FireRed.
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_TRAINER_TOWER_1F)
     || gSaveBlock1Ptr->location.mapNum < MAP_NUM(MAP_TRAINER_TOWER_1F)
     || gSaveBlock1Ptr->location.mapNum > MAP_NUM(MAP_TRAINER_TOWER_LOBBY))
        return FALSE;
    SetWarpDestination(MAP_GROUP(MAP_TRAINER_TOWER_LOBBY), MAP_NUM(MAP_TRAINER_TOWER_LOBBY), WARP_ID_NONE, 4, 11);
    return TRUE;
}

static void InitFloor(void)
{
    const struct DittoTowerFloor *floor;
    u32 i;

    if (!TOWER.active)
    {
        gSpecialVar_Result = 3;
        return;
    }
    floor = CurrFloor();
    gSpecialVar_Result = floor->challengeType;
    SetCurrentMapLayout(sFloorLayouts[FloorIndex()][floor->challengeType]);
    switch (floor->challengeType)
    {
    case DITTO_TOWER_SINGLE:
        VarSet(VAR_OBJ_GFX_ID_1, floor->trainers[0].objGfx);
        break;
    case DITTO_TOWER_DOUBLE:
        VarSet(VAR_OBJ_GFX_ID_0, floor->trainers[0].objGfx);
        VarSet(VAR_OBJ_GFX_ID_3, floor->trainers[1].objGfx);
        break;
    case DITTO_TOWER_KNOCKOUT:
        for (i = 0; i < 3; i++)
        {
            static const u16 vars[] = {VAR_OBJ_GFX_ID_2, VAR_OBJ_GFX_ID_0, VAR_OBJ_GFX_ID_1};
            VarSet(vars[i], floor->trainers[i].objGfx);
        }
        break;
    }
}

static void ConvertSpeech(u8 *dest, const u16 *words)
{
    u32 i;

    ConvertEasyChatWordsToString(dest, words, 3, 2);
    if (GetStringWidth(FONT_NORMAL, dest, -1) > 196)
    {
        // Three lines of two words, the third scrolled in.
        ConvertEasyChatWordsToString(dest, words, 2, 3);
        i = 0;
        while (dest[i++] != CHAR_NEWLINE)
            ;
        while (dest[i] != CHAR_NEWLINE && dest[i] != EOS)
            i++;
        if (dest[i] == CHAR_NEWLINE)
            dest[i] = CHAR_PROMPT_SCROLL;
    }
}

// VAR_0x8005: 0 before, 3 after. VAR_0x8006: which trainer of the floor.
static void BufferSpeech(void)
{
    const struct DittoTowerTrainer *trainer = &CurrFloor()->trainers[gSpecialVar_0x8006 % 3];

    ConvertSpeech(gStringVar4, gSpecialVar_0x8005 == 0 ? trainer->speechBefore : trainer->speechAfter);
}

static void CB2_EndTowerBattle(void)
{
    gDittoTowerBattle = FALSE;
    gSpecialVar_Result = gBattleOutcome;
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_StartTowerBattle(u8 taskId)
{
    if (IsBattleTransitionDone() == TRUE)
    {
        gMain.savedCallback = CB2_EndTowerBattle;
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_InitBattle);
        DestroyTask(taskId);
    }
}

static void CreateTowerMon(u32 slot, const struct DittoTowerTrainer *trainer, u32 monId)
{
    struct BattleTowerPokemon mon = trainer->mons[monId];

    mon.level = DITTO_TOWER_LEVEL;
    CreateBattleTowerMon(&gEnemyParty[slot], &mon);
}

// VAR_TEMP_1: which trainer of a knockout floor.
static void DoBattle(void)
{
    const struct DittoTowerFloor *floor = CurrFloor();
    u32 floorIdx = FloorIndex();
    u32 idx = floor->challengeType == DITTO_TOWER_KNOCKOUT ? VarGet(VAR_TEMP_1) % 3 : 0;
    u32 i;

    sOpponent = &floor->trainers[idx];
    ZeroEnemyPartyMons();
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_EREADER_TRAINER;
    switch (floor->challengeType)
    {
    case DITTO_TOWER_DOUBLE:
        gBattleTypeFlags |= BATTLE_TYPE_DOUBLE;
        for (i = 0; i < 2; i++)
            CreateTowerMon(i, &floor->trainers[i], sDoubleMons[floorIdx][i]);
        break;
    case DITTO_TOWER_KNOCKOUT:
        CreateTowerMon(0, sOpponent, sKnockoutMons[floorIdx][idx]);
        break;
    default:
        for (i = 0; i < 2; i++)
            CreateTowerMon(i, sOpponent, sSingleMons[floorIdx][i]);
        break;
    }
    gTrainerBattleOpponent_A = 0;
    gDittoTowerBattle = TRUE;
    CreateTask(Task_StartTowerBattle, 1);
    PlayMapChosenOrBattleBGM(MUS_RG_VS_TRAINER);
    BattleTransition_StartOnField(GetSpecialBattleTransition(B_TRANSITION_GROUP_E_READER));
}

u8 DittoTowerOpponentClass(void)
{
    if (gDittoMasterBattle) // KIYO in Mt. Mortar borrows the tower's battles
        return gTrainers[gTrainerBattleOpponent_A].trainerClass;
    return sOpponent->trainerClass;
}

u8 DittoTowerOpponentPic(void)
{
    if (gDittoMasterBattle)
        return gTrainers[gTrainerBattleOpponent_A].trainerPic;
    return sOpponent->trainerPic;
}

void DittoTowerOpponentName(u8 *dest)
{
    if (gDittoMasterBattle)
        StringCopy(dest, gTrainers[gTrainerBattleOpponent_A].trainerName);
    else
        StringCopyN(dest, sOpponent->name, sizeof(sOpponent->name));
}

void DittoTowerOpponentSpeech(u8 *dest, bool32 playerWon)
{
    if (gDittoMasterBattle)
        StringCopy(dest, sText_MasterSilence);
    else
        ConvertSpeech(dest, playerWon ? sOpponent->speechLose : sOpponent->speechWin);
}

static void StartChallenge(void)
{
    TOWER.mode = gSpecialVar_0x8005 < DITTO_TOWER_MODES ? gSpecialVar_0x8005 : DITTO_TOWER_SINGLE;
    TOWER.floorsCleared = 0;
    TOWER.timer = 0;
    TOWER.spokeToOwner = FALSE;
    TOWER.checkedFinalTime = FALSE;
    TOWER.hasLost = FALSE;
    TOWER.active = TRUE;
    RunTimer();
}

static void GetOwnerState(void)
{
    gSpecialVar_Result = 0;
    if (TOWER.spokeToOwner)
    {
        gSpecialVar_Result++;
        if (TOWER.checkedFinalTime && FlagGet(sPrizeFlags[TOWER.mode % DITTO_TOWER_MODES]))
            gSpecialVar_Result++;
    }
    TOWER.spokeToOwner = TRUE;
    ClearTrainerHillVBlankCounter();
    CapTimer();
}

static void GivePrize(void)
{
    u32 mode = TOWER.mode % DITTO_TOWER_MODES;
    u16 item = sDittoTowerFloors[mode][0]->prize;

    if (FlagGet(sPrizeFlags[mode]))
    {
        gSpecialVar_Result = 2;
    }
    else if (DittoGiveItem(item, 1))
    {
        CopyItemName(item, gStringVar2);
        FlagSet(sPrizeFlags[mode]);
        gSpecialVar_Result = 0;
    }
    else
    {
        gSpecialVar_Result = 1;
    }
}

static u32 RecordTime(u32 mode)
{
    return TOWER.bestTime[mode] == 0 ? DITTO_TOWER_MAX_TIME : TOWER.bestTime[mode];
}

static void CheckFinalTime(void)
{
    u32 mode = TOWER.mode % DITTO_TOWER_MODES;

    if (TOWER.checkedFinalTime)
    {
        gSpecialVar_Result = 2;
    }
    else if (RecordTime(mode) > TOWER.timer)
    {
        TOWER.bestTime[mode] = TOWER.timer;
        gSpecialVar_Result = 0;
    }
    else
    {
        gSpecialVar_Result = 1;
    }
    TOWER.checkedFinalTime = TRUE;
}

static void BufferTime(u32 frames)
{
    ConvertIntToDecimalStringN(gStringVar1, frames / (60 * 60), STR_CONV_MODE_RIGHT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, frames % (60 * 60) / 60, STR_CONV_MODE_RIGHT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, frames % 60 * 168 / 100, STR_CONV_MODE_LEADING_ZEROS, 2);
}

static void ShowBoard(void)
{
    u32 i;

    sBoardWindowId = AddWindow(&sBoardWindow);
    LoadMessageBoxAndBorderGfx();
    DrawStdWindowFrame(sBoardWindowId, FALSE);
    FillWindowPixelBuffer(sBoardWindowId, PIXEL_FILL(1));
    AddTextPrinterParameterized(sBoardWindowId, FONT_NORMAL, sText_TimeBoard, 62, 1, TEXT_SKIP_DRAW, NULL);
    for (i = 0; i < DITTO_TOWER_MODES; i++)
    {
        BufferTime(RecordTime(i));
        StringExpandPlaceholders(gStringVar4, sText_Time);
        AddTextPrinterParameterized(sBoardWindowId, FONT_NORMAL, sModeNames[i], 8, 21 + 28 * i, TEXT_SKIP_DRAW, NULL);
        AddTextPrinterParameterized(sBoardWindowId, FONT_NORMAL, gStringVar4, 72, 33 + 28 * i, TEXT_SKIP_DRAW, NULL);
    }
    PutWindowTilemap(sBoardWindowId);
    CopyWindowToVram(sBoardWindowId, COPYWIN_FULL);
}

static void CloseBoard(void)
{
    ClearStdWindowAndFrameToTransparent(sBoardWindowId, TRUE);
    RemoveWindow(sBoardWindowId);
}

void DittoTrainerTower(void)
{
    switch (gSpecialVar_0x8004)
    {
    case 0: InitFloor(); break;
    case 1: BufferSpeech(); break;
    case 2: DoBattle(); break;
    case 3: StartChallenge(); break;
    case 4: TOWER.floorsCleared++; break;
    case 5: // may the player walk past this floor's trainers?
        gSpecialVar_Result = !(TOWER.active && FloorIndex() == TOWER.floorsCleared);
        break;
    case 6: GetOwnerState(); break;
    case 7: GivePrize(); break;
    case 8: CheckFinalTime(); break;
    case 9: RunTimer(); break;
    case 10: TOWER.hasLost = TRUE; break;
    case 11: // entering the lobby: did the player just lose?
        gSpecialVar_Result = TOWER.hasLost;
        if (TOWER.hasLost)
        {
            TOWER.hasLost = FALSE;
            EndChallenge();
        }
        break;
    case 12: CapTimer(); BufferTime(TOWER.timer); break;
    case 13: ShowBoard(); break;
    case 14: CloseBoard(); break;
    case 15: gSpecialVar_Result = GetMonsStateToDoubles(); break;
    case 16: PlayNewMapMusic(CurrFloor()->trainers[CurrFloor()->challengeType == DITTO_TOWER_KNOCKOUT ? VarGet(VAR_TEMP_1) % 3 : 0].encounterMusic); break;
    case 17: gSpecialVar_Result = TOWER.active && TOWER.spokeToOwner; break;
    case 18: gSpecialVar_Result = TOWER.active; break;
    case 19: EndChallenge(); break;
    }
}
