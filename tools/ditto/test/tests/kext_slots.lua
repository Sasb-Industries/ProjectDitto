-- Celadon Game Corner slot machine: no COIN CASE refuses; NO declines; YES opens Emerald's
-- slot screen, a spin is played and left, and the coins have changed.
test(function()
    kextStart()
    warp(C.MAP_CELADON_CITY_GAME_CORNER, 1, 9)
    wait(20)
    face(KEY.LEFT); interact(); wait(30)
    expect(kextText():find("COIN CASE", 1, true) ~= nil, "no case refused: " .. kextText())
    dismiss()
    giveitem(C.ITEM_COIN_CASE)
    ka4SetCoins(100)
    face(KEY.LEFT); interact(); wait(60)
    shot("kext_slots_1_ask")
    expect(kextText():find("slot machine", 1, true) ~= nil, "asks: " .. kextText())
    dismiss()
    expect(hascontrol() and ka4Coins() == 100, "B declines")
    face(KEY.LEFT); interact(); wait(60)
    hold(KEY.A, 4); wait(150)
    shot("kext_slots_2_machine")
    expect(not hascontrol(), "slot screen up")
    -- The coin count in the save is written when the player quits, so spin three rounds first.
    for spin = 1, 3 do
        hold(256, 4); wait(60)          -- R: bet the maximum
        for _ = 1, 3 do hold(KEY.A, 4); wait(40) end
        for _ = 1, 20 do hold(KEY.A, 4); wait(20) end -- stop reels, clear any payout
        wait(120)
    end
    shot("kext_slots_3_spun")
    hold(KEY.B, 4); wait(90)
    shot("kext_slots_4_quit")
    hold(KEY.A, 4); wait(200)
    for _ = 1, 10 do if hascontrol() then break end hold(KEY.A, 4); wait(30) end
    shot("kext_slots_5_left")
    expect(ka4Coins() ~= 100, "coins changed by the play: " .. ka4Coins())
    expect(hascontrol() and at(C.MAP_CELADON_CITY_GAME_CORNER, 1, 9), "left the machine at the same spot " .. where())
end)
