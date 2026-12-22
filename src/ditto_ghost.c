#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "decompress.h"
#include "graphics.h"
#include "palette.h"
#include "sprite.h"
#include "task.h"
#include "ditto_ghost.h"

// Project Ditto: FireRed's unidentified GHOST battles. See include/ditto_ghost.h.

const u8 gDittoText_Ghost[] = _("GHOST");

EWRAM_DATA u8 gDittoGhostBattle = DITTO_GHOST_NONE;
EWRAM_DATA bool8 gDittoGhostRevealed = FALSE;

void DittoDecompressGhostFrontPic(u8 battler)
{
    u8 position = GetBattlerPosition(battler);

    LZ77UnCompWram(gGhostFrontPic, gMonSpritesGfxPtr->sprites.ptr[position]);
    LZDecompressWram(gGhostPalette, gDecompressionBuffer);
    LoadPalette(gDecompressionBuffer, OBJ_PLTT_ID(battler), PLTT_SIZE_4BPP);
    LoadPalette(gDecompressionBuffer, BG_PLTT_ID(8) + BG_PLTT_ID(battler), PLTT_SIZE_4BPP);
}

u8 DittoGetGhostSpriteDefault_Y(u8 battler)
{
    if (GetBattlerSide(battler) != B_SIDE_OPPONENT)
        return GetBattlerSpriteCoord(battler, BATTLER_COORD_Y_PIC_OFFSET_DEFAULT);
    else
        return GetBattlerSpriteCoord(battler, BATTLER_COORD_Y);
}

// TRUE while the opponent is still drawn as the GHOST (no gender, no Pokédex entry).
bool8 DittoIsMonShownAsGhost(u8 battler)
{
    return IS_DITTO_GHOST_BATTLE() && !gDittoGhostRevealed && GetBattlerSide(battler) != B_SIDE_PLAYER;
}

// Which side attacks and which is attacked in the "scared" and "get out" animations.
// Arg 0: the player's side is the attacker. Arg 1: the opponent is.
void AnimTask_SafariOrGhost_DecideAnimSides(u8 taskId)
{
    switch (gBattleAnimArgs[0])
    {
    case 0:
        gBattleAnimAttacker = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        gBattleAnimTarget = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        break;
    case 1:
        gBattleAnimAttacker = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        gBattleAnimTarget = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        break;
    }

    DestroyAnimVisualTask(taskId);
}
