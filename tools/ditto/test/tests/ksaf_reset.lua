-- TELEPORT and a blackout end the game without leaving balls or a step count behind.
test(function()
    ksafReady(2000)
    setflag(C.FLAG_BADGE06_GET)
    expect(ksafEnter(), "entered")
    emu:write8(sym("sStartMenuCursorPos"), 0)
    hold(KEY.START, 4); wait(60); press(KEY.DOWN, 2, 12); hold(KEY.A, 4); wait(120)
    hold(KEY.A, 4); wait(60); press(KEY.DOWN, 1, 12); shot("ksaf_teleport_menu"); hold(KEY.A, 4); wait(60)
    for _ = 1, 20 do
        wait(60)
        if not at(C.MAP_SAFARI_ZONE_CENTER) and hascontrol() then break end
        hold(KEY.A, 4)
    end
    expect(not at(C.MAP_SAFARI_ZONE_CENTER) and not ksafInGame(), "teleported out, game over (" .. where() .. ")")
    shot("ksaf_teleported")
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4)
    expect(ksafEnter() and ksafBalls() == 30 and ksafSteps() == 600, "a clean new game")
    -- poisoned on the last HP: the field blackout
    emu:write32(sym("gPlayerParty") + 0x50, 8); emu:write16(sym("gPlayerParty") + 0x56, 1)
    repel()
    for i = 1, 12 do
        if not at(C.MAP_SAFARI_ZONE_CENTER) then break end
        walk(i % 2 == 1 and KEY.UP or KEY.DOWN, 1)
        for _ = 1, 8 do
            if hascontrol() then break end
            wait(90); hold(KEY.A, 4)
        end
    end
    for _ = 1, 30 do
        if not at(C.MAP_SAFARI_ZONE_CENTER) and hascontrol() then break end
        wait(60); hold(KEY.A, 4)
    end
    shot("ksaf_blackout")
    expect(not at(C.MAP_SAFARI_ZONE_CENTER) and not ksafInGame(), "blacked out, game over (" .. where() .. ")")
end)
