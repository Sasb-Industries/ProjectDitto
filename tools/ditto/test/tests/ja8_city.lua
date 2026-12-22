-- Blackthorn's people: the nerd at the gym door waits for the Radio Tower, Santos on Saturdays,
-- the move deleter, the happiness rater, and Emy's trade (female DRAGONAIR only).
test(function()
    ja8Ready(1, 12) -- a Monday
    local CITY = C.MAP_BLACKTHORN_CITY
    warp(CITY, 18, 13); wait(30)
    expect(keObjectAt(18, 12) ~= nil, "the nerd blocks the gym before the Radio Tower is cleared")
    face(KEY.UP); interact(); shot("ja8_city_nerd"); ja8Mash(40)
    expect(not step(KEY.UP), "cannot walk into the gym")
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)
    warp(CITY, 18, 13); wait(30)
    expect(keObjectAt(18, 12) == nil and keObjectAt(19, 12) ~= nil, "he steps aside")
    walk(KEY.UP, 2); wait(120)
    expect(map() == C.MAP_BLACKTHORN_GYM_1F, "and the gym is open (" .. where() .. ")")

    expect(keObjectAt(22, 20) == nil, "no Santos on a Monday")
    kclkSet(6, 12)
    warp(CITY, 22, 21); wait(30); face(KEY.UP)
    expect(keObjectAt(22, 20) ~= nil, "Santos on Saturday")
    interact(); shot("ja8_city_santos"); ja8Mash(60)
    expect(flag(C.FLAG_JOHTO_A8_GOT_SPELL_TAG) and hmcount(C.ITEM_SPELL_TAG) + kitmCount("items", C.ITEM_SPELL_TAG) == 1, "SPELL TAG")
    interact(); ja8Mash(40)
    expect(kitmCount("items", C.ITEM_SPELL_TAG) == 1, "only once")

    warp(C.MAP_MOVE_DELETERS_HOUSE, 2, 4); face(KEY.UP); interact(); wait(30); shot("ja8_city_deleter")
    expect(ja3Text():find("forget", 1, true) or ja3Text():find("FORGET", 1, true), "the move deleter: " .. ja3Text():gsub("\n", " / "))
end)
