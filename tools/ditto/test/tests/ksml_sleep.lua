-- Sleeping in the Littleroot bed: the hours it works, the day change exactly once, berries,
-- weekday, healing, a second try at 8:00, 23:59, 02:00 and a Saturday to Sunday night.
test(function()
    newgame()
    setvar(C.VAR_LITTLEROOT_INTRO_STATE, 7)
    givemon(C.SPECIES_TORCHIC, 10)
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 2, 5)
    face(KEY.LEFT)

    -- Before the wall clock is set the bed does nothing.
    expect(ksmlBedLine() == 0, "before the clock is set nothing happens")

    ksmlStartClock(10, 17, 59)
    expect(ksmlBedLine("ksml_sleep_early") > 0, "at 17:59 it says something")
    local p, _, h = kclkRead()
    expect(h == 17 and var(C.VAR_DAYS) == 10, "and the clock did not move (" .. h .. ")")

    -- 18:00: sleep. Saturday night.
    ksmlClock(10, 18, 0)
    ksmlWeekday(6)
    setflag(C.FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY)
    cmd(16, 0, 10)
    ksmlSleep("ksml_sleep_saturday")
    local _, wd, hr = kclkRead()
    expect(hr == 8, "woke at 8 (" .. hr .. ")")
    expect(wd == 0, "Saturday became Sunday (" .. wd .. ")")
    expect(var(C.VAR_DAYS) == 11, "one day passed (" .. var(C.VAR_DAYS) .. ")")
    expect(not flag(C.FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY), "daily flags were cleared")
    local bd, bh = ksmlBerryTime()
    expect(bd == 11 and bh == 8, "berry time caught up (" .. bd .. " " .. bh .. ")")

    -- A second try at 8:00: too early, and nothing runs again.
    setflag(C.FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY)
    expect(ksmlBedLine("ksml_sleep_again") > 0, "at 8:00 the bed refuses")
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 4, 4)
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 2, 5)
    face(KEY.LEFT)
    expect(flag(C.FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY), "the day change ran only once")
    expect(var(C.VAR_DAYS) == 11, "still the same day")

    -- 23:59 on the same day -> 8:00 the next.
    ksmlClock(11, 23, 59)
    local _, wd0 = kclkRead()
    ksmlSleep()
    local _, wd1, h1 = kclkRead()
    expect(h1 == 8 and var(C.VAR_DAYS) == 12 and wd1 == (wd0 + 1) % 7,
           "23:59 -> 8:00 next day (" .. h1 .. " " .. var(C.VAR_DAYS) .. " " .. wd0 .. ">" .. wd1 .. ")")

    -- 02:00: the same day, no second day change.
    ksmlClock(13, 2, 0)
    wait(30)
    local _, wd2 = kclkRead()
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 4, 4) -- the midnight day change happens on the way
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 2, 5)
    face(KEY.LEFT)
    expect(var(C.VAR_DAYS) == 13, "day 13 processed (" .. var(C.VAR_DAYS) .. ")")
    setflag(C.FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY)
    ksmlSleep("ksml_sleep_0200")
    local _, wd3, h3 = kclkRead()
    expect(h3 == 8 and var(C.VAR_DAYS) == 13 and wd3 == wd2,
           "02:00 -> 8:00 the same day (" .. h3 .. " " .. var(C.VAR_DAYS) .. " " .. wd2 .. ">" .. wd3 .. ")")
    expect(flag(C.FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY), "no second day change after 02:00")
end)
