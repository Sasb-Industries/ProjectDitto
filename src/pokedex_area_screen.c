#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex_area_screen.h"
#include "region_map.h"
#include "roamer.h"
#include "sound.h"
#include "string_util.h"
#include "trig.h"
#include "pokedex_area_region_map.h"
#include "wild_encounter.h"
#include "constants/map_types.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// There are two types of indicators for the area screen to show where a Pokémon can occur:
// - Area glows, which highlight any of the maps in MAP_GROUP_TOWNS_AND_ROUTES that have the species.
//   These are a tilemap with colored rectangular areas that blends in and out. The positions of the
//   rectangles is determined by the positions of the matching MAPSEC values on the region map layout.
// - Area markers, which highlight any of the maps in MAP_GROUP_DUNGEONS or MAP_GROUP_SPECIAL_AREA that
//   have the species. These are circular sprites that flash twice. The positions of the sprites is
//   determined by the data for the corresponding MAPSEC in gRegionMapEntries.

// Project Ditto: the screen shows one region at a time (UP and DOWN switch), and signs at the
// bottom light up the times of day the species can be found in that region.

// In Hoenn, only maps in the following map groups have their encounters considered for the area screen
#define MAP_GROUP_TOWNS_AND_ROUTES MAP_GROUP(MAP_PETALBURG_CITY)
#define MAP_GROUP_DUNGEONS MAP_GROUP(MAP_METEOR_FALLS_1F_1R)
#define MAP_GROUP_SPECIAL_AREA MAP_GROUP(MAP_SAFARI_ZONE_NORTHWEST)

#define AREA_SCREEN_WIDTH 32
#define AREA_SCREEN_HEIGHT 20

#define GLOW_FULL      0xFFFF
#define GLOW_EDGE_R    (1 << 0)
#define GLOW_EDGE_L    (1 << 1)
#define GLOW_EDGE_B    (1 << 2)
#define GLOW_EDGE_T    (1 << 3)
#define GLOW_CORNER_TL (1 << 4)
#define GLOW_CORNER_BL (1 << 5)
#define GLOW_CORNER_TR (1 << 6)
#define GLOW_CORNER_BR (1 << 7)

#define GLOW_PALETTE 10

#define TAG_AREA_MARKER 2
#define TAG_AREA_UNKNOWN 3
#define TAG_AREA_LABEL 4
#define TAG_AREA_LABEL_DIM 5

enum { AREA_REGION_HOENN, AREA_REGION_KANTO, AREA_REGION_JOHTO, AREA_REGION_SEVII };

enum { AREA_TIME_MORNING = 1, AREA_TIME_DAY = 2, AREA_TIME_NIGHT = 4, AREA_TIME_ALL = 7 };

enum { LABEL_MORN, LABEL_DAY, LABEL_NIGHT, LABEL_HOENN, LABEL_KANTO, LABEL_JOHTO, LABEL_SEVII, LABEL_ARROWS };

#define NUM_AREA_LABELS 5 // three times, the region, the arrows

#define MAX_AREA_HIGHLIGHTS 64 // Maximum number of rectangular route highlights
#define MAX_AREA_MARKERS 32 // Maximum number of circular spot highlights

struct OverworldArea
{
    u8 mapGroup;
    u8 mapNum;
    mapsec_u16_t regionMapSectionId;
};

struct
{
    /*0x000*/ void (*callback)(void); // unused
    /*0x004*/ MainCallback prev; // unused
    /*0x008*/ MainCallback next; // unused
    /*0x00C*/ u16 state; // unused
    /*0x00E*/ u16 species;
    /*0x010*/ struct OverworldArea overworldAreasWithMons[MAX_AREA_HIGHLIGHTS];
    /*0x110*/ u16 numOverworldAreas;
    /*0x112*/ u16 numSpecialAreas;
    /*0x114*/ u16 drawAreaGlowState;
    /*0x116*/ u16 areaGlowTilemap[AREA_SCREEN_WIDTH * AREA_SCREEN_HEIGHT];
    /*0x616*/ u16 markerTimer;
    /*0x618*/ u16 glowTimer;
    /*0x61A*/ u16 areaShadeBldArgLo;
    /*0x61C*/ u16 areaShadeBldArgHi;
    /*0x61E*/ bool8 showingMarkers;
    /*0x61F*/ u8 markerFlashCounter;
    /*0x620*/ mapsec_u16_t specialAreaRegionMapSectionIds[MAX_AREA_MARKERS];
    /*0x660*/ struct Sprite *areaMarkerSprites[MAX_AREA_MARKERS];
    /*0x6E0*/ u16 numAreaMarkerSprites;
    /*0x6E2*/ u16 alteringCaveCounter;
    /*0x6E4*/ u16 alteringCaveId;
    /*0x6E8*/ u8 *screenSwitchState;
    /*0x6EC*/ struct RegionMap regionMap;
    /*0xF70*/ u8 charBuffer[64];
    /*0xFB0*/ struct Sprite *areaUnknownSprites[3];
    /*0xFBC*/ u8 areaUnknownGraphicsBuffer[0x600];
    u8 region; // AREA_REGION_*, or a later Sevii page
    u8 playerRegion;
    u8 timeMask; // AREA_TIME_*
    struct Sprite *labelSprites[NUM_AREA_LABELS];
    u16 regionTilemap[32 * 32];
} static EWRAM_DATA *sPokedexAreaScreen = NULL;

static void FindMapsWithMon(u16);
static void BuildAreaGlowTilemap(void);
static void SetAreaHasMon(u16, u16);
static bool32 SetSpecialMapHasMon(u16, u16);
static bool32 AddMapWithMon(u8, u8);
static bool32 GetAreaBox(mapsec_u16_t, u16 *, u16 *, u16 *, u16 *);
static bool32 GetSectionBox(u8, mapsec_u16_t, u16 *, u16 *, u16 *, u16 *);
static mapsec_u16_t GetRegionMapSectionId(u8, u8);
static u8 MapSpeciesTimes(const struct WildPokemonHeader *, u16);
static u8 GetRegionOfMap(u8, u8);
static u8 GetRegionOfWildMap(u8, u8);
static u8 GetNextShownRegion(s32);
static void CreateAreaLabelSprites(void);
static bool8 MonListHasSpecies(const struct WildPokemonInfo *, u16, u16);
static void DoAreaGlow(void);
static void Task_ShowPokedexAreaScreen(u8);
static void CreateAreaMarkerSprites(void);
static void LoadAreaUnknownGraphics(void);
static void CreateAreaUnknownSprites(void);
static void Task_HandlePokedexAreaScreenInput(u8);
static void ResetPokedexAreaMapBg(void);
static void DestroyAreaScreenSprites(void);

