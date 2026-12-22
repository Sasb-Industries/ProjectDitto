-- A player's first minutes on the release ROM, then a save, a soft reset, a continue and midnight.
test(function()
    wait(30)
    expect(emu:read32(SYM.gFlashMemoryPresent) == 1, "the flash chip is identified")
    expect(emu:read16(SYM.sErrorStatus) & 0x0FF0 == 0, "the clock chip answers (status " .. emu:read16(SYM.sErrorStatus) .. ")")
    -- title, new game, Birch's speech, naming
    expect(mash(function() return cbis("CB2_NamingScreen") end, 400), "reached the naming screen")
    wait(90); press(KEY.A, 1, 30); hold(KEY.START, 4); wait(30); hold(KEY.A, 4); wait(200)
    -- the truck
    expect(mash(free, 200), "standing in the truck")
    expect(map() == C.MAP_INSIDE_OF_TRUCK, "in the truck (" .. where() .. ")"); shot("02_truck")
    walk(KEY.RIGHT, 3); wait(60); settle()
    expect(map() == C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, "in the house (" .. where() .. ")")
    -- upstairs: the wall clock
    goTo(8, 3); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F)
    goTo(5, 2); face(KEY.UP); talk()
    hold(KEY.A, 4); wait(150); hold(KEY.A, 4); wait(60); hold(KEY.A, 4); wait(150); shot("03_clock")
    hold(KEY.UP, 4); wait(20); hold(KEY.A, 4); wait(250); settle(300)
    expect(rflag(C.FLAG_SET_WALL_CLOCK) and rflag(C.FLAG_SYS_CLOCK_SET), "the clock is set")
    goTo(7, 2); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 600)
    -- next door, the rival
    goTo(8, 7); enter(KEY.DOWN, C.MAP_LITTLEROOT_TOWN)
    goTo(14, 9); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, 600)
    goTo(2, 3); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F)
    goTo(5, 5); face(KEY.UP); shot("04_ball"); talk(); settle(900)
    goTo(1, 2); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F)
    goTo(2, 7); enter(KEY.DOWN, C.MAP_LITTLEROOT_TOWN)
    -- the ROUTE TESTER is not in a player's build
    goTo(10, 16); shot("05_no_tester")
    local tester = false
    for i = 0, 15 do
        local o = SYM.gObjectEvents + i * 0x24
        if emu:read8(o) & 1 == 1 and emu:read16(o + 0x10) - 7 == 10 and emu:read16(o + 0x12) - 7 == 17 then tester = true end
    end
    expect(not tester, "nobody stands where the ROUTE TESTER was")
    face(KEY.DOWN)
    goTo(10, 17); expect(true, "the player can walk over that tile")
    -- Route 101: Birch is chased; the first battle
    go(11, 1) -- the trigger below the exit speaks first
    for _ = 1, 12 do
        if map() == C.MAP_ROUTE101 then break end
        settle(); step(KEY.UP)
    end
    expect(mash(function() return free() and map() == C.MAP_ROUTE101 end, 500), "on Route 101 (" .. where() .. ")")
    wait(60)
    goTo(7, 15); face(KEY.UP); talk(); wait(120)
    hold(KEY.LEFT, 4); wait(20); hold(KEY.RIGHT, 4); wait(20); shot("06_choose")
    expect(mash(function() return cbis("BattleMainCB2") end, 300), "the first battle started")
    wait(400); shot("07_battle")
    expect(mash(function() return free() and map() == C.MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB end, 1500), "won, and taken to the lab (" .. where() .. ")")
    -- the nickname question answers itself with A; keep the default name if it opened
    expect(emu:read8(SYM.gPlayerPartyCount) == 1, "one Pokemon in the party")
    shot("08_lab")
    -- out, and save from the START menu (POKeMON, BAG, name, SAVE)
    goTo(6, 12); enter(KEY.DOWN, C.MAP_LITTLEROOT_TOWN)
    local sx, sy = pos()
    press(KEY.START, 1, 40); press(KEY.DOWN, 3, 15); shot("09_start_menu")
    press(KEY.A, 1, 90); press(KEY.A, 1, 90); shot("10_saving"); wait(400)
    mash(free, 40, KEY.B); expect(free(), "saved")
    local s = savedSectors()
    expect(#s >= 15 and s[#s] >= 16, "a whole save is on the chip, into its second half (" .. #s .. " sectors, last " .. tostring(s[#s]) .. ")")
    softReset()
    expect(not free(), "soft reset left the field")
    continueGame()
    local x, y = pos()
    expect(map() == C.MAP_LITTLEROOT_TOWN and x == sx and y == sy, "continued where it saved (" .. where() .. ")")
    expect(battleSaveFile() == 1, "the save loads clean (status " .. battleSaveFile() .. ")")
    expect(emu:read8(SYM.gPlayerPartyCount) == 1 and rflag(C.FLAG_SET_WALL_CLOCK), "party and flags kept")
    shot("11_continued")
    -- Midnight on the real clock. Move the local clock to 23:59:30 (the offset the wall clock
    -- writes), mark a daily flag, and wait for the host's time to carry it over.
    local lt = SYM.gLocalTime
    local function s8(a) local v = emu:read8(a); return v >= 128 and v - 256 or v end
    local function read(t)
        local d = emu:read16(t); if d >= 0x8000 then d = d - 0x10000 end
        return d * 86400 + s8(t + 2) * 3600 + s8(t + 3) * 60 + s8(t + 4)
    end
    wait(120)
    local off = sb2() + OFF.SaveBlock2_localTimeOffset
    local tod = emu:read8(lt + 2) * 3600 + emu:read8(lt + 3) * 60 + emu:read8(lt + 4)
    local new = read(off) - ((23 * 3600 + 59 * 60 + 30) - tod)
    local d = new // 86400; local r = new - d * 86400
    emu:write16(off, d & 0xFFFF); emu:write8(off + 2, r // 3600); emu:write8(off + 3, r % 3600 // 60); emu:write8(off + 4, r % 60)
    -- cross a map boundary so the game takes the new time of day before midnight
    goTo(14, 9); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F)
    goTo(2, 7); enter(KEY.DOWN, C.MAP_LITTLEROOT_TOWN)
    local daysBefore = rvar(C.VAR_DAYS)
    wflag(C.FLAG_DAILY_PICKED_LOTO_TICKET)
    log("days " .. daysBefore .. ", local " .. emu:read8(lt + 2) .. ":" .. emu:read8(lt + 3))
    local t0 = os.time()
    while os.time() - t0 < 45 do wait(60) end
    expect(rvar(C.VAR_DAYS) == daysBefore or not rflag(C.FLAG_DAILY_PICKED_LOTO_TICKET), "no half-done day change")
    goTo(14, 9); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F)
    goTo(2, 7); enter(KEY.DOWN, C.MAP_LITTLEROOT_TOWN)
    log("days " .. rvar(C.VAR_DAYS) .. ", local " .. emu:read8(lt + 2) .. ":" .. emu:read8(lt + 3))
    expect(rvar(C.VAR_DAYS) == daysBefore + 1, "the day count moved on at midnight")
    expect(not rflag(C.FLAG_DAILY_PICKED_LOTO_TICKET), "the daily flags were cleared")
    shot("12_after_midnight")
end)
