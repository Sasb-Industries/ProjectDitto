#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/songs.h"

// Project Ditto: the S.S. Anne sails out of Vermilion Harbor (FireRed's DoSSAnneDepartureCutscene,
// without the wake and smoke sprites, which would need FireRed's graphics and a free palette).
// The script puts the ship's local id in gSpecialVar_0x8004 and calls this with callnative,
// then waits with waitstate; the task ends the wait once the ship has left the screen.

#define tTimer   data[0]
#define tPhase   data[1]
#define tFrames  data[2]
#define tLocalId data[3]

static struct Sprite *GetShipSprite(u8 localId)
{
    u8 objectEventId;

    if (TryGetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objectEventId))
        return NULL;
    return &gSprites[gObjectEvents[objectEventId].spriteId];
}

static void Task_SSAnneDeparture(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *ship = GetShipSprite(tLocalId);

    if (ship == NULL)
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    switch (tPhase)
    {
    case 0: // horn, then a pause
        if (++tTimer == 50)
        {
            tTimer = 0;
            tPhase = 1;
        }
        break;
    case 1: // the ship slides off to the left
        tFrames++;
        if (ship->x + ship->x2 < -120)
        {
            PlaySE(SE_RG_SS_ANNE_HORN);
            tPhase = 2;
        }
        else
        {
            ship->x2 = -(tFrames / 5);
        }
        break;
    case 2: // a last pause
        if (++tTimer == 40)
        {
            DestroyTask(taskId);
            ScriptContext_Enable();
        }
        break;
    }
}

void DoSSAnneDepartureCutscene(void)
{
    u8 taskId;

    PlaySE(SE_RG_SS_ANNE_HORN);
    taskId = CreateTask(Task_SSAnneDeparture, 8);
    gTasks[taskId].tLocalId = gSpecialVar_0x8004;
}
