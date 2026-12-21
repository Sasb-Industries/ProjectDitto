#ifndef GUARD_CONSTANTS_DITTO_CLOCK_H
#define GUARD_CONSTANTS_DITTO_CLOCK_H

// Project Ditto: time of day and day of the week, readable by scripts
// (gettimeofday, getweekday, gethour; see src/ditto_clock.c).
// Periods follow Pokémon Crystal: morning 4:00-9:59, day 10:00-17:59, night 18:00-3:59.
// These must equal TIME_OF_DAY_* in include/day_night.h (ditto_clock.c asserts it).
#define TIME_MORNING 0
#define TIME_DAY     1
#define TIME_NIGHT   2

#define WEEKDAY_SUNDAY    0
#define WEEKDAY_MONDAY    1
#define WEEKDAY_TUESDAY   2
#define WEEKDAY_WEDNESDAY 3
#define WEEKDAY_THURSDAY  4
#define WEEKDAY_FRIDAY    5
#define WEEKDAY_SATURDAY  6

#endif // GUARD_CONSTANTS_DITTO_CLOCK_H
