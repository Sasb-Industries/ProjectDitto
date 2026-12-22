#include "global.h"
#include "ditto_clock.h"
#include "event_data.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "constants/ditto_clock.h"

// Project Ditto: Johto area 7 (Goldenrod Underground, Radio Tower).

// The haircut brothers (Crystal's HaircutOrGrooming, data/events/happiness_*.asm).
// VAR_0x8004: party slot chosen; VAR_0x8005: 0 the older brother, 1 the younger.
// Returns (VAR_RESULT) 2, 3 or 4 for a slightly, fairly or much happier POKéMON, or 0 for an EGG.
// STR_VAR_1 gets the nickname and VAR_0x8006 the species (for its cry).
void DittoHaircut(void)
{
    // Cumulative chances out of 100 (Crystal: older 30/50/20, younger 60/30/10).
    static const u8 sChances[2][2] = {{30, 80}, {61, 91}};
    // [brother][result][friendship below 100, below 200, otherwise]
    static const u8 sGain[2][3][3] =
    {
        {{1, 1, 1}, {3, 3, 1}, {5, 5, 2}},
        {{1, 1, 1}, {3, 3, 1}, {10, 10, 4}},
    };
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u32 brother = gSpecialVar_0x8005;
    u32 roll, level, friendship, tier;
    u8 value;

    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        gSpecialVar_Result = 0;
        return;
    }
    roll = Random() % 100;
    level = (roll < sChances[brother][0]) ? 0 : (roll < sChances[brother][1]) ? 1 : 2;
    friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    tier = (friendship < 100) ? 0 : (friendship < 200) ? 1 : 2;
    friendship += sGain[brother][level][tier];
    value = (friendship > MAX_FRIENDSHIP) ? MAX_FRIENDSHIP : friendship;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &value);
    GetMonNickname(mon, gStringVar1);
    gSpecialVar_0x8006 = GetMonData(mon, MON_DATA_SPECIES);
    gSpecialVar_Result = level + 2;
}

// The Radio Tower's Lucky Number Show (Crystal's PrintTodaysLuckyNumber and CheckForLuckyNumberWinners).
// Crystal draws one number a week; here it is derived from the week, so nothing is saved.
// The draw changes on Friday, when Crystal resets the show.
static u16 LuckyWeek(void)
{
    u32 weekday;

    RtcCalcLocalTime();
    weekday = GetDittoWeekdayValue();
    // Days since the last Friday back from today, then the week that Friday falls in.
    return (gLocalTime.days - ((weekday + 7 - WEEKDAY_FRIDAY) % 7) + 7) / 7;
}

static u16 LuckyNumber(u16 week)
{
    u32 x = (u32)week * 1103515245u + 12345u;

    return (x >> 8) & 0xFFFF;
}

static u32 MatchPlace(struct BoxPokemon *mon, u16 number)
{
    u32 id;

    if (!GetBoxMonData(mon, MON_DATA_SPECIES) || GetBoxMonData(mon, MON_DATA_IS_EGG))
        return 0;
    id = GetBoxMonData(mon, MON_DATA_OT_ID) & 0xFFFF;
    if (id == number)
        return 1;
    if (id % 1000 == number % 1000)
        return 2;
    if (id % 100 == number % 100)
        return 3;
    return 0;
}

// VAR_0x8004 = the week (+1) to store once a prize is taken; VAR_0x8006 = the number; STR_VAR_1 = the
// number with five digits; VAR_RESULT = the best prize place in the party and the boxes (1-3, 0 none).
void DittoLuckyNumber(void)
{
    u16 week = LuckyWeek();
    u16 number = LuckyNumber(week);
    u32 best = 0, place, i, j;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        place = MatchPlace(&gPlayerParty[i].box, number);
        if (place && (!best || place < best))
            best = place;
    }
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            place = MatchPlace(&gPokemonStoragePtr->boxes[i][j], number);
            if (place && (!best || place < best))
                best = place;
        }
    }
    ConvertIntToDecimalStringN(gStringVar1, number, STR_CONV_MODE_LEADING_ZEROS, 5);
    gSpecialVar_0x8004 = week + 1;
    gSpecialVar_0x8006 = number;
    gSpecialVar_Result = best;
}