static const u32 sAreaGlow_Pal[] = INCGFX_U32("graphics/pokedex/area_glow.png", ".gbapal");
static const u32 sAreaGlow_Gfx[] = INCGFX_U32("graphics/pokedex/area_glow.png", ".4bpp.lz");

static const u32 sAreaLabel_Gfx[] = INCGFX_U32("graphics/pokedex/area_labels.png", ".4bpp");
static const u16 sAreaLabel_Pal[] = INCGFX_U16("graphics/pokedex/area_labels.png", ".gbapal");
static const u16 sAreaLabelDim_Pal[16] = {0, RGB(5, 5, 7), RGB(13, 13, 14), RGB(20, 20, 21)};

// Kanto's dungeons have no square of their own on the town map picture, so their markers go
// where FireRed's map puts them (cells of the Kanto grid).
static const struct { mapsec_u16_t mapSecId; u8 x, y; } sKantoDungeonCells[] =
{
    {MAPSEC_VIRIDIAN_FOREST,   4,  6},
    {MAPSEC_MT_MOON,           9,  3},
    {MAPSEC_S_S_ANNE,         10,  8},
    {MAPSEC_DIGLETTS_CAVE,    15,  9},
    {MAPSEC_KANTO_VICTORY_ROAD, 2,  4},
    {MAPSEC_POKEMON_MANSION,   4, 14},
    {MAPSEC_KANTO_SAFARI_ZONE, 12, 12},
    {MAPSEC_CERULEAN_CAVE,    14,  3},
    {MAPSEC_ROCK_TUNNEL,      18,  3},
    {MAPSEC_SEAFOAM_ISLANDS,   8, 14},
    {MAPSEC_POKEMON_TOWER,    18,  6},
    {MAPSEC_POWER_PLANT,      18,  4},
};

// The Sevii dungeons' squares, from the dungeon layer of FireRed's three Sevii maps.
static const struct { mapsec_u16_t mapSecId; u8 page, x, y; } sSeviiDungeonCells[] =
{
    {MAPSEC_MT_EMBER,        0,  2,  3},
    {MAPSEC_BERRY_FOREST,    0, 14, 12},
    {MAPSEC_ICEFALL_CAVE,    1,  3,  4},
    {MAPSEC_LOST_CAVE,       1, 18,  9},
    {MAPSEC_ALTERING_CAVE,   2, 15,  0},
    {MAPSEC_PATTERN_BUSH,    2, 17,  3},
    {MAPSEC_MONEAN_CHAMBER,  2,  9, 12},
    {MAPSEC_LIPTOO_CHAMBER,  2,  9, 12},
    {MAPSEC_WEEPTH_CHAMBER,  2,  9, 12},
    {MAPSEC_DILFORD_CHAMBER, 2,  9, 12},
    {MAPSEC_SCUFIB_CHAMBER,  2,  9, 12},
    {MAPSEC_RIXY_CHAMBER,    2,  9, 12},
    {MAPSEC_VIAPOIS_CHAMBER, 2,  9, 12},
};

static const u16 sSpeciesHiddenFromAreaScreen[] = { SPECIES_WYNAUT };

static const mapsec_u16_t sMovingRegionMapSections[3] =
{
    MAPSEC_MARINE_CAVE,
    MAPSEC_UNDERWATER_MARINE_CAVE,
    MAPSEC_TERRA_CAVE
};

static const u16 sFeebasData[][3] =
{
    {SPECIES_FEEBAS, MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119)},
    {NUM_SPECIES}
};

// Project Ditto: beasts that wait in one place, shown there like the wild ones.
static const u16 sDittoStaticData[][3] =
{
    {SPECIES_RAIKOU, MAP_GROUP(MAP_NAVEL_ROCK_SUMMIT), MAP_NUM(MAP_NAVEL_ROCK_SUMMIT)},
    {SPECIES_ENTEI,  MAP_GROUP(MAP_NAVEL_ROCK_BASE),   MAP_NUM(MAP_NAVEL_ROCK_BASE)},
};

static const mapsec_u16_t sLandmarkData[][2] =
{
    {MAPSEC_SKY_PILLAR,       FLAG_LANDMARK_SKY_PILLAR},
    {MAPSEC_SEAFLOOR_CAVERN,  FLAG_LANDMARK_SEAFLOOR_CAVERN},
    {MAPSEC_ALTERING_CAVE,    FLAG_LANDMARK_ALTERING_CAVE},
    {MAPSEC_MIRAGE_TOWER,     FLAG_LANDMARK_MIRAGE_TOWER},
    {MAPSEC_DESERT_UNDERPASS, FLAG_LANDMARK_DESERT_UNDERPASS},
    {MAPSEC_ARTISAN_CAVE,     FLAG_LANDMARK_ARTISAN_CAVE},
    {MAPSEC_NONE}
};

#include "data/pokedex_area_glow.h"

static const struct PokedexAreaMapTemplate sPokedexAreaMapTemplate =
{
    .bg = 3,
    .offset = 0,
    .mode = 0,
    .unk = 2,
};

static const u8 sAreaMarkerTiles[];
static const struct SpriteSheet sAreaMarkerSpriteSheet =
{
    .data = sAreaMarkerTiles, .size = 0x80, .tag = TAG_AREA_MARKER
};

static const u16 sAreaMarkerPalette[];
static const struct SpritePalette sAreaMarkerSpritePalette =
{
    .data = sAreaMarkerPalette, .tag = TAG_AREA_MARKER
};

