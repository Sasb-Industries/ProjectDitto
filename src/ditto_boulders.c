// Project Ditto: boulders that fall through holes, as in FireRed's Seafoam Islands.
//
// A Strength boulder pushed onto a hole drops to the floor below: it disappears here and the
// matching boulder on the lower floor is revealed by clearing its hide flag (FireRed keeps that
// flag in the boulder object's trainer-type field; this engine has the table below instead).
// A hole is a step-on warp tile (MB_NON_ANIMATED_DOOR, which is what FireRed's MB_FALL_WARP
// imports as) whose warp leads to another cave floor, not out to the route.
#include "global.h"
#include "ditto_boulders.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "script.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "script.h"
#include "sound.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/songs.h"

extern const u8 DittoJohto_EventScript_BoulderFell[];

struct BoulderHole
{
    u16 map;       // MAP_* (number in the low byte, group in the high byte)
    u8 x, y;       // the boulder's starting tile in the map's object list
    u16 revealFlag; // hide flag of the boulder on the floor below; 0: nothing appears
};

// Every pushable boulder on a Seafoam floor. The ones with no flag are the two that stand in the
// fast current on B3F and B4F, and the decoys beside the B3F holes.
static const struct BoulderHole sBoulderHoles[] =
{
    { MAP_SEAFOAM_ISLANDS_1F,  22, 12, FLAG_KANTO_HIDE_SEAFOAM_B1F_BOULDER_1 },
    { MAP_SEAFOAM_ISLANDS_1F,  32,  9, FLAG_KANTO_HIDE_SEAFOAM_B1F_BOULDER_2 },
    { MAP_SEAFOAM_ISLANDS_B1F, 22,  8, FLAG_KANTO_HIDE_SEAFOAM_B2F_BOULDER_1 },
    { MAP_SEAFOAM_ISLANDS_B1F, 30,  8, FLAG_KANTO_HIDE_SEAFOAM_B2F_BOULDER_2 },
    { MAP_SEAFOAM_ISLANDS_B2F, 22,  8, FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_1 },
    { MAP_SEAFOAM_ISLANDS_B2F, 30,  8, FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_2 },
    { MAP_SEAFOAM_ISLANDS_B3F, 23,  8, 0 },
    { MAP_SEAFOAM_ISLANDS_B3F, 24,  8, 0 },
    { MAP_SEAFOAM_ISLANDS_B3F, 12, 16, FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_2 },
    { MAP_SEAFOAM_ISLANDS_B3F, 13, 16, 0 },
    { MAP_SEAFOAM_ISLANDS_B3F,  9, 16, 0 },
    { MAP_SEAFOAM_ISLANDS_B3F,  6, 17, FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_1 },
    { MAP_SEAFOAM_ISLANDS_B4F,  8, 18, 0 },
    { MAP_SEAFOAM_ISLANDS_B4F,  9, 18, 0 },
    // Victory Road 3F's boulder falls onto the 2F switch room.
    { MAP_VICTORY_ROAD_3F, 33, 18, FLAG_KANTO_HIDE_VICTORY_ROAD_2F_BOULDER },
};

// Johto's holes (Crystal's stone tables): each boulder falls only through its own hole. The
// boulder's own hide flag is set as it goes (RemoveObjectEventByLocalIdAndMap), which is all
// Blackthorn Gym needs; the Ice Path boulder also appears on the floor below.
struct JohtoBoulderHole
{
    u16 map;
    u8 x, y;          // the boulder's starting tile
    u8 holeX, holeY;
    u16 revealFlag;   // 0: nothing appears
};

static const struct JohtoBoulderHole sJohtoBoulderHoles[] =
{
    { MAP_ICE_PATH_B1F, 11,  7, 11,  2, FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_1A },
    { MAP_ICE_PATH_B1F,  7,  8,  4,  7, FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_2A },
    { MAP_ICE_PATH_B1F,  8,  9,  5, 12, FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_3A },
    { MAP_ICE_PATH_B1F, 17,  7, 12, 13, FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_4A },
    { MAP_BLACKTHORN_GYM_2F, 8,  2, 8, 3, 0 },
    { MAP_BLACKTHORN_GYM_2F, 2,  3, 2, 5, 0 },
    { MAP_BLACKTHORN_GYM_2F, 6, 16, 8, 7, 0 },
};

