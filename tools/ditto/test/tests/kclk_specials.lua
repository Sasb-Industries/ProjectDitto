-- The clock specials return the period, weekday and hour of the pinned clock,
-- including the 4:00, 10:00 and 18:00 boundaries and the day rolling over.
test(function()
    newgame()
    local MORNING, DAY, NIGHT = 0, 1, 2
    local cases = {
        {0, 0, NIGHT}, {1, 3, NIGHT}, {2, 3, NIGHT}, {3, 4, MORNING}, {4, 9, MORNING},
        {5, 10, DAY}, {6, 17, DAY}, {0, 18, NIGHT}, {3, 23, NIGHT}, {6, 12, DAY},
    }
    for _, c in ipairs(cases) do
        local wd, h, want = c[1], c[2], c[3]
        kclkSet(wd, h)
        local p, w, hh = kclkRead()
        expect(p == want and w == wd and hh == h,
            string.format("weekday %d hour %d -> period %d weekday %d hour %d (want period %d)", wd, h, p, w, hh, want))
    end
    -- Rolls over midnight: Saturday 23:00 + 1 hour is Sunday 0:00; and Monday 23:00 + 1 is Tuesday.
    kclkSet(6, 23); kclkAdvance(1)
    local p, w, h = kclkRead()
    expect(w == 0 and h == 0 and p == NIGHT, "Saturday 23:00 + 1 hour is Sunday 0:00")
    kclkSet(1, 23); kclkAdvance(1)
    p, w, h = kclkRead()
    expect(w == 2 and h == 0, "Monday 23:00 + 1 hour is Tuesday 0:00")
    kclkAdvance(24 * 7 + 5)
    p, w, h = kclkRead()
    expect(w == 2 and h == 5 and p == MORNING, "a week and five hours later is Tuesday 5:00")
    kclkRelease()
end)
