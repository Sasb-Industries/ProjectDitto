-- Helpers for the clock tests (tests/kclk_*.lua). The clock hooks pin the game clock
-- to "hours since Sunday 00:00" (0-167); see DITTO_TEST_SET_CLOCK in include/overworld.h.
-- (Mailbox command numbers are the enum's order: SET_CLOCK 10, ADVANCE_CLOCK 11, RUN_CLOCK_SCRIPT 12.)

-- Pins the clock to a weekday (0 = Sunday) and hour. kclkRelease() gives it back to the real clock.
function kclkSet(weekday, hour) cmd(10, weekday * 24 + hour) end
function kclkRelease() cmd(10, 0xFFFF) end
function kclkAdvance(hours) cmd(11, hours) end

-- Runs gettimeofday/getweekday/gethour in a script; returns period, weekday, hour.
function kclkRead()
    cmd(12)
    wait(20)
    return var(0x8004), var(0x8005), var(0x8006)
end
