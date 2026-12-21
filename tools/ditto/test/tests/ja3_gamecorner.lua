-- Goldenrod Game Corner: the coin vendor sells coins (needs a COIN CASE), a slot machine starts Emerald's
-- slot screen, the TM vendor sells TM25 for 5500 coins, the Pokémon vendor gives a level-59 Abra for 100.
test(function()
    ja3Ready()
    giveitem(C.ITEM_COIN_CASE)
    ka4SetMoney(20000)
    warp(C.MAP_GOLDENROD_GAME_CORNER, 4, 5); wait(30)
    expect(go(3, 4), "to the coin vendor's counter (" .. where() .. ")")
    face(KEY.UP); interact()
    expect(ka4Pick(0), "the vendor offers coins")
    shot("ja3_gc_vendor")
    advance()
    expect(ka4Coins() == 50 and ktrMoney() == 19000, "bought 50 coins for 1000 (coins " .. ka4Coins() .. ", money " .. ktrMoney() .. ")")
    -- the TM vendor
    ka4SetCoins(6000)
    expect(go(16, 4), "to the TM vendor's counter (" .. where() .. ")")
    face(KEY.UP); interact(); wait(60)
    shot("ja3_gc_tm")
    for _ = 1, 14 do hold(KEY.A, 4); wait(90) end
    advance(80)
    expect(hmcount(C.ITEM_TM25) == 1 and ka4Coins() == 500, "TM25 for 5500 coins (coins " .. ka4Coins() .. ")")
    -- the Pokémon vendor
    ka4SetCoins(150)
    warp(C.MAP_GOLDENROD_GAME_CORNER, 18, 5); wait(30); expect(go(18, 4), "to the prize-Pokémon vendor (" .. where() .. ")")
    face(KEY.UP); interact(); wait(60)
    shot("ja3_gc_mon")
    for _ = 1, 14 do hold(KEY.A, 4); wait(90) end
    advance(60)
    expect(ka4Coins() == 50 and ka1PartyCount() >= 3, "Abra for 100 coins (coins " .. ka4Coins() .. ", party " .. ka1PartyCount() .. ")")
    -- the slot machine
    expect(go(5, 8), "to a slot machine (" .. where() .. ")")
    face(KEY.RIGHT); interact(); wait(120)
    shot("ja3_gc_slots")
    expect(not hascontrol(), "the slot machine screen is up")
end)
