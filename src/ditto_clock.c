#include "global.h"
#include "ditto_clock.h"
#include "day_night.h"
#include "rtc.h"
#include "clock.h"
#include "script.h"
#include "event_data.h"
#include "constants/ditto_clock.h"
#include "constants/vars.h"

// Project Ditto: hour and weekday of the game clock, for scripts and wild tables.
//
// The clock is the cartridge's real-time clock shifted by the player's local
// time offset (set once on the wall clock in the player's room), the same as
// RtcCalcLocalTime uses. Nothing here is saved.
//
// Weekday: the local clock reads the RTC minus an offset, so the calendar date
// the local clock is "in" is the RTC's date, less one day when the RTC's time of
// day is earlier than the offset's time-of-day part (the local time has not yet
// caught up past midnight). The weekday is then taken from Jan 1 2000, a
// Saturday, which is day count 1 in ConvertDateToDayCount. No save data. Valid
// through 2099 (the RTC's two-digit year). With a failed RTC the dummy date
// (Sat 1 Jan 2000, noon-ish by GetTimeOfDay's rule) is used.

_Static_assert(TIME_MORNING == TIME_OF_DAY_MORNING && TIME_DAY == TIME_OF_DAY_DAY && TIME_NIGHT == TIME_OF_DAY_NIGHT,
               "constants/ditto_clock.h must match day_night.h");

#ifdef DITTO_TEST_HOOKS
EWRAM_DATA bool8 gDittoClockForced = FALSE; // EWRAM is zeroed, so no initialiser
EWRAM_DATA u16 gDittoForcedClockHours = 0;
#endif

s32 GetDittoHourValue(void)
{
#ifdef DITTO_TEST_HOOKS
    if (gDittoClockForced)
        return gDittoForcedClockHours % 24;
#endif
    if (RtcGetErrorStatus() & RTC_ERR_FLAG_MASK)
        return 12;
    RtcCalcLocalTime();
    return gLocalTime.hours;
}

u8 GetDittoWeekdayValue(void)
{
    struct SiiRtcInfo rtc;
    u32 dayCount;
    s32 rtcSeconds, offsetSeconds;

#ifdef DITTO_TEST_HOOKS
    if (gDittoClockForced)
        return (gDittoForcedClockHours / 24) % 7;
#endif
    RtcGetInfo(&rtc);
    dayCount = RtcGetDayCount(&rtc);
    rtcSeconds = (ConvertBcdToBinary(rtc.hour) * 60 + ConvertBcdToBinary(rtc.minute)) * 60 + ConvertBcdToBinary(rtc.second);
    offsetSeconds = (gSaveBlock2Ptr->localTimeOffset.hours * 60 + gSaveBlock2Ptr->localTimeOffset.minutes) * 60
                  + gSaveBlock2Ptr->localTimeOffset.seconds;
    if (rtcSeconds < offsetSeconds)
        dayCount--;
    // Sleeping moves the local clock on without the calendar, so it keeps count here.
    return (dayCount + VarGet(VAR_DITTO_SLEPT_DAYS) + 5) % 7; // day count 1 (2000-01-01) was a Saturday = 6
}

// A bed can be used from SLEEP_FROM_HOUR until the night ends (4:00, as TIME_NIGHT does).
#define SLEEP_FROM_HOUR 18
#define SLEEP_UNTIL_HOUR 4
#define WAKE_HOUR 8

void DittoCanSleep(void)
{
    s32 hour = GetDittoHourValue();

    gSpecialVar_Result = FlagGet(FLAG_SYS_CLOCK_SET)
                      && !(RtcGetErrorStatus() & RTC_ERR_FLAG_MASK)
                      && (hour >= SLEEP_FROM_HOUR || hour < SLEEP_UNTIL_HOUR);
}

// Moves the local clock forward to 8:00 the next morning (the same day, if it is already past
// midnight). The day change, berries and so on then run through DoTimeBasedEvents as usual:
// once, because the local day count only ever goes up.
void DittoSleep(void)
{
    s32 days, oldOffsetDays, slept;

    DoTimeBasedEvents(); // finish today first
    RtcCalcLocalTime();
    days = gLocalTime.days;
    if (gLocalTime.hours >= SLEEP_FROM_HOUR)
        days++;
    oldOffsetDays = gSaveBlock2Ptr->localTimeOffset.days;
    RtcCalcLocalTimeOffset(days, WAKE_HOUR, 0, 0);
    slept = (VarGet(VAR_DITTO_SLEPT_DAYS) + oldOffsetDays - gSaveBlock2Ptr->localTimeOffset.days) % 7;
    if (slept < 0)
        slept += 7;
    VarSet(VAR_DITTO_SLEPT_DAYS, slept);
    DoTimeBasedEvents();
    DayNight_ReloadBehindBlackScreen();
}

void GetDittoTimeOfDay(void)
{
    gSpecialVar_Result = GetTimeOfDay();
}

void GetDittoWeekday(void)
{
    gSpecialVar_Result = GetDittoWeekdayValue();
}

void GetDittoHour(void)
{
    gSpecialVar_Result = GetDittoHourValue();
}
