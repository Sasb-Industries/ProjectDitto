// Project Ditto: sorting the bag (docs/ditto/design.md, "Quality of life").
#include "global.h"
#include "ditto_bag.h"
#include "item.h"
#include "constants/items.h"
#include "string_util.h"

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
