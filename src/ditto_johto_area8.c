// Project Ditto: small specials for Johto area 8 (Blackthorn).
#include "global.h"
#include "event_data.h"
#include "pokemon.h"

// Emy only takes a female DRAGONAIR (Crystal's TRADE_GENDER_FEMALE). The chosen slot is VAR_0x8005.
u16 DittoIsChosenMonFemale(void)
{
    return GetMonGender(&gPlayerParty[gSpecialVar_0x8005]) == MON_FEMALE;
}
