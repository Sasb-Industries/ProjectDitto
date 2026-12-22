#ifndef GUARD_DITTO_BAG_H
#define GUARD_DITTO_BAG_H

// Project Ditto: sorting the bag. See src/ditto_bag.c.

enum
{
    DITTO_SORT_TYPE,
    DITTO_SORT_NAME,
    DITTO_SORT_AMOUNT,
};

void DittoSortBagPocket(u8 pocket, u8 order);

#endif // GUARD_DITTO_BAG_H
