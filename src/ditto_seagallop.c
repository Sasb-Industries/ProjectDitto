#include "global.h"
#include "bg.h"
#include "day_night.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trainer_pokemon_sprites.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// The SEAGALLOP at sea: FireRed's ferry scene (pokefirered src/seagallop.c) between two harbors.
//
// A script fades to black and calls "special DittoSeagallopScene" with VAR_0x8004 = the harbor left and
// VAR_0x8006 = the harbor to reach (the numbers below, as in data/scripts/ditto_seagallop.inc). The
// boat crosses the screen, the map music fades out and the player is put down at the destination. The
// script does not continue: arriving is a warp.

enum
{
    SEA_VERMILION,
    SEA_ONE,
    SEA_TWO,
    SEA_THREE,
    SEA_FOUR,
    SEA_FIVE,
    SEA_SIX,
    SEA_SEVEN,
    SEA_CINNABAR,
    SEA_NAVEL,
    SEA_BIRTH,
    SEA_COUNT
};

#define TILESTAG_FERRY 3000
#define TILESTAG_WAKE  4000
#define PALTAG_FERRY_WAKE 3000

#define SEA_PALETTE 4
#define SAILING_FRAMES 140

static EWRAM_DATA void *sBg3TilemapBuffer = NULL;

static void CB2_SetUpSeagallopScene(void);
static void VBlankCB_Seagallop(void);
static void CB2_Seagallop(void);
static void Task_SeagallopSail(u8 taskId);
static void Task_SeagallopArrive(u8 taskId);
static void SpriteCB_Ferry(struct Sprite *sprite);
static void SpriteCB_Wake(struct Sprite *sprite);
static bool8 IsEastbound(void);

static const u16 sWaterTiles[] = INCBIN_U16("graphics/ditto_seagallop/water.4bpp");
static const u16 sWaterPal[] = INCBIN_U16("graphics/ditto_seagallop/water.gbapal");
static const u16 sWaterTilemap_WB[] = INCBIN_U16("graphics/ditto_seagallop/wb_tilemap.bin");
static const u16 sWaterTilemap_EB[] = INCBIN_U16("graphics/ditto_seagallop/eb_tilemap.bin");
static const u16 sFerrySpriteTiles[] = INCBIN_U16("graphics/ditto_seagallop/ferry_sprite.4bpp");
static const u16 sFerryAndWakePal[] = INCBIN_U16("graphics/ditto_seagallop/ferry_and_wake.gbapal");
static const u16 sWakeSpriteTiles[] = INCBIN_U16("graphics/ditto_seagallop/wake.4bpp");

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

// Where each harbor puts the player down. Navel Rock and Birth Island are ours by other map names.
static const struct
{
    u16 map;
    u8 x, y;
} sHarbors[SEA_COUNT] =
{
    [SEA_VERMILION] = {MAP_VERMILION_CITY, 23, 32},
    [SEA_ONE]       = {MAP_ONE_ISLAND_HARBOR, 8, 5},
    [SEA_TWO]       = {MAP_TWO_ISLAND_HARBOR, 8, 5},
    [SEA_THREE]     = {MAP_THREE_ISLAND_HARBOR, 8, 5},
    [SEA_FOUR]      = {MAP_FOUR_ISLAND_HARBOR, 8, 5},
    [SEA_FIVE]      = {MAP_FIVE_ISLAND_HARBOR, 8, 5},
    [SEA_SIX]       = {MAP_SIX_ISLAND_HARBOR, 8, 5},
    [SEA_SEVEN]     = {MAP_SEVEN_ISLAND_HARBOR, 8, 5},
    [SEA_CINNABAR]  = {MAP_CINNABAR_ISLAND, 21, 7},
    [SEA_NAVEL]     = {MAP_KANTO_NAVEL_ROCK_HARBOR, 8, 5},
    [SEA_BIRTH]     = {MAP_KANTO_BIRTH_ISLAND_HARBOR, 8, 5},
};

