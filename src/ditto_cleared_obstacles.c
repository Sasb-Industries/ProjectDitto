// Project Ditto: cut trees and smashed rocks stay gone. Each has a saved flag, listed in
// src/data/ditto_cleared_obstacles.h. The object itself keeps its temporary flag (which the
// removal sets, and a map load clears); after a map loads, that flag is set again for every
// obstacle already cleared.
#include "global.h"
#include "ditto_cleared_obstacles.h"
#include "event_data.h"
#include "constants/flags.h"
#include "constants/maps.h"

struct ClearedObstacle
{
    u8 mapGroup;
    u8 mapNum;
    s16 x;
    s16 y;
    u16 flag;
};

#include "data/ditto_cleared_obstacles.h"

// The saved flag of the obstacle at this template on the current map, or 0.
static u16 GetClearedFlag(const struct ObjectEventTemplate *template)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sClearedObstacles); i++)
    {
        const struct ClearedObstacle *entry = &sClearedObstacles[i];

        if (entry->mapGroup == gSaveBlock1Ptr->location.mapGroup
         && entry->mapNum == gSaveBlock1Ptr->location.mapNum
         && entry->x == template->x && entry->y == template->y)
            return entry->flag;
    }
    return 0;
}

// Run after a map's object templates are loaded and temporary flags cleared.
void DittoHideClearedObstacles(void)
{
    u32 i;

    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[i];
        u16 flag = GetClearedFlag(template);

        if (flag != 0 && FlagGet(flag))
            FlagSet(template->flagId);
    }
}

// Special: the tree or rock in VAR_LAST_TALKED has been cleared for good.
void DittoRememberClearedObstacle(void)
{
    u32 i;

    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[i];

        if (template->localId == gSpecialVar_LastTalked)
        {
            u16 flag = GetClearedFlag(template);

            if (flag != 0)
                FlagSet(flag);
            return;
        }
    }
}
