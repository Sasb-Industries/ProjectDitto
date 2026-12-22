#include "global.h"
#include "bg.h"
#include "ditto_unown_puzzle.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "item.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "random.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/ditto_johto_story.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"

extern const u8 RuinsOfAlphAerodactylChamber_FlashOpensWall[];

// ---- Which UNOWN are about: each solved puzzle releases a group of letters (Crystal). With all four
// solved, "!" and "?" join them (Sasha, 2026-12-21). ----

static const u16 sSolvedFlags[] = {
    FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE,      // A-K
    FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE,     // L-R
    FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE,  // S-W
    FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE,       // X-Z
};
static const u8 sGroupFirst[] = {0, 11, 18, 23, 26};

static bool8 IsOnMap(u16 map)
{
    return gSaveBlock1Ptr->location.mapGroup == (map >> 8) && gSaveBlock1Ptr->location.mapNum == (map & 0xFF);
}

u8 DittoRandomUnlockedUnownLetter(void)
{
    u8 letters[NUM_UNOWN_FORMS];
    u32 count = 0, solved = 0, i, j;

    for (i = 0; i < ARRAY_COUNT(sSolvedFlags); i++)
    {
        if (FlagGet(sSolvedFlags[i]))
        {
            for (j = sGroupFirst[i]; j < sGroupFirst[i + 1]; j++)
                letters[count++] = j + 1;
            solved++;
        }
    }
    if (solved == ARRAY_COUNT(sSolvedFlags))
    {
        for (j = sGroupFirst[ARRAY_COUNT(sSolvedFlags)]; j < NUM_UNOWN_FORMS; j++)
            letters[count++] = j + 1;
    }
    return count ? letters[Random() % count] : 0;
}

bool8 DittoUnownEncountersBlocked(void)
{
    return IsOnMap(MAP_RUINS_OF_ALPH_INNER_CHAMBER) && DittoRandomUnlockedUnownLetter() == 0;
}

// ---- The chamber walls (Crystal engine/events/unown_walls.asm). ----

void DittoUnownWallCheck(void)
{
    u32 i;

    if (IsOnMap(MAP_RUINS_OF_ALPH_HO_OH_CHAMBER) && GetMonData(&gPlayerParty[0], MON_DATA_SPECIES_OR_EGG) == SPECIES_HO_OH)
        FlagSet(FLAG_JOHTO_A2_OPENED_HO_OH_WALL);
    if (IsOnMap(MAP_RUINS_OF_ALPH_OMANYTE_CHAMBER))
    {
        if (CheckBagHasItem(ITEM_WATER_STONE, 1))
            FlagSet(FLAG_JOHTO_A2_OPENED_OMANYTE_WALL);
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
             && GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == ITEM_WATER_STONE)
                FlagSet(FLAG_JOHTO_A2_OPENED_OMANYTE_WALL);
        }
    }
}

void DittoUnownOnEscape(void)
{
    if (IsOnMap(MAP_RUINS_OF_ALPH_KABUTO_CHAMBER))
        FlagSet(FLAG_JOHTO_A2_OPENED_KABUTO_WALL);
}

bool8 DittoCanFlashOpenUnownWall(void)
{
    return IsOnMap(MAP_RUINS_OF_ALPH_AERODACTYL_CHAMBER) && !FlagGet(FLAG_JOHTO_A2_OPENED_AERODACTYL_WALL);
}

void DittoFieldCallback_UnownFlash(void)
{
    ScriptContext_SetupScript(RuinsOfAlphAerodactylChamber_FlashOpensWall);
}

// ---- The sliding-panel puzzle (Crystal engine/games/unown_puzzle.asm). ----
// A 6x6 board. The sixteen pieces of a 4x4 picture start on the outer ring; pick one up with A and set it down on any
// empty square. The picture is solved when the middle 4x4 holds it in order. As in Crystal, the bottom row is reachable
// only at its two ends; B or START gives up.

#define BOARD 6
#define CELL 24
#define BOARD_PX (BOARD * CELL)