static const struct OamData sAreaMarkerOamData =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1
};

static const struct SpriteTemplate sAreaMarkerSpriteTemplate =
{
    .tileTag = TAG_AREA_MARKER,
    .paletteTag = TAG_AREA_MARKER,
    .oam = &sAreaMarkerOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const u16 sAreaMarkerPalette[] = INCGFX_U16("graphics/pokedex/area_marker.png", ".gbapal");
static const u8 sAreaMarkerTiles[] = INCGFX_U8("graphics/pokedex/area_marker.png", ".4bpp");

static const struct SpritePalette sAreaUnknownSpritePalette =
{
    .data = gPokedexAreaScreenAreaUnknown_Pal, .tag = TAG_AREA_UNKNOWN
};

static const struct OamData sAreaUnknownOamData =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1
};

static const struct SpriteTemplate sAreaUnknownSpriteTemplate =
{
    .tileTag = TAG_AREA_UNKNOWN,
    .paletteTag = TAG_AREA_UNKNOWN,
    .oam = &sAreaUnknownOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static void ResetDrawAreaGlowState(void)
{
    sPokedexAreaScreen->drawAreaGlowState = 0;
}

static bool8 DrawAreaGlow(void)
{
    switch (sPokedexAreaScreen->drawAreaGlowState)
    {
    case 0:
        FindMapsWithMon(sPokedexAreaScreen->species);
        break;
    case 1:
        BuildAreaGlowTilemap();
        break;
    case 2:
        DecompressAndCopyTileDataToVram(2, sAreaGlow_Gfx, 0, 0, 0);
        LoadBgTilemap(2, sPokedexAreaScreen->areaGlowTilemap, sizeof(sPokedexAreaScreen->areaGlowTilemap), 0);
        break;
    case 3:
        if (!FreeTempTileDataBuffersIfPossible())
        {
            CpuCopy32(sAreaGlow_Pal, &gPlttBufferUnfaded[BG_PLTT_ID(GLOW_PALETTE)], sizeof(sAreaGlow_Pal));
            sPokedexAreaScreen->drawAreaGlowState++;
        }
        return TRUE;
    case 4:
        ChangeBgY(2, -BG_SCREEN_SIZE, BG_COORD_SET);
        break;
    default:
        return FALSE;
    }

    sPokedexAreaScreen->drawAreaGlowState++;
    return TRUE;
}

static void FindMapsWithMon(u16 species)
{
    u16 i;
    u8 times;
    struct Roamer *roamer;

    sPokedexAreaScreen->timeMask = 0;
    sPokedexAreaScreen->alteringCaveCounter = 0;
    sPokedexAreaScreen->alteringCaveId = VarGet(VAR_ALTERING_CAVE_WILD_SET);
    if (sPokedexAreaScreen->alteringCaveId >= NUM_ALTERING_CAVE_TABLES)
        sPokedexAreaScreen->alteringCaveId = 0;

    roamer = &gSaveBlock1Ptr->roamer;
    if (species != roamer->species)
    {
        sPokedexAreaScreen->numOverworldAreas = 0;
        sPokedexAreaScreen->numSpecialAreas = 0;

        // Check if this species should be hidden from the area map.
        // This only applies to Wynaut, to hide the encounters on Mirage Island.
        for (i = 0; i < ARRAY_COUNT(sSpeciesHiddenFromAreaScreen); i++)
        {
            if (sSpeciesHiddenFromAreaScreen[i] == species)
                return;
        }

        // Add Pokémon with special encounter circumstances (i.e. not listed
        // in the regular wild encounter table) to the area map.
        // This only applies to Feebas on Route 119, but it was clearly set
        // up to allow handling others.
        for (i = 0; sFeebasData[i][0] != NUM_SPECIES; i++)
        {
            if (species == sFeebasData[i][0] && sPokedexAreaScreen->region == AREA_REGION_HOENN)
            {
                if (AddMapWithMon(sFeebasData[i][1], sFeebasData[i][2]))
                    sPokedexAreaScreen->timeMask = AREA_TIME_ALL;
            }
        }

        for (i = 0; i < ARRAY_COUNT(sDittoStaticData); i++)
        {
            if (species == sDittoStaticData[i][0]
             && GetRegionOfMap(sDittoStaticData[i][1], sDittoStaticData[i][2]) == sPokedexAreaScreen->region
             && AddMapWithMon(sDittoStaticData[i][1], sDittoStaticData[i][2]))
                sPokedexAreaScreen->timeMask = AREA_TIME_ALL;
        }

        // Add regular species to the area map
        for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
        {
            // Read every header, so the Altering Cave sets are counted in order.
            times = MapSpeciesTimes(&gWildMonHeaders[i], species);
            if (times != 0
             && GetRegionOfWildMap(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum) == sPokedexAreaScreen->region
             && AddMapWithMon(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum))
                sPokedexAreaScreen->timeMask |= times;
        }
    }
    else
    {
        // This is the roamer's species, show where the roamer is currently
        u8 group, num;

        sPokedexAreaScreen->numOverworldAreas = 0;
        sPokedexAreaScreen->numSpecialAreas = 0;
        if (roamer->active)
        {
            GetRoamerLocation(&group, &num);
            if (GetRegionOfMap(group, num) == sPokedexAreaScreen->region && AddMapWithMon(group, num))
                sPokedexAreaScreen->timeMask = AREA_TIME_ALL;
        }
    }
}

// The next region in a direction that the screen may show: one the player has been to, or
// stands in. The shown region itself when there is no other.
static u8 GetNextShownRegion(s32 step)
{
    s32 count = DittoGetNumRegionMaps();
    s32 region = sPokedexAreaScreen->region;
    s32 i;

    for (i = 1; i < count; i++)
    {
        s32 next = (sPokedexAreaScreen->region + step * i + count * i) % count;

        if (next == sPokedexAreaScreen->playerRegion || DittoIsRegionMapVisited(next))
            return next;
    }
    return region;
}

// 0 Hoenn, 1 Kanto, 2 Johto, 3 the Sevii Islands, as the PLACES page counts them.
u8 DittoGetAreaRegionOfPlayer(void)
{
    u8 region = GetRegionOfMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);

    if (region == AREA_REGION_HOENN)
        return 0;
    if (region == AREA_REGION_KANTO)
        return 1;
    return region == AREA_REGION_JOHTO ? 2 : 3;
}

