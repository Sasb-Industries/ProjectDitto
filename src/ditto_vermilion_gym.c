#include "global.h"
#include "event_data.h"
#include "random.h"

// Project Ditto: Lt. Surge's trash-can switches in Vermilion Gym. The cans are a 5x3 grid
// numbered 1-15 left to right, top to bottom. The first switch is under a random can and the
// second under one of its neighbours (FireRed's SetVermilionTrashCans, same odds).
// Called from the gym's script with callnative; leaves the two can numbers in
// gSpecialVar_0x8004 and gSpecialVar_0x8005.
void SetVermilionTrashCans(void)
{
    static const s8 dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    u16 first = (Random() % 15) + 1;
    u16 neighbours[4];
    u8 count = 0, i;
    s8 col = (first - 1) % 5, row = (first - 1) / 5;

    for (i = 0; i < 4; i++)
    {
        s8 c = col + dirs[i][0], r = row + dirs[i][1];

        if (c >= 0 && c < 5 && r >= 0 && r < 3)
            neighbours[count++] = r * 5 + c + 1;
    }
    gSpecialVar_0x8004 = first;
    gSpecialVar_0x8005 = neighbours[Random() % count];
}