static const u32 sPicture_Kabuto[] = INCBIN_U32("graphics/unown_puzzle/kabuto.4bpp");
static const u32 sPicture_Omanyte[] = INCBIN_U32("graphics/unown_puzzle/omanyte.4bpp");
static const u32 sPicture_Aerodactyl[] = INCBIN_U32("graphics/unown_puzzle/aerodactyl.4bpp");
static const u32 sPicture_HoOh[] = INCBIN_U32("graphics/unown_puzzle/hooh.4bpp");
static const u32 *const sPictures[] = {sPicture_Kabuto, sPicture_Omanyte, sPicture_Aerodactyl, sPicture_HoOh};

// 0 transparent, 1-4 the picture (light to dark), 5 ring, 6 middle, 7 lines, 8 cursor, 9 text, 10 text shadow
static const u16 sPalette[16] = {
    RGB(0, 0, 0), RGB(31, 30, 26), RGB(25, 21, 15), RGB(16, 12, 8), RGB(6, 4, 3), RGB(14, 11, 8), RGB(20, 17, 12),
    RGB(9, 7, 5), RGB(31, 6, 4), RGB(31, 31, 31), RGB(10, 10, 10),
};

// Read by the tests. 0 empty, 1-16 the piece; cells run left to right, top to bottom.
EWRAM_DATA u8 gDittoUnownBoard[BOARD * BOARD] = {0};
EWRAM_DATA u8 gDittoUnownCursor = 0;
EWRAM_DATA u8 gDittoUnownHeld = 0;
static EWRAM_DATA u8 *sTilemap = NULL;
static EWRAM_DATA u8 sPuzzle = 0;
static EWRAM_DATA u8 sBlink = 0;

static const u8 sText_Help[] = _("A: PICK UP\n/ PUT DOWN\nB: QUIT");

static const struct BgTemplate sBgTemplates[] = {
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
};
static const struct WindowTemplate sWindowTemplates[] = {
    {.bg = 0, .tilemapLeft = 1, .tilemapTop = 1, .width = BOARD_PX / 8, .height = BOARD_PX / 8, .paletteNum = 15, .baseBlock = 1},
    {.bg = 0, .tilemapLeft = 20, .tilemapTop = 6, .width = 10, .height = 7, .paletteNum = 15, .baseBlock = 1 + BOARD_PX / 8 * BOARD_PX / 8},
    DUMMY_WIN_TEMPLATE
};

static bool8 IsMiddle(u32 cell)
{
    u32 x = cell % BOARD, y = cell / BOARD;
    return x >= 1 && x <= 4 && y >= 1 && y <= 4;
}

// The cell the middle 4x4 wants piece `n` (1-16) in.
static void DrawPiece(u32 cell, u32 n)
{
    u32 x = (cell % BOARD) * CELL, y = (cell / BOARD) * CELL;
    u32 px = ((n - 1) % 4) * CELL, py = ((n - 1) / 4) * CELL;

    BlitBitmapRectToWindow(0, (const u8 *)sPictures[sPuzzle], px, py, 96, 96, x + 1, y + 1, CELL - 2, CELL - 2);
}

static void DrawBoard(void)
{
    u32 i;

    FillWindowPixelBuffer(0, PIXEL_FILL(7));
    for (i = 0; i < BOARD * BOARD; i++)
    {
        u32 x = (i % BOARD) * CELL, y = (i / BOARD) * CELL;

        FillWindowPixelRect(0, PIXEL_FILL(IsMiddle(i) ? 6 : 5), x + 1, y + 1, CELL - 2, CELL - 2);
        if (gDittoUnownBoard[i])
            DrawPiece(i, gDittoUnownBoard[i]);
    }
    {
        u32 x = (gDittoUnownCursor % BOARD) * CELL, y = (gDittoUnownCursor / BOARD) * CELL;

        if (gDittoUnownHeld && !(sBlink & 16))
            DrawPiece(gDittoUnownCursor, gDittoUnownHeld);
        FillWindowPixelRect(0, PIXEL_FILL(8), x, y, CELL, 2);
        FillWindowPixelRect(0, PIXEL_FILL(8), x, y + CELL - 2, CELL, 2);
        FillWindowPixelRect(0, PIXEL_FILL(8), x, y, 2, CELL);
        FillWindowPixelRect(0, PIXEL_FILL(8), x + CELL - 2, y, 2, CELL);
    }
    CopyWindowToVram(0, COPYWIN_GFX);
}

