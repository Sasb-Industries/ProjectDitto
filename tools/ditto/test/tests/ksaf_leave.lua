-- Leaving early: by the door (NO goes back in, YES ends it) and by RETIRE.
test(function()
    ksafReady(1500)
    expect(ksafEnter(), "entered")
    expect(pushwarp(KEY.DOWN) and at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE), "out by the south door")
    wait(200); shot("ksaf_early_ask")
    -- the box is open: B answers NO
    hold(KEY.B, 4)
    for _ = 1, 20 do
        if at(C.MAP_SAFARI_ZONE_CENTER) then break end
        wait(60); hold(KEY.A, 4)
    end
    wait(150)
    expect(at(C.MAP_SAFARI_ZONE_CENTER) and ksafInGame() and ksafBalls() == 30, "NO: back inside, game on (" .. where() .. ")")
    shot("ksaf_early_back")
    if not at(C.MAP_SAFARI_ZONE_CENTER, 26, 30) then go(26, 30) end
    expect(pushwarp(KEY.DOWN) and at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE), "out again")
    expect(ksafFinishAtEntrance("ksaf_early_leave"), "YES: left (" .. where() .. ")")
    expect(at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4) and not ksafInGame() and ksafBalls() == 0, "balls returned (" .. where() .. ")")
    -- RETIRE from the start menu
    expect(ksafEnter(), "a new game")
    expect(ksafMoney() == 500, "paid again")
    emu:write8(sym("sStartMenuCursorPos"), 0)
    hold(KEY.START, 4); wait(60); hold(KEY.A, 4); wait(150); shot("ksaf_retire_ask")
    for _ = 1, 4 do
        if at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE) then break end
        hold(KEY.A, 4); wait(100)
    end
    expect(ksafFinishAtEntrance("ksaf_retire"), "retired to the entrance (" .. where() .. ")")
    expect(not ksafInGame() and ksafBalls() == 0, "game over")
end)
