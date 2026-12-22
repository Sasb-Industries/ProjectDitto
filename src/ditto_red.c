// Project Ditto: after Red is beaten on Mt. Silver the credits roll again (Crystal).
// The Hall of Fame is not touched (no new record, no ribbons): the game is saved as usual, so
// that Continue wakes the player at Mt. Silver's Pokemon Center, and Emerald's credits play.
// They end in a soft reset.
#include "global.h"
#include "credits.h"
#include "load_save.h"
#include "main.h"
#include "overworld.h"
#include "save.h"
#include "script_pokemon_util.h"
#include "constants/heal_locations.h"

void DittoRedCredits(void)
{
    HealPlayerParty();
    SetContinueGameWarpStatus();
    SetContinueGameWarpToHealLocation(HEAL_LOCATION_JOHTO_SILVER_CAVE_OUTSIDE);
    TrySavingData(SAVE_NORMAL);
    gHasHallOfFameRecords = TRUE; // the player has seen them once: B speeds them up
    SetMainCallback2(CB2_StartCreditsSequence);
}