static u8 GetRegionOfMap(u8 group, u8 num)
{
    u8 region;
    u16 x, y, width, height;

    if (group >= MAP_GROUP(MAP_PALLET_TOWN) && group <= MAP_GROUP(MAP_ROUTE25_SEA_COTTAGE))
        return AREA_REGION_KANTO;
    if (group >= MAP_GROUP(MAP_OLIVINE_POKECENTER_1F) && group <= MAP_GROUP(MAP_ROUTE_30))
        return AREA_REGION_JOHTO;
    if (group >= MAP_GROUP(MAP_ONE_ISLAND) && group <= MAP_GROUP(MAP_SEVEN_ISLAND_SEVAULT_CANYON_HOUSE))
    {
        // The Sevii Islands: whichever of their map pages has this section, if there are any.
        for (region = AREA_REGION_SEVII; region < DittoGetNumRegionMaps(); region++)
        {
            if (GetSectionBox(region, GetRegionMapSectionId(group, num), &x, &y, &width, &height))
                return region;
        }
        return 0xFF;
    }
    return AREA_REGION_HOENN;
}

// The region whose picture shows a map's wild Pokémon. The sea link counts as Hoenn for the player
// (as for Fly and the wall map), but its last cave room and the isle outside are on Route 21.
static u8 GetRegionOfWildMap(u8 group, u8 num)
{
    if (group == MAP_GROUP(MAP_ROUTE135) && (num == MAP_NUM(MAP_TIDAL_HOLLOW_WEST) || num == MAP_NUM(MAP_ROUTE21_TIDAL_ISLE)))
        return AREA_REGION_KANTO;
    return GetRegionOfMap(group, num);
}

