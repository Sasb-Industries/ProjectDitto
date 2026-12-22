-- The slept-to morning survives a real save, reset and CONTINUE: hour, weekday and day count.
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end
local function fn(name) return sym(name) & ~1 end

test(function()
    newgame()
    setvar(C.VAR_LITTLEROOT_INTRO_STATE, 7)
    givemon(C.SPECIES_TORCHIC, 10)
    warp(C.MAP_PLAYERS_HOUSE_2F, 1, 4); face(KEY.LEFT)
    ksmlStartClock(10, 23, 0)
    ksmlWeekday(2)
    ksmlSleep("ksml_sleepsave")
    wait(200); shot("ksml_sleepsave_room")
    local _, wd, h = kclkRead()
    expect(h == 8 and wd == 3 and var(C.VAR_DAYS) == 11, "Tuesday night -> Wednesday 8:00 (" .. h .. " " .. wd .. ")")

    hold(KEY.START, 4); wait(40)
    press(KEY.DOWN, 2)
    hold(KEY.A, 4); wait(240)
    hold(KEY.A, 4)
    wait(300)
    shot("ksml_sleepsave_saved")
    dismiss()
    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset()
    wait(60)
    for _ = 1, 40 do
        if cb2() == fn("CB2_MainMenu") then break end
        hold(KEY.START, 4); wait(40)
    end
    wait(90)
    hold(KEY.A, 4)
    wait(400)
    dismiss()
    expect(at(C.MAP_PLAYERS_HOUSE_2F, 1, 4), "continued in the bedroom (" .. where() .. ")")
    local _, wd2, h2 = kclkRead()
    expect(h2 == 8 and wd2 == 3 and var(C.VAR_DAYS) == 11, "still Wednesday 8:00 (" .. h2 .. " " .. wd2 .. " " .. var(C.VAR_DAYS) .. ")")
end)
