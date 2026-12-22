// Project Ditto: sorting the bag, and overflow to the item PC (docs/ditto/design.md,
// "Quality of life").
#include "global.h"
#include "battle_pyramid.h"
#include "ditto_bag.h"
#include "event_data.h"
#include "item.h"
#include "string_util.h"
#include "constants/items.h"

// Whether the last item given went to the PC because the bag had no room.
static EWRAM_DATA bool8 sItemWentToPC = FALSE;

// Sorting. Item ids are grouped by kind (balls, medicine, battle items, valuables, hold
// items and so on), so "by type" is id order. Ties keep their order.
static bool32 ComesBefore(const struct ItemSlot *a, const struct ItemSlot *b, u8 pocket, u8 order)
{
    s32 diff = 0;

    if (order == DITTO_SORT_NAME)
    {
        diff = StringCompare(GetItemName(a->itemId), GetItemName(b->itemId));
    }
    else if (order == DITTO_SORT_AMOUNT)
    {
        diff = (s32)(b->quantity ^ (u16)gSaveBlock2Ptr->encryptionKey)
             - (s32)(a->quantity ^ (u16)gSaveBlock2Ptr->encryptionKey);
    }
    if (diff == 0)
        diff = a->itemId - b->itemId;
    return diff < 0;
}

// pocket is a bag pocket index (ITEMS_POCKET and so on). Empty slots end up last.
void DittoSortBagPocket(u8 pocket, u8 order)
{
    struct BagPocket *bagPocket = &gBagPockets[pocket];
    struct ItemSlot *slots = bagPocket->itemSlots;
    u32 i, j, used = 0;

    for (i = 0; i < bagPocket->capacity; i++)
    {
        struct ItemSlot slot = slots[i];

        if (slot.itemId == ITEM_NONE)
            continue;
        for (j = used; j > 0 && ComesBefore(&slot, &slots[j - 1], pocket, order); j--)
            slots[j] = slots[j - 1];
        slots[j] = slot;
        used++;
    }
    ClearItemSlots(&slots[used], bagPocket->capacity - used);
}

// Key items and HMs never go to the PC: they could not be used from there. (Their pockets
// have a slot for every one the player can hold.) The Battle Pyramid has its own bag.
static bool32 CanGoToPC(u16 itemId)
{
    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE || FlagGet(FLAG_STORING_ITEMS_IN_PYRAMID_BAG) == TRUE)
        return FALSE;
    return GetItemPocket(itemId) != POCKET_NONE && GetItemPocket(itemId) != POCKET_KEY_ITEMS
        && !GetItemImportance(itemId) && !IS_HM_ITEM(itemId);
}

static bool32 PCHasSpace(u16 itemId, u16 count)
{
    u32 i, room = 0;

    for (i = 0; i < PC_ITEMS_COUNT; i++)
    {
        if (gSaveBlock1Ptr->pcItems[i].itemId == ITEM_NONE)
            return TRUE;
        if (gSaveBlock1Ptr->pcItems[i].itemId == itemId)
            room += MAX_PC_ITEM_CAPACITY - gSaveBlock1Ptr->pcItems[i].quantity;
    }
    return room >= count;
}

bool32 DittoCanTakeItem(u16 itemId, u16 count)
{
    return CheckBagHasSpace(itemId, count) || (CanGoToPC(itemId) && PCHasSpace(itemId, count));
}

// For items picked up, bought or given: the bag, or the PC if the bag has no room. FALSE
// only if neither has room. Not for moving an item the player already has.
bool32 DittoGiveItem(u16 itemId, u16 count)
{
    sItemWentToPC = FALSE;
    if (AddBagItem(itemId, count))
        return TRUE;
    if (CanGoToPC(itemId) && AddPCItem(itemId, count))
    {
        sItemWentToPC = TRUE;
        return TRUE;
    }
    return FALSE;
}

bool32 DittoItemWentToPC(void)
{
    return sItemWentToPC;
}

// For scripts (special and specialvar).
u16 DittoScriptItemWentToPC(void)
{
    return sItemWentToPC;
}