// A section's square on one region's picture, in screen tiles: from the map itself, or for the
// Sevii dungeons (which the map picture does not draw) from the table above.
static bool32 GetSectionBox(u8 region, mapsec_u16_t mapSecId, u16 *x, u16 *y, u16 *width, u16 *height)
{
    u32 i;

    if (DittoGetRegionMapBox(region, mapSecId, x, y, width, height))
        return TRUE;
    for (i = 0; i < ARRAY_COUNT(sSeviiDungeonCells); i++)
    {
        if (sSeviiDungeonCells[i].mapSecId == mapSecId
         && region == AREA_REGION_SEVII + sSeviiDungeonCells[i].page)
        {
            DittoGetRegionMapCell(region, sSeviiDungeonCells[i].x, sSeviiDungeonCells[i].y, x, y);
            *width = *height = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// Where a map section's marker or glow goes on the shown region's picture, in screen tiles.
static bool32 GetAreaBox(mapsec_u16_t mapSecId, u16 *x, u16 *y, u16 *width, u16 *height)
{
    u32 i;

    if (GetSectionBox(sPokedexAreaScreen->region, mapSecId, x, y, width, height))
        return TRUE;
    if (sPokedexAreaScreen->region == AREA_REGION_KANTO)
    {
        for (i = 0; i < ARRAY_COUNT(sKantoDungeonCells); i++)
        {
            if (sKantoDungeonCells[i].mapSecId == mapSecId
             && DittoGetRegionMapBox(AREA_REGION_KANTO, MAPSEC_PALLET_TOWN, x, y, width, height))
            {
                // Pallet Town's box is at cell (4, 11): offset from it to the dungeon's cell.
                *x += sKantoDungeonCells[i].x - 4;
                *y += sKantoDungeonCells[i].y - 11;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Adds a map to the glows (a town or route drawn on the picture) or the markers (anything else).
// FALSE if the screen cannot show it.
static bool32 AddMapWithMon(u8 mapGroup, u8 mapNum)
{
    u16 x, y, width, height;
    mapsec_u16_t mapSecId;

    if (sPokedexAreaScreen->region == AREA_REGION_HOENN)
    {
        switch (mapGroup)
        {
        case MAP_GROUP_TOWNS_AND_ROUTES:
            SetAreaHasMon(mapGroup, mapNum);
            return TRUE;
        case MAP_GROUP_DUNGEONS:
        case MAP_GROUP_SPECIAL_AREA:
            return SetSpecialMapHasMon(mapGroup, mapNum);
        case MAP_GROUP(MAP_ROUTE135): // the sea link's Hoenn half
            if (mapNum == MAP_NUM(MAP_ROUTE135))
                SetAreaHasMon(mapGroup, mapNum);
            else
                return SetSpecialMapHasMon(mapGroup, mapNum);
            return TRUE;
        }
        return FALSE;
    }

    mapSecId = GetRegionMapSectionId(mapGroup, mapNum);
    if (!GetAreaBox(mapSecId, &x, &y, &width, &height))
        return FALSE;
    switch (GetMapTypeByGroupAndId(mapGroup, mapNum))
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        // A route drawn on the picture glows. Kanto's forest and Safari Zone have no square.
        if (DittoGetRegionMapBox(sPokedexAreaScreen->region, mapSecId, &x, &y, &width, &height))
        {
            SetAreaHasMon(mapGroup, mapNum);
            return TRUE;
        }
        break;
    }
    return SetSpecialMapHasMon(mapGroup, mapNum);
}

static void SetAreaHasMon(u16 mapGroup, u16 mapNum)
{
    if (sPokedexAreaScreen->numOverworldAreas < MAX_AREA_HIGHLIGHTS)
    {
        sPokedexAreaScreen->overworldAreasWithMons[sPokedexAreaScreen->numOverworldAreas].mapGroup = mapGroup;
        sPokedexAreaScreen->overworldAreasWithMons[sPokedexAreaScreen->numOverworldAreas].mapNum = mapNum;
        sPokedexAreaScreen->overworldAreasWithMons[sPokedexAreaScreen->numOverworldAreas].regionMapSectionId = CorrectSpecialMapSecId(Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId);
        sPokedexAreaScreen->numOverworldAreas++;
    }
}

static bool32 SetSpecialMapHasMon(u16 mapGroup, u16 mapNum)
{
    int i;

    if (sPokedexAreaScreen->numSpecialAreas < MAX_AREA_MARKERS)
    {
        mapsec_u16_t regionMapSectionId = GetRegionMapSectionId(mapGroup, mapNum);
        if (regionMapSectionId < MAPSEC_NONE)
        {
            // Don't highlight the area if it's a moving area (Marine/Terra Cave)
            for (i = 0; i < ARRAY_COUNT(sMovingRegionMapSections); i++)
            {
                if (regionMapSectionId == sMovingRegionMapSections[i])
                    return FALSE;
            }

            // Don't highlight the area if it's an undiscovered landmark (e.g. Sky Pillar)
            for (i = 0; sLandmarkData[i][0] != MAPSEC_NONE; i++)
            {
                if (regionMapSectionId == sLandmarkData[i][0] && !FlagGet(sLandmarkData[i][1]))
                    return FALSE;
            }

            // Check if this special area is already being tracked
            for (i = 0; i < sPokedexAreaScreen->numSpecialAreas; i++)
            {
                if (sPokedexAreaScreen->specialAreaRegionMapSectionIds[i] == regionMapSectionId)
                    break;
            }

            if (i == sPokedexAreaScreen->numSpecialAreas)
            {
                // New special area
                sPokedexAreaScreen->specialAreaRegionMapSectionIds[i] = regionMapSectionId;
                sPokedexAreaScreen->numSpecialAreas++;
            }
            return TRUE;
        }
    }
    return FALSE;
}

static mapsec_u16_t GetRegionMapSectionId(u8 mapGroup, u8 mapNum)
{
    return Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId;
}

// Project Ditto: the times of day (AREA_TIME_*) this map has the species. A missing morning or
// night table means the plain (day) table; water and Rock Smash are the same all day.
static u8 MapSpeciesTimes(const struct WildPokemonHeader *info, u16 species)
{
    u8 times = 0;
    const struct WildPokemonInfo *morning = info->landMonsInfoMorning ? info->landMonsInfoMorning : info->landMonsInfo;
    const struct WildPokemonInfo *night = info->landMonsInfoNight ? info->landMonsInfoNight : info->landMonsInfo;
    const struct WildPokemonInfo *nightFishing = info->fishingMonsInfoNight ? info->fishingMonsInfoNight : info->fishingMonsInfo;

    // If this is a header for Altering Cave, skip it if it's not the current Altering Cave encounter set
    if (GetRegionMapSectionId(info->mapGroup, info->mapNum) == MAPSEC_ALTERING_CAVE)
    {
        sPokedexAreaScreen->alteringCaveCounter++;
        if (sPokedexAreaScreen->alteringCaveCounter != sPokedexAreaScreen->alteringCaveId + 1)
            return 0;
    }

    if (MonListHasSpecies(morning, species, NUM_LAND_MONS_ENCOUNTER_SLOTS))
        times |= AREA_TIME_MORNING;
    if (MonListHasSpecies(info->landMonsInfo, species, NUM_LAND_MONS_ENCOUNTER_SLOTS))
        times |= AREA_TIME_DAY;
    if (MonListHasSpecies(night, species, NUM_LAND_MONS_ENCOUNTER_SLOTS))
        times |= AREA_TIME_NIGHT;
    if (MonListHasSpecies(info->fishingMonsInfo, species, NUM_FISHING_MONS_ENCOUNTER_SLOTS))
        times |= AREA_TIME_MORNING | AREA_TIME_DAY;
    if (MonListHasSpecies(nightFishing, species, NUM_FISHING_MONS_ENCOUNTER_SLOTS))
        times |= AREA_TIME_NIGHT;
    if (MonListHasSpecies(info->waterMonsInfo, species, NUM_WATER_MONS_ENCOUNTER_SLOTS)
     || MonListHasSpecies(info->rockSmashMonsInfo, species, NUM_ROCK_SMASH_MONS_ENCOUNTER_SLOTS))
        times = AREA_TIME_ALL;
    return times;
}

static bool8 MonListHasSpecies(const struct WildPokemonInfo *info, u16 species, u16 size)
{
    u16 i;
    if (info != NULL)
    {
        for (i = 0; i < size; i++)
        {
            if (info->wildPokemon[i].species == species)
                return TRUE;
        }
    }
    return FALSE;
}

static void BuildAreaGlowTilemap(void)
{
    u16 i, y, x, j;

    // Reset tilemap
    for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaGlowTilemap); i++)
        sPokedexAreaScreen->areaGlowTilemap[i] = 0;

    // For each area with this species, scan the region map layout and find any locations that have a matching mapsec.
    // Add a "full glow" indicator for these matching spaces.
    for (i = 0; i < sPokedexAreaScreen->numOverworldAreas; i++)
    {
        j = 0;
        for (y = 0; y < AREA_SCREEN_HEIGHT; y++)
        {
            for (x = 0; x < AREA_SCREEN_WIDTH; x++)
            {
                if (GetRegionMapSecIdAt(x, y) == sPokedexAreaScreen->overworldAreasWithMons[i].regionMapSectionId)
                    sPokedexAreaScreen->areaGlowTilemap[j] = GLOW_FULL;
                j++;
            }
        }
    }

    // Scan the tilemap. For every "full glow" indicator added above, fill in its edges and corners.
    j = 0;
    for (y = 0; y < AREA_SCREEN_HEIGHT; y++)
    {
        for (x = 0; x < AREA_SCREEN_WIDTH; x++)
        {
            if (sPokedexAreaScreen->areaGlowTilemap[j] == GLOW_FULL)
            {
                // The "tile != GLOW_FULL" check is pointless in all of these conditionals,
                // since there's no harm in OR'ing 0xFFFF with anything else.

                // Edges
                if (x != 0 && sPokedexAreaScreen->areaGlowTilemap[j - 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j - 1] |= GLOW_EDGE_L;
                if (x != AREA_SCREEN_WIDTH - 1 && sPokedexAreaScreen->areaGlowTilemap[j + 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j + 1] |= GLOW_EDGE_R;
                if (y != 0 && sPokedexAreaScreen->areaGlowTilemap[j - AREA_SCREEN_WIDTH] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j - AREA_SCREEN_WIDTH] |= GLOW_EDGE_T;
                if (y != AREA_SCREEN_HEIGHT - 1 && sPokedexAreaScreen->areaGlowTilemap[j + AREA_SCREEN_WIDTH] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j + AREA_SCREEN_WIDTH] |= GLOW_EDGE_B;

                // Corners
                if (x != 0 && y != 0 && sPokedexAreaScreen->areaGlowTilemap[j - AREA_SCREEN_WIDTH - 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j - AREA_SCREEN_WIDTH - 1] |= GLOW_CORNER_TL;
                if (x != AREA_SCREEN_WIDTH - 1 && y != 0 && sPokedexAreaScreen->areaGlowTilemap[j - AREA_SCREEN_WIDTH + 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j - AREA_SCREEN_WIDTH + 1] |= GLOW_CORNER_TR;
                if (x != 0 && y != AREA_SCREEN_HEIGHT - 1 && sPokedexAreaScreen->areaGlowTilemap[j + AREA_SCREEN_WIDTH - 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j + AREA_SCREEN_WIDTH - 1] |= GLOW_CORNER_BL;
                if (x != AREA_SCREEN_WIDTH - 1 && y != AREA_SCREEN_HEIGHT - 1 && sPokedexAreaScreen->areaGlowTilemap[j + AREA_SCREEN_WIDTH + 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[j + AREA_SCREEN_WIDTH + 1] |= GLOW_CORNER_BR;
            }

            j++;
        }
    }

    // Scan the tilemap again. Replace the "full tile" indicators with the actual tile id,
    // and remove corner flags when they're overlapped by an edge.
    for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaGlowTilemap); i++)
    {
        if (sPokedexAreaScreen->areaGlowTilemap[i] == GLOW_FULL)
        {
            sPokedexAreaScreen->areaGlowTilemap[i] = GLOW_TILE_FULL;
            sPokedexAreaScreen->areaGlowTilemap[i] |= (GLOW_PALETTE << 12);
        }
        else if (sPokedexAreaScreen->areaGlowTilemap[i])
        {
            // Get rid of overlapping flags.
            // This is pointless, as sAreaGlowTilemapMapping can handle overlaps.
            if (sPokedexAreaScreen->areaGlowTilemap[i] & GLOW_EDGE_L)
                sPokedexAreaScreen->areaGlowTilemap[i] &= ~(GLOW_CORNER_TL | GLOW_CORNER_BL);
            if (sPokedexAreaScreen->areaGlowTilemap[i] & GLOW_EDGE_R)
                sPokedexAreaScreen->areaGlowTilemap[i] &= ~(GLOW_CORNER_TR | GLOW_CORNER_BR);
            if (sPokedexAreaScreen->areaGlowTilemap[i] & GLOW_EDGE_T)
                sPokedexAreaScreen->areaGlowTilemap[i] &= ~(GLOW_CORNER_TR | GLOW_CORNER_TL);
            if (sPokedexAreaScreen->areaGlowTilemap[i] & GLOW_EDGE_B)
                sPokedexAreaScreen->areaGlowTilemap[i] &= ~(GLOW_CORNER_BR | GLOW_CORNER_BL);

            // Assign tile id
            sPokedexAreaScreen->areaGlowTilemap[i] = sAreaGlowTilemapMapping[sPokedexAreaScreen->areaGlowTilemap[i]];
            sPokedexAreaScreen->areaGlowTilemap[i] |= (GLOW_PALETTE << 12);
        }
    }
}

static void StartAreaGlow(void)
{
    if (sPokedexAreaScreen->numSpecialAreas && sPokedexAreaScreen->numOverworldAreas == 0)
        sPokedexAreaScreen->showingMarkers = TRUE;
    else
        sPokedexAreaScreen->showingMarkers = FALSE;

    sPokedexAreaScreen->markerTimer = 0;
    sPokedexAreaScreen->glowTimer = 0;
    sPokedexAreaScreen->areaShadeBldArgLo = 0;
    sPokedexAreaScreen->areaShadeBldArgHi = 64;
    sPokedexAreaScreen->markerFlashCounter = 1;
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 16));
    DoAreaGlow();
}

static void DoAreaGlow(void)
{
    u16 x, y;
    u16 i;

    if (!sPokedexAreaScreen->showingMarkers)
    {
        // Showing area glow
        if (sPokedexAreaScreen->markerTimer == 0)
        {
            sPokedexAreaScreen->glowTimer++;
            if (sPokedexAreaScreen->glowTimer & 1)
                sPokedexAreaScreen->areaShadeBldArgLo = (sPokedexAreaScreen->areaShadeBldArgLo + 4) & 0x7f;
            else
                sPokedexAreaScreen->areaShadeBldArgHi = (sPokedexAreaScreen->areaShadeBldArgHi + 4) & 0x7f;

            x = gSineTable[sPokedexAreaScreen->areaShadeBldArgLo] >> 4;
            y = gSineTable[sPokedexAreaScreen->areaShadeBldArgHi] >> 4;
            SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(x, y));
            sPokedexAreaScreen->markerTimer = 0;
            if (sPokedexAreaScreen->glowTimer == 64)
            {
                // Done glowing, reset and try to switch to the special area markers
                sPokedexAreaScreen->glowTimer = 0;
                if (sPokedexAreaScreen->numSpecialAreas != 0)
                    sPokedexAreaScreen->showingMarkers = TRUE;
            }
        }
        else
            sPokedexAreaScreen->markerTimer--;
    }
    else
    {
        // Showing special area markers
        sPokedexAreaScreen->markerTimer++;
        if (sPokedexAreaScreen->markerTimer > 12)
        {
            sPokedexAreaScreen->markerTimer = 0;

            // Flash the marker
            // With a max of 4, the marker will disappear twice
            sPokedexAreaScreen->markerFlashCounter++;
            for (i = 0; i < sPokedexAreaScreen->numAreaMarkerSprites; i++)
                sPokedexAreaScreen->areaMarkerSprites[i]->invisible = sPokedexAreaScreen->markerFlashCounter & 1;

            if (sPokedexAreaScreen->markerFlashCounter > 4)
            {
                // Done flashing, reset and try to switch to the area glow
                sPokedexAreaScreen->markerFlashCounter = 1;
                if (sPokedexAreaScreen->numOverworldAreas != 0)
                    sPokedexAreaScreen->showingMarkers = FALSE;
            }
        }
    }
}

#define tState data[0]

void ShowPokedexAreaScreen(u16 species, u8 *screenSwitchState)
{
    u8 taskId;

    sPokedexAreaScreen = AllocZeroed(sizeof(*sPokedexAreaScreen));
    sPokedexAreaScreen->species = species;
    sPokedexAreaScreen->screenSwitchState = screenSwitchState;
    screenSwitchState[0] = 0;
    // Open on the player's own region.
    sPokedexAreaScreen->region = GetRegionOfMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    if (sPokedexAreaScreen->region >= DittoGetNumRegionMaps())
        sPokedexAreaScreen->region = AREA_REGION_KANTO; // a Sevii map with no square (indoors)
    sPokedexAreaScreen->playerRegion = sPokedexAreaScreen->region;
    taskId = CreateTask(Task_ShowPokedexAreaScreen, 0);
    gTasks[taskId].tState = 0;
}

static void Task_ShowPokedexAreaScreen(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
    case 0:
        ResetSpriteData();
        FreeAllSpritePalettes();
        HideBg(3);
        HideBg(2);
        HideBg(0);
        break;
    case 1:
        SetBgAttribute(3, BG_ATTR_CHARBASEINDEX, 3);
        LoadPokedexAreaMapGfx(&sPokedexAreaMapTemplate);
        if (sPokedexAreaScreen->region != AREA_REGION_HOENN)
        {
            const u32 *gfx, *tilemap;
            const u16 *pal;

            DittoGetRegionMapPicture(sPokedexAreaScreen->region, &gfx, &tilemap, &pal);
            DittoLoadPokedexAreaRegion(gfx, tilemap, pal, sPokedexAreaScreen->regionTilemap);
        }
        StringFill(sPokedexAreaScreen->charBuffer, CHAR_SPACE, 16);
        break;
    case 2:
        if (TryShowPokedexAreaMap() == TRUE)
            return;
        PokedexAreaMapChangeBgY(-8);
        break;
    case 3:
        ResetDrawAreaGlowState();
        break;
    case 4:
        if (DrawAreaGlow())
            return;
        break;
    case 5:
        ShowRegionMapForPokedexAreaScreen(&sPokedexAreaScreen->regionMap, sPokedexAreaScreen->region,
                                          sPokedexAreaScreen->region == sPokedexAreaScreen->playerRegion);
        if (sPokedexAreaScreen->region == sPokedexAreaScreen->playerRegion)
            CreateRegionMapPlayerIcon(1, 1);
        PokedexAreaScreen_UpdateRegionMapVariablesAndVideoRegs(0, -8);
        break;
    case 6:
        CreateAreaMarkerSprites();
        break;
    case 7:
        LoadAreaUnknownGraphics();
        break;
    case 8:
        CreateAreaUnknownSprites();
        CreateAreaLabelSprites();
        break;
    case 9:
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 16, 0, RGB_BLACK);
        break;
    case 10:
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG0 | BLDCNT_TGT2_ALL);
        StartAreaGlow();
        ShowBg(2);
        ShowBg(3); // TryShowPokedexAreaMap will have done this already
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON);
        break;
    case 11:
        gTasks[taskId].func = Task_HandlePokedexAreaScreenInput;
        gTasks[taskId].tState = 0;
        return;
    }

    gTasks[taskId].tState++;
}

static void Task_HandlePokedexAreaScreenInput(u8 taskId)
{
    DoAreaGlow();
    switch (gTasks[taskId].tState)
    {
    default:
        gTasks[taskId].tState = 0;
        // fall through
    case 0:
        if (gPaletteFade.active)
            return;
        break;
    case 1:
        if (JOY_NEW(B_BUTTON))
        {
            gTasks[taskId].data[1] = 1;
            PlaySE(SE_PC_OFF);
        }
        else if (JOY_NEW(DPAD_RIGHT) || (JOY_NEW(R_BUTTON) && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
        {
            gTasks[taskId].data[1] = 2;
            PlaySE(SE_DEX_PAGE);
        }
        else if (JOY_NEW(DPAD_UP | DPAD_DOWN)
              && GetNextShownRegion(1) != sPokedexAreaScreen->region)
        {
            sPokedexAreaScreen->region = GetNextShownRegion(JOY_NEW(DPAD_UP) ? -1 : 1);
            gTasks[taskId].data[1] = 3;
            PlaySE(SE_DEX_PAGE);
        }
        else
            return;
        break;
    case 2:
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 16, RGB_BLACK);
        break;
    case 3:
        if (gPaletteFade.active)
            return;
        DestroyAreaScreenSprites();
        if (gTasks[taskId].data[1] == 3)
        {
            // Another region: build the screen again.
            FreePokedexAreaMapBgNum();
            gTasks[taskId].data[1] = 0;
            gTasks[taskId].tState = 0;
            gTasks[taskId].func = Task_ShowPokedexAreaScreen;
            return;
        }
        sPokedexAreaScreen->screenSwitchState[0] = gTasks[taskId].data[1];
        ResetPokedexAreaMapBg();
        DestroyTask(taskId);
        FreePokedexAreaMapBgNum();
        FREE_AND_SET_NULL(sPokedexAreaScreen);
        return;
    }

    gTasks[taskId].tState++;
}

static void ResetPokedexAreaMapBg(void)
{
    SetBgAttribute(3, BG_ATTR_CHARBASEINDEX, 0);
    SetBgAttribute(3, BG_ATTR_PALETTEMODE, 0);
}

// Creates the circular sprites to highlight special areas (like caves) where a Pokémon can be found
static void CreateAreaMarkerSprites(void)
{
    u8 spriteId;
    static s16 x;
    static s16 y;
    static s16 i;
    static mapsec_s16_t mapSecId;
    static s16 numSprites;
    u16 boxX, boxY, boxWidth, boxHeight;

    LoadSpriteSheet(&sAreaMarkerSpriteSheet);
    LoadSpritePalette(&sAreaMarkerSpritePalette);
    numSprites = 0;
    for (i = 0; i < sPokedexAreaScreen->numSpecialAreas; i++)
    {
        mapSecId = sPokedexAreaScreen->specialAreaRegionMapSectionIds[i];
        if (!GetAreaBox(mapSecId, &boxX, &boxY, &boxWidth, &boxHeight))
            continue;
        x = 8 * boxX + 4 + 4 * (boxWidth - 1);
        y = 8 * boxY + 12 + 4 * (boxHeight - 1);
        spriteId = CreateSprite(&sAreaMarkerSpriteTemplate, x, y, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].invisible = TRUE;
            sPokedexAreaScreen->areaMarkerSprites[numSprites++] = &gSprites[spriteId];
        }
    }

    sPokedexAreaScreen->numAreaMarkerSprites = numSprites;
}

static void DestroyAreaScreenSprites(void)
{
    u16 i;

    FreeSpriteTilesByTag(TAG_AREA_LABEL);
    FreeSpritePaletteByTag(TAG_AREA_LABEL);
    FreeSpritePaletteByTag(TAG_AREA_LABEL_DIM);
    for (i = 0; i < NUM_AREA_LABELS; i++)
    {
        if (sPokedexAreaScreen->labelSprites[i])
            DestroySprite(sPokedexAreaScreen->labelSprites[i]);
    }

    // Destroy area marker sprites
    FreeSpriteTilesByTag(TAG_AREA_MARKER);
    FreeSpritePaletteByTag(TAG_AREA_MARKER);
    for (i = 0; i < sPokedexAreaScreen->numAreaMarkerSprites; i++)
        DestroySprite(sPokedexAreaScreen->areaMarkerSprites[i]);

    // Destroy "Area Unknown" sprites
    FreeSpriteTilesByTag(TAG_AREA_UNKNOWN);
    FreeSpritePaletteByTag(TAG_AREA_UNKNOWN);
    for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaUnknownSprites); i++)
    {
        if (sPokedexAreaScreen->areaUnknownSprites[i])
            DestroySprite(sPokedexAreaScreen->areaUnknownSprites[i]);
    }
}