static bool8 IsSolved(void)
{
    u32 i;

    for (i = 0; i < BOARD * BOARD; i++)
    {
        u32 x = i % BOARD, y = i / BOARD;
        if (gDittoUnownBoard[i] != (IsMiddle(i) ? (y - 1) * 4 + x : 0))
            return FALSE;
    }
    return TRUE;
}

static void ShufflePieces(void)
{
    u8 ring[16];
    u32 i, count = 0;

    memset(gDittoUnownBoard, 0, sizeof(gDittoUnownBoard));
    // Crystal's starting squares: the top row, and both ends of the other five.
    for (i = 0; i < BOARD * BOARD; i++)
    {
        if (i / BOARD == 0 || i % BOARD == 0 || i % BOARD == BOARD - 1)
            ring[count++] = i;
    }
    for (i = 16; i > 1; i--)
    {
        u32 j = Random() % i;
        u8 t = ring[i - 1];
        ring[i - 1] = ring[j];
        ring[j] = t;
    }
    for (i = 0; i < 16; i++)
        gDittoUnownBoard[ring[i]] = i + 1;
}

static bool8 MoveCursor(void)
{
    u32 x = gDittoUnownCursor % BOARD, y = gDittoUnownCursor / BOARD;

    if (JOY_REPEAT(DPAD_UP) && y > 0)
        y--;
    else if (JOY_REPEAT(DPAD_DOWN) && (y < 4 || (y == 4 && (x == 0 || x == 5))))
        y++;
    else if (JOY_REPEAT(DPAD_LEFT) && x > 0)
        x = (y == 5) ? 0 : x - 1;
    else if (JOY_REPEAT(DPAD_RIGHT) && x < 5)
        x = (y == 5) ? 5 : x + 1;
    else
        return FALSE;
    PlaySE(SE_SELECT);
    gDittoUnownCursor = y * BOARD + x;
    return TRUE;
}

static void CB2_UnownPuzzle(void)
{
    RunTasks();
    RunTextPrinters();
    UpdatePaletteFade();
}

static void VBlankCB_UnownPuzzle(void)
{
    TransferPlttBuffer();
}

static void Task_Leave(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAllWindowBuffers();
        TRY_FREE_AND_SET_NULL(sTilemap);
        DestroyTask(taskId);
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
    }
}

static void StartLeaving(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_Leave;
}

static void Task_Solved(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
        StartLeaving(taskId);
}

static void Task_Play(u8 taskId)
{
    bool8 changed = FALSE;

    if (gPaletteFade.active)
        return;
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        PlaySE(SE_SELECT);
        StartLeaving(taskId);
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        changed = TRUE;
        if (gDittoUnownHeld && !gDittoUnownBoard[gDittoUnownCursor])
        {
            gDittoUnownBoard[gDittoUnownCursor] = gDittoUnownHeld;
            gDittoUnownHeld = 0;
            PlaySE(SE_BALL);
        }
        else if (!gDittoUnownHeld && gDittoUnownBoard[gDittoUnownCursor])
        {
            gDittoUnownHeld = gDittoUnownBoard[gDittoUnownCursor];
            gDittoUnownBoard[gDittoUnownCursor] = 0;
            sBlink = 0;
            PlaySE(SE_SELECT);
        }
        else
        {
            PlaySE(SE_FAILURE);
        }
        if (!gDittoUnownHeld && IsSolved())
        {
            gSpecialVar_Result = TRUE;
            sBlink = 0;
            PlaySE(SE_SUCCESS);
            DrawBoard();
            gTasks[taskId].func = Task_Solved;
            return;
        }
    }
    changed |= MoveCursor();
    // Redrawing the whole board takes more than a frame, so only when something shows differently (the held piece blinks).
    if (changed || (gDittoUnownHeld && (++sBlink % 16) == 0))
        DrawBoard();
}

