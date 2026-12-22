#include "global.h"
#include "pokemon.h"
#include "pokedex.h"
#include "string_util.h"
#include "event_data.h"
#include "constants/items.h"
#include "constants/species.h"
#include "constants/party_menu.h"
#include "constants/flags.h"
#include "constants/rgb.h"
#include "bg.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "field_player_avatar.h"

// Project Ditto: Johto area 5 (Olivine, Cianwood).
//
// Mania's Shuckle (Crystal's GiveShuckle and ReturnShuckie, engine/events/shuckle.asm). The mon is
// SHUCKLE "SHUCKIE", OT MANIA, ID 518, holding a berry, at the top of its stage's wild band
// (tools/ditto/johto_levels.py "chuck": 60-63), not Crystal's level 15.

#define MANIA_SHUCKLE_LEVEL 65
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
    // Crystal's CheckCurPartyMonFainted: something else must be able to battle.
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (i != slot && GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
         && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0)
            break;
    }
    if (i == PARTY_SIZE)
    {
        gSpecialVar_Result = SHUCKIE_FAINTED;
        return;
    }
    for (i = slot; i < PARTY_SIZE - 1; i++)
        gPlayerParty[i] = gPlayerParty[i + 1];
    ZeroMonData(&gPlayerParty[PARTY_SIZE - 1]);
    CalculatePlayerPartyCount();
    gSpecialVar_Result = SHUCKIE_RETURNED;
}

// ---- Cianwood Photo Studio ----------------------------------------------------------------------
//
// Crystal's PhotoStudio special printed a picture of the trainer and the lead Pokemon on the Game Boy
// Printer. Here it shows the same picture on a framed screen, and nothing is saved or printed: the
// player's front picture beside the first Pokemon in the party, a one-line caption, and a press of A
// or B puts it away. Modelled on src/diploma.c.

#define PHOTO_WIN_W 240
#define PHOTO_WIN_H 160

static const u8 sText_PhotoCaption[] = _("{STR_VAR_1} and {STR_VAR_2}");

static const u16 sPhotoPalette[16] =
{
    RGB(20, 12, 6),   // 0: backdrop, wood
    RGB(31, 29, 24),  // 1: photo paper
    RGB(14, 8, 4),    // 2: frame
    RGB(6, 4, 2),     // 3: ink
};

static const struct BgTemplate sPhotoBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    },
};

static const struct WindowTemplate sPhotoWinTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 20,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    DUMMY_WIN_TEMPLATE,
};

static void CB2_PhotoStudioMain(void);
static void Task_PhotoFadeIn(u8 taskId);
static void Task_PhotoWaitForKey(u8 taskId);
static void Task_PhotoFadeOut(u8 taskId);

static void PhotoVBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_PhotoStudioInit(void)
{
    struct Pokemon *mon = &gPlayerParty[0];
    u8 i;
    u8 color[3] = {1, 3, 1};
    u8 taskId;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sPhotoBgTemplates, ARRAY_COUNT(sPhotoBgTemplates));
    InitWindows(sPhotoWinTemplates);
    DeactivateAllTextPrinters();
    LoadPalette(sPhotoPalette, BG_PLTT_ID(0), sizeof(sPhotoPalette));
    LoadPalette(sPhotoPalette, BG_PLTT_ID(15), sizeof(sPhotoPalette));
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);

    // the photograph: wooden frame, paper, caption
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    FillWindowPixelRect(0, PIXEL_FILL(2), 20, 12, PHOTO_WIN_W - 40, PHOTO_WIN_H - 24);
    FillWindowPixelRect(0, PIXEL_FILL(1), 28, 20, PHOTO_WIN_W - 56, PHOTO_WIN_H - 40);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES, NULL) != SPECIES_NONE
         && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            mon = &gPlayerParty[i];
            break;
        }
    }
    StringCopy(gStringVar1, gSaveBlock2Ptr->playerName);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar2);
    StringGet_Nickname(gStringVar2);
    StringExpandPlaceholders(gStringVar4, sText_PhotoCaption);
    AddTextPrinterParameterized4(0, FONT_NORMAL, (PHOTO_WIN_W - GetStringWidth(FONT_NORMAL, gStringVar4, 0)) / 2, 112, 0, 0, color, TEXT_SKIP_DRAW, gStringVar4);
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);

    CreateTrainerPicSprite(PlayerGenderToFrontTrainerPicId_Debug(gSaveBlock2Ptr->playerGender, TRUE), TRUE, 86, 66, 6, TAG_NONE);
    CreateMonPicSprite_HandleDeoxys(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_OT_ID), GetMonData(mon, MON_DATA_PERSONALITY), TRUE, 154, 66, 7, TAG_NONE);

    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(1);
    SetVBlankCallback(PhotoVBlankCB);
    SetMainCallback2(CB2_PhotoStudioMain);
    taskId = CreateTask(Task_PhotoFadeIn, 0);
    (void)taskId;
}

static void CB2_PhotoStudioMain(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void Task_PhotoFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_PhotoWaitForKey;
}

static void Task_PhotoWaitForKey(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_PhotoFadeOut;
    }
}

static void Task_PhotoFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAllWindowBuffers();
        ResetSpriteData();
        FreeAllSpritePalettes();
        DestroyTask(taskId);
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
    }
}

// special: shows the photograph, then the script goes on
void DittoPhotoStudio(void)
{
    SetMainCallback2(CB2_PhotoStudioInit);
    LockPlayerFieldControls();
}

// Route 31: takes the party mon in gSpecialVar_0x8004 (Randy's friend keeps it). Result FALSE, and nothing
// taken, if it holds an item. The script has already checked that another mon can battle.
void DittoHandOverSelectedMon(void)
{
    u8 i;

    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8004 >= PARTY_SIZE || GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_HELD_ITEM, NULL) != ITEM_NONE)
        return;
    for (i = gSpecialVar_0x8004; i < PARTY_SIZE - 1; i++)
        gPlayerParty[i] = gPlayerParty[i + 1];
    ZeroMonData(&gPlayerParty[PARTY_SIZE - 1]);
    CalculatePlayerPartyCount();
    gSpecialVar_Result = TRUE;
}