static const struct OamData sAreaLabelOamData =
{
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 0
};

static void CreateAreaLabelSprites(void)
{
    static const struct SpriteSheet sheet = {sAreaLabel_Gfx, sizeof(sAreaLabel_Gfx), TAG_AREA_LABEL};
    static const struct SpritePalette lit = {sAreaLabel_Pal, TAG_AREA_LABEL};
    static const struct SpritePalette dim = {sAreaLabelDim_Pal, TAG_AREA_LABEL_DIM};
    static const s16 sPos[NUM_AREA_LABELS][2] = {{22, 151}, {56, 151}, {90, 151}, {220, 28}, {195, 28}};
    struct SpriteTemplate template = {TAG_AREA_LABEL, TAG_AREA_LABEL, &sAreaLabelOamData, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};
    u32 i, frame;

    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&lit);
    LoadSpritePalette(&dim);
    for (i = 0; i < NUM_AREA_LABELS; i++)
    {
        u8 spriteId;

        template.paletteTag = TAG_AREA_LABEL;
        if (i < 3)
        {
            frame = LABEL_MORN + i;
            if (!(sPokedexAreaScreen->timeMask & (1 << i)))
                template.paletteTag = TAG_AREA_LABEL_DIM;
        }
        else if (i == 3)
            frame = LABEL_HOENN + min(sPokedexAreaScreen->region, AREA_REGION_SEVII);
        else if (GetNextShownRegion(1) != sPokedexAreaScreen->region)
            frame = LABEL_ARROWS;
        else
        {
            sPokedexAreaScreen->labelSprites[i] = NULL; // one region only: no UP/DOWN sign
            continue;
        }
        spriteId = CreateSprite(&template, sPos[i][0], sPos[i][1], 0);
        sPokedexAreaScreen->labelSprites[i] = NULL;
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.tileNum += frame * 8;
            sPokedexAreaScreen->labelSprites[i] = &gSprites[spriteId];
        }
    }
}

