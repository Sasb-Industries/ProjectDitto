#ifndef GUARD_DITTO_BAG_H
#define GUARD_DITTO_BAG_H

// Project Ditto: sorting the bag, and overflow to the item PC. See src/ditto_bag.c.

enum
{
    DITTO_SORT_TYPE,
    DITTO_SORT_NAME,
    DITTO_SORT_AMOUNT,
};

void DittoSortBagPocket(u8 pocket, u8 order);

bool32 DittoCanTakeItem(u16 itemId, u16 count);
bool32 DittoGiveItem(u16 itemId, u16 count);
bool32 DittoItemWentToPC(void);

#endif // GUARD_DITTO_BAG_H