// Bit n of a harbor's entry: sailing from it to harbor n goes east.
static const u16 sEastboundTo[SEA_COUNT] =
{
    [SEA_VERMILION] = 0x6fe,
    [SEA_ONE]       = 0x6fc,
    [SEA_TWO]       = 0x6f8,
    [SEA_THREE]     = 0x6f0,
    [SEA_FOUR]      = 0x6e0,
    [SEA_FIVE]      = 0x4c0,
    [SEA_SIX]       = 0x400,
    [SEA_SEVEN]     = 0x440,
    [SEA_CINNABAR]  = 0x7ff,
    [SEA_NAVEL]     = 0x6e0,
    [SEA_BIRTH]     = 0x000,
};

static const union AnimCmd sAnim_Ferry_WB[] =
{
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Ferry_EB[] =
{
    ANIMCMD_FRAME(0, 10, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Ferry[] =
{
    sAnim_Ferry_WB,
    sAnim_Ferry_EB
};

static const union AnimCmd sAnim_Wake_WB[] =
{
    ANIMCMD_FRAME(0x00, 20),
    ANIMCMD_FRAME(0x10, 20),
    ANIMCMD_FRAME(0x20, 15),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Wake_EB[] =
{
    ANIMCMD_FRAME(0x00, 20, .hFlip = TRUE),
    ANIMCMD_FRAME(0x10, 20, .hFlip = TRUE),
    ANIMCMD_FRAME(0x20, 15, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Wake[] =
{
    sAnim_Wake_WB,
    sAnim_Wake_EB
};

static const struct OamData sOam_Ferry =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
};

static const struct OamData sOam_Wake =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
};

static const struct SpriteTemplate sFerryTemplate =
{
    .tileTag = TILESTAG_FERRY,
    .paletteTag = PALTAG_FERRY_WAKE,
    .oam = &sOam_Ferry,
    .anims = sAnims_Ferry,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Ferry
};

static const struct SpriteTemplate sWakeTemplate =
{
    .tileTag = TILESTAG_WAKE,
    .paletteTag = PALTAG_FERRY_WAKE,
    .oam = &sOam_Wake,
    .anims = sAnims_Wake,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Wake
};

static const struct SpriteSheet sSheets[] =
{
    {(const void *)sWakeSpriteTiles, sizeof(sWakeSpriteTiles), TILESTAG_WAKE},
    {(const void *)sFerrySpriteTiles, sizeof(sFerrySpriteTiles), TILESTAG_FERRY},
    {}
};

void DittoSeagallopScene(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    gMain.state = 0;
    SetMainCallback2(CB2_SetUpSeagallopScene);
}

static void ResetGpu(void)
{
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)OAM, OAM_SIZE);
    DmaClear16(3, (void *)PLTT, PLTT_SIZE);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG1CNT, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG3CNT, 0);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
}

static void LoadSceneSprites(void)
{
    struct SpritePalette palette = {sFerryAndWakePal, PALTAG_FERRY_WAKE};
    u8 slot;

    LoadSpriteSheets(sSheets);
    slot = LoadSpritePalette(&palette);
    DayNight_TintSceneColors(OBJ_PLTT_ID(slot), 16);
}

static void CreateFerrySprite(void)
{
    u8 spriteId = CreateSprite(&sFerryTemplate, 0, 92, 0);

    gSprites[spriteId].data[0] = 48;
    if (IsEastbound())
    {
        StartSpriteAnim(&gSprites[spriteId], 1);
    }
    else
    {
        gSprites[spriteId].x = DISPLAY_WIDTH;
        gSprites[spriteId].data[0] *= -1;
    }
}

static void CB2_SetUpSeagallopScene(void)
{
    switch (gMain.state)
    {
    case 0:
        CleanupOverworldWindowsAndTilemaps();
        ResetGpu();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        ResetAllPicSprites();
        ResetPaletteFade();
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 2:
        sBg3TilemapBuffer = AllocZeroed(BG_SCREEN_SIZE);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        SetBgTilemapBuffer(3, sBg3TilemapBuffer);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        gMain.state++;
        break;
    case 3:
        LoadBgTiles(3, sWaterTiles, sizeof(sWaterTiles), 0);
        CopyToBgTilemapBufferRect(3, IsEastbound() ? sWaterTilemap_EB : sWaterTilemap_WB, 0, 0, 32, 32);
        LoadPalette(sWaterPal, BG_PLTT_ID(SEA_PALETTE), sizeof(sWaterPal));
        DayNight_TintSceneColors(BG_PLTT_ID(SEA_PALETTE), 16);
        gMain.state++;
        break;
    case 4:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            ShowBg(3);
            CopyBgTilemapBufferToVram(3);
            gMain.state++;
        }
        break;
    case 5:
        LoadSceneSprites();
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gMain.state++;
        break;
    case 6:
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
        // The sea is shown between two black bars.
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        SetGpuReg(REG_OFFSET_WIN0H, DISPLAY_WIDTH);
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(24, 136));
        CreateFerrySprite();
        PlaySE(SE_SHIP);
        CreateTask(Task_SeagallopSail, 8);
        SetVBlankCallback(VBlankCB_Seagallop);
        SetMainCallback2(CB2_Seagallop);
        gMain.state = 0;
        break;
    }
}

