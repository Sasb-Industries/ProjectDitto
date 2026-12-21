#ifndef GUARD_DITTO_CLOCK_H
#define GUARD_DITTO_CLOCK_H

// Project Ditto: the game clock as scripts and wild tables see it. See src/ditto_clock.c.

s32 GetDittoHourValue(void);     // 0-23
u8 GetDittoWeekdayValue(void);   // 0 = Sunday ... 6 = Saturday

// Script specials: the result goes to VAR_RESULT.
void GetDittoTimeOfDay(void);    // TIME_MORNING / TIME_DAY / TIME_NIGHT
void GetDittoWeekday(void);      // WEEKDAY_*
void GetDittoHour(void);         // 0-23

#ifdef DITTO_TEST_HOOKS
// Tests pin the clock: hours since Sunday 00:00 (0-167), when gDittoClockForced is set.
extern bool8 gDittoClockForced;
extern u16 gDittoForcedClockHours;
#endif

#endif // GUARD_DITTO_CLOCK_H
