-- Area 4: the Itemfinder man, the history book and radio, SUNNY of Sunday, POKEFAN JAIME at night,
-- and the two Ecruteak talkers that change with the story.
test(function()
    ja4Ready()
    warp(C.MAP_ECRUTEAK_ITEMFINDER_HOUSE, 2, 4); face(KEY.UP)
    local t = ja4Talk("ja4_finder_guy")
    expect(ja4Count(C.ITEM_ITEMFINDER) == 1, "ITEMFINDER given (" .. t .. ")")
    t = ja4Talk()
    expect(ja4Count(C.ITEM_ITEMFINDER) == 1 and ja4Has(t, "BURNED TOWER"), "explains, once")
    clearflag(C.FLAG_JOHTO_STORY_GOT_ITEMFINDER_GIFT)
    t = ja4Talk()
    expect(ja4Count(C.ITEM_QUICK_CLAW) == 1, "owner gets a QUICK CLAW")
    warp(C.MAP_ECRUTEAK_ITEMFINDER_HOUSE, 3, 4); face(KEY.UP)
    t = ja4Talk("ja4_finder_book")
    expect(ja4Has(t, "grassland"), "history book read to the end (" .. t .. ")")

    warp(C.MAP_ECRUTEAK_CITY, 3, 10); face(KEY.UP)
    t = ja4Talk("ja4_city_lass2")
    expect(ja4Has(t, "much | taller") or ja4Has(t, "taller"), "lass before (" .. t .. ")")
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)
    t = ja4Talk()
    expect(ja4Has(t, "Three big"), "lass after the release (" .. t .. ")")

    -- SUNNY: absent on Monday, gives a MAGNET on Sunday, once
    kclkSet(1, 12); warp(C.MAP_ROUTE_37, 16, 9)
    expect(not ja4Here(16, 8), "no SUNNY on Monday")
    kclkSet(0, 12); warp(C.MAP_ROUTE_37, 16, 9); face(KEY.UP)
    shot("ja4_sunny")
    local sunny
    for _, ob in ipairs(keObjects()) do if ob.localId ~= 0xFF and ob.x >= 14 and ob.x <= 18 and ob.y >= 7 and ob.y <= 10 and ob.y >= 8 then sunny = ob end end
    expect(sunny ~= nil, "SUNNY stands there on Sunday")
    if sunny then
        -- SUNNY strolls: if SUNNY has moved on by the time A is pressed, walk up again
        local id = sunny.localId
        for _ = 1, 5 do
            for _, ob in ipairs(keObjects()) do if ob.localId == id then sunny = ob end end
            if talkto(sunny.x, sunny.y) and not hascontrol() then break end
        end
        expect(not hascontrol(), "reached SUNNY")
        t = ja4Read("ja4_sunny_talk", 60)
        expect(ja4Count(C.ITEM_MAGNET) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_MAGNET), "MAGNET (" .. t .. ")")
    end

    -- JAIME
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_POKEFANF_JAIME")))
    kclkSet(1, 12); warp(C.MAP_ROUTE_39, 4, 23); face(KEY.UP)
    t = ja4Talk("ja4_jaime_day")
    expect(ja4Has(t, "gets dark") and not ktrInBattle(), "no battle by day (" .. t .. ")")
    kclkSet(1, 22); warp(C.MAP_ROUTE_39, 4, 23); face(KEY.UP)
    hold(KEY.A, 4)
    expect(ka2ToBattle(300), "night battle")
    expect(ktrWinBattle(900), "won")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_POKEFANF_JAIME"))), "marked beaten")
    t = ja4Talk("ja4_jaime_after")
    expect(ja4Has(t, "MEOWTH") and not ktrInBattle(), "after text (" .. t .. ")")
    kclkRelease()
end)