static void VBlankCB_Seagallop(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Seagallop(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void ScrollSea(void)
{
    ChangeBgX(3, 0x600, IsEastbound() ? BG_COORD_ADD : BG_COORD_SUB);
}

static void Task_SeagallopSail(u8 taskId)
{
    ScrollSea();
    if (++gTasks[taskId].data[0] == SAILING_FRAMES)
    {
        Overworld_FadeOutMapMusic();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_SeagallopArrive;
    }
}

static void Task_SeagallopArrive(u8 taskId)
{
    u16 destination;

    ScrollSea();
    if (!BGMusicStopped() || gPaletteFade.active)
        return;

    destination = gSpecialVar_0x8006;
    if (destination >= SEA_COUNT)
        destination = SEA_VERMILION;

    DestroyTask(taskId);
    SetVBlankCallback(NULL);
    FreeSpriteTilesByTag(TILESTAG_FERRY);
    FreeSpriteTilesByTag(TILESTAG_WAKE);
    FreeSpritePaletteByTag(PALTAG_FERRY_WAKE);
    ResetSpriteData();
    UnsetBgTilemapBuffer(3);
    ResetBgsAndClearDma3BusyFlags(0);
    FREE_AND_SET_NULL(sBg3TilemapBuffer);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);

    SetWarpDestination(sHarbors[destination].map >> 8, sHarbors[destination].map & 0xFF, WARP_ID_NONE,
                       sHarbors[destination].x, sHarbors[destination].y);
    PlayRainStoppingSoundEffect();
    PlaySE(SE_EXIT);
    gFieldCallback = FieldCB_DefaultWarpExit;
    WarpIntoMap();
    SetMainCallback2(CB2_LoadMap);
    ResetInitialPlayerAvatarState();
}

static void SpriteCB_Ferry(struct Sprite *sprite)
{
    sprite->data[1] += sprite->data[0];
    sprite->x2 = sprite->data[1] >> 4;
    if (sprite->data[2] % 5 == 0)
    {
        u8 spriteId = CreateSprite(&sWakeTemplate, sprite->x + sprite->x2, 92, 8);

        if (spriteId != MAX_SPRITES && IsEastbound())
            StartSpriteAnim(&gSprites[spriteId], 1);
    }
    sprite->data[2]++;
    if ((u16)(300 + sprite->x2) > 600)
        DestroySprite(sprite);
}

static void SpriteCB_Wake(struct Sprite *sprite)
{
    if (sprite->animEnded)
        DestroySprite(sprite);
}

static bool8 IsEastbound(void)
{
    if (gSpecialVar_0x8004 >= SEA_COUNT)
        return TRUE;
    return (sEastboundTo[gSpecialVar_0x8004] >> gSpecialVar_0x8006) & 1;
}
