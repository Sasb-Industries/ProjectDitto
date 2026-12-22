-- Celadon Game Corner: the clerk sells COINS, a gambler gives some, the Rocket by the
-- poster battles, the poster's switch opens the stairs to the hideout (they stay open);
-- the prize room trades COINS for a POKeMON (Lv 40) and a TM.
test(function()
    newgame()
    ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    giveitem(C.ITEM_COIN_CASE)
    ka4SetMoney(20000)
    warp(C.MAP_CELADON_CITY_GAME_CORNER, 10, 12)
    expect(ka4Metatile(16, 2) == 0x292, "the stairs are hidden at first (" .. tostring(ka4Metatile(16, 2)) .. ")")
    expect(go(15, 2), "walked onto the floor where the stairs will be (" .. where() .. ")")
    step(KEY.RIGHT)
    wait(60)
    expect(at(C.MAP_CELADON_CITY_GAME_CORNER), "no way down to the hideout yet (" .. where() .. ")")

    -- coins from the clerk
    expect(go(6, 4), "walked to the coin clerk's counter (" .. where() .. ")")
    face(KEY.UP)
    interact()
    expect(ka4Pick(0), "the clerk offers COINS")
    shot("ka4_coin_clerk")
    advance()
    expect(ka4Coins() == 50 and ktrMoney() == 19000, "bought 50 COINS for 1000 (coins " .. ka4Coins() .. ", money " .. ktrMoney() .. ")")

    -- the gambler's gift
    expect(talkto(4, 7), "reached the fisher (" .. where() .. ")")
    advance()
    expect(ka4Coins() == 60 and flag(C.FLAG_KANTO_GOT_10_COINS_FROM_GAMBLER), "the fisher gave 10 COINS (" .. ka4Coins() .. ")")
    talkto(4, 7); advance()
    expect(ka4Coins() == 60, "only once")

    -- the Rocket by the poster
    expect(go(11, 3), "walked to below the Rocket (" .. where() .. ")")
    face(KEY.UP)
    interact()
    expect(ka4Fight(), "beat the Rocket (" .. where() .. ")")
    wait(60)
    expect(flag(C.FLAG_KANTO_HIDE_GAME_CORNER_ROCKET), "the Rocket left for good")

    -- the poster
    expect(go(11, 2), "walked to the poster (" .. where() .. ")")
    face(KEY.UP)
    interact()
    dismiss()
    wait(30)
    shot("ka4_poster_open")
    expect(flag(C.FLAG_KANTO_OPENED_ROCKET_HIDEOUT), "the poster's switch opens the hideout")
    expect(ka4Metatile(16, 2) == 0x29E, "the stairs appear (" .. tostring(ka4Metatile(16, 2)) .. ")")
    warp(C.MAP_CELADON_CITY_GAME_CORNER, 10, 12)
    expect(ka4Metatile(16, 2) == 0x29E, "the stairs stay open on a later visit")
    expect(go(14, 2), "walked to beside the stairs (" .. where() .. ")")
    pushwarp(KEY.RIGHT)
    expect(at(C.MAP_ROCKET_HIDEOUT_B1F), "went down to the hideout (" .. where() .. ")")

    -- prize room: a POKeMON
    ka4SetCoins(500)
    warp(C.MAP_CELADON_CITY_GAME_CORNER_PRIZE_ROOM, 4, 7)
    expect(go(4, 4), "walked to the POKeMON prize counter (" .. where() .. ")")
    face(KEY.UP)
    interact()
    expect(ka4Pick(1), "picked CLEFAIRY")
    expect(untilmenu(), "asked to confirm")
    hold(KEY.A, 4); wait(30)
    shot("ka4_prize_mon")
    dismiss() -- NO to the nickname
    local sp, lvl = ka4PartyMon(2)
    expect(sp == C.SPECIES_CLEFAIRY and lvl == 40, "CLEFAIRY Lv 40 joined (" .. tostring(sp) .. " Lv " .. tostring(lvl) .. ")")
    expect(ka4Coins() == 0, "it cost 500 COINS (" .. ka4Coins() .. ")")

    -- prize room: a TM, then one too dear
    ka4SetCoins(4000)
    expect(go(6, 4), "walked to the TM prize counter (" .. where() .. ")")
    face(KEY.UP)
    interact()
    expect(ka4Pick(0), "picked TM13")
    untilmenu(); hold(KEY.A, 4); wait(30)
    advance()
    expect(ka4Count(C.ITEM_TM13) == 1 and ka4Coins() == 0, "TM13 for 4000 COINS (" .. ka4Coins() .. ")")
    interact()
    ka4Pick(0)
    untilmenu(); hold(KEY.A, 4); wait(30)
    dismiss()
    expect(ka4Count(C.ITEM_TM13) == 1, "no TM without the COINS")
end)
