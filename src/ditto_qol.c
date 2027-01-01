// Project Ditto quality-of-life features (docs/ditto/design.md).
#include "global.h"
#include "constants/characters.h"
#include "ditto_qol.h"
#include "event_data.h"
#include "item.h"
#include "party_menu.h"
#include "pokemon.h"
#include "string_util.h"
#include "data.h"
#include "constants/item_effects.h"
#include "constants/items.h"
#include "constants/vars.h"

// The kind of Repel last used, offered again when one runs out. Not saved: after loading a
// save the first kind in the bag is offered.
static EWRAM_DATA u16 sLastRepel = ITEM_NONE;

void DittoRememberRepel(u16 itemId)
{
    sLastRepel = itemId;
}

// VAR_RESULT = the Repel to offer, or ITEM_NONE if the bag has none.
void DittoFindRepel(void)
{
    static const u16 sRepels[] = {ITEM_REPEL, ITEM_SUPER_REPEL, ITEM_MAX_REPEL, ITEM_ULTRA_REPEL};
    u32 i;

    gSpecialVar_Result = ITEM_NONE;
    if (sLastRepel != ITEM_NONE && CheckBagHasItem(sLastRepel, 1))
    {
        gSpecialVar_Result = sLastRepel;
        return;
    }
    for (i = 0; i < ARRAY_COUNT(sRepels); i++)
    {
        if (CheckBagHasItem(sRepels[i], 1))
        {
            gSpecialVar_Result = sRepels[i];
            return;
        }
    }
}

// Uses the Repel whose id is in VAR_0x8004.
void DittoUseRepel(void)
{
    VarSet(VAR_REPEL_STEP_COUNT, GetItemHoldEffectParam(gSpecialVar_0x8004));
    RemoveBagItem(gSpecialVar_0x8004, 1);
    DittoRememberRepel(gSpecialVar_0x8004);
}

// STR_VAR_1 = the move of the TM or HM in VAR_0x8000, or empty. Run before the pocket
// switch in obtain_item.inc, which overwrites VAR_0x8000.
void DittoBufferObtainedTMMove(void)
{
    gStringVar1[0] = EOS;
    if (IS_TMHM_ITEM(gSpecialVar_0x8000))
        StringCopy(gStringVar1, gMoveNames[ItemIdToBattleMoveId(gSpecialVar_0x8000)]);
}

// VAR_RESULT = TRUE if DittoBufferObtainedTMMove found a move.
void DittoHasObtainedTMMove(void)
{
    gSpecialVar_Result = gStringVar1[0] != EOS;
}

// Items that heal HP, PP or status: after using one, the party menu stays open while there
// are more.
bool32 DittoIsHealingItem(u16 itemId)
{
    switch (GetItemEffectType(itemId))
    {
    case ITEM_EFFECT_HEAL_HP:
    case ITEM_EFFECT_CURE_POISON:
    case ITEM_EFFECT_CURE_SLEEP:
    case ITEM_EFFECT_CURE_BURN:
    case ITEM_EFFECT_CURE_FREEZE:
    case ITEM_EFFECT_CURE_PARALYSIS:
    case ITEM_EFFECT_CURE_CONFUSION:
    case ITEM_EFFECT_CURE_INFATUATION:
    case ITEM_EFFECT_CURE_ALL_STATUS:
    case ITEM_EFFECT_HEAL_PP:
        return TRUE;
    default:
        return FALSE;
    }
}