static const struct JohtoBoulderHole *FindJohtoBoulder(struct ObjectEvent *boulder)
{
    u32 i;
    u16 map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);

    for (i = 0; i < ARRAY_COUNT(sJohtoBoulderHoles); i++)
    {
        if (sJohtoBoulderHoles[i].map == map
         && sJohtoBoulderHoles[i].x == boulder->initialCoords.x - MAP_OFFSET
         && sJohtoBoulderHoles[i].y == boulder->initialCoords.y - MAP_OFFSET)
            return &sJohtoBoulderHoles[i];
    }
    return NULL;
}

static bool8 IsJohtoHole(const struct JohtoBoulderHole *hole, s16 x, s16 y)
{
    return hole != NULL && x - MAP_OFFSET == hole->holeX && y - MAP_OFFSET == hole->holeY;
}

static const struct BoulderHole *FindBoulder(struct ObjectEvent *boulder)
{
    u32 i;
    u16 map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);

    for (i = 0; i < ARRAY_COUNT(sBoulderHoles); i++)
    {
        if (sBoulderHoles[i].map == map
         && sBoulderHoles[i].x == boulder->initialCoords.x - MAP_OFFSET
         && sBoulderHoles[i].y == boulder->initialCoords.y - MAP_OFFSET)
            return &sBoulderHoles[i];
    }
    return NULL;
}

static bool8 IsHole(s16 x, s16 y)
{
    u32 i;
    const struct WarpEvent *warps = gMapHeader.events->warps;

    if (!MetatileBehavior_IsNonAnimDoor(MapGridGetMetatileBehaviorAt(x, y)))
        return FALSE;
    for (i = 0; i < gMapHeader.events->warpCount; i++)
    {
        if (warps[i].x == x - MAP_OFFSET && warps[i].y == y - MAP_OFFSET)
            return (warps[i].mapGroup == MAP_GROUP(MAP_SEAFOAM_ISLANDS_1F) && warps[i].mapNum != MAP_NUM(MAP_ROUTE20))
                || (warps[i].mapGroup == MAP_GROUP(MAP_VICTORY_ROAD_2F) && warps[i].mapNum == MAP_NUM(MAP_VICTORY_ROAD_2F));
    }
    return FALSE;
}

bool8 DittoBoulderCanEnterHole(struct ObjectEvent *boulder, s16 x, s16 y)
{
    return (FindBoulder(boulder) != NULL && IsHole(x, y))
        || IsJohtoHole(FindJohtoBoulder(boulder), x, y);
}

// Called when a pushed boulder has come to rest.
void DittoBoulderCheckFall(struct ObjectEvent *boulder)
{
    const struct BoulderHole *hole = FindBoulder(boulder);
    const struct JohtoBoulderHole *johto = FindJohtoBoulder(boulder);

    if (IsJohtoHole(johto, boulder->currentCoords.x, boulder->currentCoords.y))
    {
        PlaySE(SE_FALL);
        RemoveObjectEventByLocalIdAndMap(boulder->localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        if (johto->revealFlag != 0)
            FlagClear(johto->revealFlag);
        ScriptContext_SetupScript(DittoJohto_EventScript_BoulderFell);
    }
    else if (hole != NULL && IsHole(boulder->currentCoords.x, boulder->currentCoords.y))
    {
        PlaySE(SE_FALL);
        RemoveObjectEventByLocalIdAndMap(boulder->localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        if (hole->revealFlag != 0)
            FlagClear(hole->revealFlag);
    }
}

// FireRed's Victory Road switches: a boulder that comes to rest on a coord event whose value is 99 runs
// its script (FireRed's var never reaches 99, so walking there does nothing).
void DittoBoulderCheckSwitch(struct ObjectEvent *boulder)
{
    u32 i;
    const struct CoordEvent *events = gMapHeader.events->coordEvents;

    for (i = 0; i < gMapHeader.events->coordEventCount; i++)
    {
        if (events[i].index == 99
         && events[i].x == boulder->currentCoords.x - MAP_OFFSET
         && events[i].y == boulder->currentCoords.y - MAP_OFFSET)
        {
            LockPlayerFieldControls();
            ScriptContext_SetupScript(events[i].script);
            return;
        }
    }
}