static void LoadAreaUnknownGraphics(void)
{
    struct SpriteSheet spriteSheet = {
        .data = sPokedexAreaScreen->areaUnknownGraphicsBuffer,
        .size = sizeof(sPokedexAreaScreen->areaUnknownGraphicsBuffer),
        .tag = TAG_AREA_UNKNOWN,
    };
    LZ77UnCompWram(gPokedexAreaScreenAreaUnknown_Gfx, sPokedexAreaScreen->areaUnknownGraphicsBuffer);
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&sAreaUnknownSpritePalette);
}

static void CreateAreaUnknownSprites(void)
{
    u16 i;

    if (sPokedexAreaScreen->numOverworldAreas || sPokedexAreaScreen->numSpecialAreas)
    {
        // The current species is present on the map, don't create any "Area Unknown" sprites
        for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaUnknownSprites); i++)
            sPokedexAreaScreen->areaUnknownSprites[i] = NULL;
    }
    else
    {
        // The current species is absent on the map, try to create "Area Unknown" sprites
        for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaUnknownSprites); i++)
        {
            u8 spriteId = CreateSprite(&sAreaUnknownSpriteTemplate, i * 32 + 160, 140, 0);
            if (spriteId != MAX_SPRITES)
            {
                gSprites[spriteId].oam.tileNum += i * 16;
                sPokedexAreaScreen->areaUnknownSprites[i] = &gSprites[spriteId];
            }
            else
            {
                // Failed to create sprite
                sPokedexAreaScreen->areaUnknownSprites[i] = NULL;
            }
        }
    }
}
