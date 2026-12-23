-- Saying NO at the counter: stepped back, nothing charged; an old-style arrival from inside asks nothing.
test(function()
    ksafReady(1000)
    walk(KEY.UP, 1); wait(120)
    for _ = 1, 3 do hold(KEY.A, 4); wait(90) end
    shot("ksaf_decline_box")
    hold(KEY.B, 4); wait(90)
    dismiss(100)
    expect(hascontrol() and at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4), "stepped back (" .. where() .. ")")
    expect(ksafMoney() == 1000 and not ksafInGame(), "nothing charged")
    -- a save from before the game existed: standing inside, no game. Walking out asks nothing.
    warp(C.MAP_SAFARI_ZONE_CENTER, 26, 29)
    walk(KEY.DOWN, 1)
    if at(C.MAP_SAFARI_ZONE_CENTER) then pushwarp(KEY.DOWN) end
    wait(100)
    expect(at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE), "out of the zone (" .. where() .. ")")
    local n = walk(KEY.DOWN, 4)
    expect(n >= 3 and hascontrol() and ksafMoney() == 1000, "walked out past the counter, no question (" .. where() .. ")")
end)