static void CB2_InitUnownPuzzle(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        ScanlineEffect_Stop();
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
        DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
        DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        sTilemap = AllocZeroed(BG_SCREEN_SIZE);
        SetBgTilemapBuffer(0, sTilemap);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        LoadPalette(sPalette, BG_PLTT_ID(15), sizeof(sPalette));
        LoadPalette(&sPalette[7], BG_PLTT_ID(0), PLTT_SIZEOF(1));
        gMain.state++;
        break;
    case 1:
    {
        static const u8 sColors[] = {7, 9, 10};

        ShufflePieces();
        gDittoUnownCursor = 0;
        gDittoUnownHeld = 0;
        PutWindowTilemap(0);
        PutWindowTilemap(1);
        FillWindowPixelBuffer(1, PIXEL_FILL(7));
        AddTextPrinterParameterized3(1, FONT_SMALL, 2, 4, sColors, 0, sText_Help);
        CopyWindowToVram(1, COPYWIN_FULL);
        DrawBoard();
        CopyBgTilemapBufferToVram(0);
        gMain.state++;
        break;
    }
    default:
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_BG0_ON);
        ShowBg(0);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_UnownPuzzle);
        SetMainCallback2(CB2_UnownPuzzle);
        CreateTask(Task_Play, 0);
        break;
    }
}

// Call after fadescreen FADE_TO_BLACK, then waitstate. VAR_RESULT is TRUE if the picture was completed.
void DittoStartUnownPuzzle(void)
{
    sPuzzle = gSpecialVar_0x8004 % ARRAY_COUNT(sPictures);
    gSpecialVar_Result = FALSE;
    gMain.state = 0;
    SetMainCallback2(CB2_InitUnownPuzzle);
}

// ---- The words on the chamber walls: Crystal spells them in UNOWN letters; here, the UNOWN icons. ----

static const u8 sWords[][7] = {
    {'E' - 'A' + 1, 'S' - 'A' + 1, 'C' - 'A' + 1, 'A' - 'A' + 1, 'P' - 'A' + 1, 'E' - 'A' + 1, 0},  // Kabuto
    {'L' - 'A' + 1, 'I' - 'A' + 1, 'G' - 'A' + 1, 'H' - 'A' + 1, 'T' - 'A' + 1, 0},                 // Aerodactyl
    {'W' - 'A' + 1, 'A' - 'A' + 1, 'T' - 'A' + 1, 'E' - 'A' + 1, 'R' - 'A' + 1, 0},                 // Omanyte
    {'H' - 'A' + 1, 'O' - 'A' + 1, 'O' - 'A' + 1, 'H' - 'A' + 1, 0},                                // Ho-Oh
};

#define tSprites data[0]

static void Task_ShowWord(u8 taskId)
{
    u32 i;

    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        for (i = 0; i < MAX_SPRITES; i++)
        {
            if (gSprites[i].inUse && gSprites[i].data[7] == 0x5A5A)
                FreeAndDestroyMonIconSprite(&gSprites[i]);
        }
        FreeMonIconPalettes();
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

// An UNOWN personality with the given letter (0 = A).
static u32 UnownPersonality(u32 letter)
{
    return ((letter & 0xC0) << 18) | ((letter & 0x30) << 12) | ((letter & 0x0C) << 6) | (letter & 3);
}

// Then waitstate.
void DittoShowUnownWord(void)
{
    const u8 *word = sWords[gSpecialVar_0x8004 % ARRAY_COUNT(sWords)];
    u32 i, length = 0;

    while (word[length])
        length++;
    LoadMonIconPalettes();
    for (i = 0; i < length; i++)
    {
        u32 spriteId = CreateMonIcon(SPECIES_UNOWN, SpriteCallbackDummy, 120 - (length - 1) * 18 + i * 36, 48, 0,
                                     UnownPersonality(word[i] - 1), FALSE);
        gSprites[spriteId].oam.priority = 0;
        gSprites[spriteId].data[7] = 0x5A5A;
    }
    CreateTask(Task_ShowWord, 8);
}
