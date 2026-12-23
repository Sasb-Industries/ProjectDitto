-- Paying at Fuchsia's counter: ¥500, 30 SAFARI BALLS, 600 steps, then a catch with a SAFARI BALL.
test(function()
    ksafReady(1000)
    expect(ksafEnter("ksaf_pay"), "paid and walked into the Center (" .. where() .. ")")
    expect(at(C.MAP_SAFARI_ZONE_CENTER, 26, 30), "arrived at FireRed's spot (" .. where() .. ")")
    expect(ksafInGame() and ksafMoney() == 500 and ksafBalls() == 30, "game on: money " .. ksafMoney() .. ", balls " .. ksafBalls())
    expect(ksafSteps() == 600, "600 steps (" .. ksafSteps() .. ")")
    shot("ksaf_center")
    hold(KEY.START, 4); wait(60); shot("ksaf_startmenu")
    -- the Safari menu has no SAVE: nobody can save and continue inside
    local n = emu:read8(sym("sNumStartMenuActions"))
    local save = false
    for i = 0, n - 1 do if emu:read8(sym("sCurrentStartMenuActions") + i) == 5 then save = true end end
    expect(n == 7 and not save, "start menu: 7 Safari entries, no SAVE")
    hold(KEY.B, 4); wait(60)
    expect(ksafEncounter(), "a wild battle")
    shot("ksaf_menu")
    local species = emu:read16(ksafFoe())
    emu:write16(ksafFoe() + 0x28, 1); emu:write32(ksafFoe() + 0x4C, 7)
    ksafPick(1); wait(500); shot("ksaf_thrown")
    for _ = 1, 40 do
        if hascontrol() then break end
        hold(KEY.B, 4); wait(60)
    end
    expect(emu:read8(sym("gPlayerPartyCount")) == 2, "caught species " .. species)
    expect(ksafBalls() == 29 and ksafInGame(), "29 balls left, still playing (" .. ksafBalls() .. ")")
    expect(at(C.MAP_SAFARI_ZONE_CENTER), "back in the field")
    shot("ksaf_after_catch")
end)
