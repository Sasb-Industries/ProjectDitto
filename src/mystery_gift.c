#include "global.h"
#include "mystery_gift.h"
#include "constants/mystery_gift.h"

// Project Ditto: Mystery Gift, Wonder Cards, Wonder News, Mystery Events and
// the e-Reader were cut, with their save data, to free save space. These two
// specials are still listed in data/specials.inc and always report "no gift".

bool32 ValidateSavedWonderCard(void)
{
    return FALSE;
}

u16 WonderNews_GetRewardInfo(void)
{
    return NEWS_REWARD_NONE;
}
