-- Celadon gifts: the EEVEE ball (Lv 40, once), the COIN CASE man (an AMULET COIN instead
-- if the player already has a COIN CASE), and the thirsty girl on the Dept. Store roof,
-- who trades a TM for a drink from the vending machine, once per drink.
test(function()
    newgame()
    givemon(C.SPECIES_PIDGEY, 20)

    -- EEVEE
    warp(C.MAP_CELADON_CITY_CONDOMINIUMS_ROOF_ROOM, 4, 6)
    expect(talkto(7, 3), "reached the EEVEE ball (" .. where() .. ")")
    shot("ka4_eevee")
    dismiss() -- answers NO to the nickname
    local sp, lvl = ka4PartyMon(2)
    expect(sp == C.SPECIES_EEVEE and lvl == 40, "EEVEE Lv 40 joined the party (" .. tostring(sp) .. " Lv " .. tostring(lvl) .. ")")
    expect(flag(C.FLAG_KANTO_HIDE_EEVEE_BALL), "the ball is gone for good")
    expect(keObjectAt(7, 3) == nil, "no ball left on the table")

    -- COIN CASE
    warp(C.MAP_CELADON_CITY_RESTAURANT, 2, 4)
    expect(talkto(1, 2), "reached the COIN CASE man (" .. where() .. ")")
    advance()
    expect(ka4Count(C.ITEM_COIN_CASE) == 1, "got the COIN CASE")
    talkto(1, 2); dismiss()
    expect(ka4Count(C.ITEM_COIN_CASE) == 1, "no second COIN CASE")
    clearflag(C.FLAG_KANTO_GOT_COIN_CASE) -- as if the COIN CASE had come from Mauville
    talkto(1, 2); advance()
    expect(ka4Count(C.ITEM_AMULET_COIN) == 1 and ka4Count(C.ITEM_COIN_CASE) == 1,
           "with a COIN CASE already, he gives an AMULET COIN")

    -- vending machine and thirsty girl
    ka4SetMoney(1000)
    warp(C.MAP_CELADON_CITY_DEPARTMENT_STORE_ROOF, 11, 4)
    face(KEY.UP)
    interact()
    expect(ka4Pick(0), "the vending machine shows its menu")
    shot("ka4_vending_machine")
    wait(60)
    hold(KEY.A, 4); wait(30) -- "A can of FRESH WATER popped out!"
    for _ = 1, 4 do if menuopen() then break end hold(KEY.A, 4); wait(30) end
    hold(KEY.B, 4); wait(30)
    dismiss()
    expect(ka4Count(C.ITEM_FRESH_WATER) == 1, "bought a FRESH WATER (" .. ka4Count(C.ITEM_FRESH_WATER) .. ")")
    expect(ktrMoney() == 800, "it cost 200 (money " .. ktrMoney() .. ")")

    local girl = keGfx("KANTO_LITTLE_GIRL") -- she wanders
    local asked = keTalkToGfx(girl) and untilmenu()
    expect(asked, "she asks for a drink") -- yes/no
    hold(KEY.A, 4); wait(30)                     -- YES
    expect(ka4Pick(0), "picked FRESH WATER")
    shot("ka4_thirsty_girl")
    advance()
    expect(ka4Count(C.ITEM_TM16) == 1 and ka4Count(C.ITEM_FRESH_WATER) == 0, "traded FRESH WATER for TM16")
    giveitem(C.ITEM_FRESH_WATER)
    keTalkToGfx(girl)
    untilmenu(); hold(KEY.A, 4); wait(30)
    ka4Pick(0)
    dismiss()
    expect(ka4Count(C.ITEM_TM16) == 1 and ka4Count(C.ITEM_FRESH_WATER) == 1, "no second TM16, drink kept")
end)
