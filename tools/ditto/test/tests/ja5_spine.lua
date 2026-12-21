-- Area 5 spine: the Lighthouse, the Pharmacy, curing AMPHY, Jasmine's real battle. Jasmine is not in
-- her gym until AMPHY is cured; the Secret Potion comes only after she has explained; the potion is
-- taken back; the battle gives the MINERALBADGE and TM23 once.
test(function()
    ja5Ready()
    -- before anything: Jasmine is not in the gym, the pharmacist is a shop
    warp(C.MAP_OLIVINE_GYM, 5, 6); wait(30)
    expect(not ja5Here(5, 3), "the gym is empty of JASMINE before AMPHY is cured")
    shot("ja5_spine_gym_empty")
    local g = ja5TalkFrom
    warp(C.MAP_CIANWOOD_PHARMACY, 2, 4); face(KEY.UP); interact()
    wait(40); shot("ja5_spine_pharmacy_shop_first")
    dismiss(60)
    expect(ja5KeyCount(C.ITEM_SECRET_POTION) == 0 and not flag(C.FLAG_JOHTO_STORY_GOT_SECRET_POTION), "no SECRETPOTION before JASMINE explained")

    -- the Lighthouse: Jasmine explains
    warp(C.MAP_OLIVINE_LIGHTHOUSE_6F, 8, 9); face(KEY.UP); interact()
    wait(30); shot("ja5_spine_explain_1")
    local msg = keMessage()
    expect(msg:find("JASMINE", 1, true) ~= nil, "JASMINE speaks (" .. ja5Msg() .. ")")
    local n = advance(40)
    expect(n >= 3 and flag(C.FLAG_JOHTO_STORY_JASMINE_EXPLAINED_AMPHY), "JASMINE explained AMPHY's sickness (" .. n .. " presses)")
    -- talking again: just the request
    face(KEY.UP); interact(); wait(20)
    expect(keMessage():find("medicine", 1, true) ~= nil, "talking again repeats the request (" .. ja5Msg() .. ")")
    advance(20)
    -- AMPHY is sick
    warp(C.MAP_OLIVINE_LIGHTHOUSE_6F, 9, 9); face(KEY.UP); interact()
    wait(30); shot("ja5_spine_amphy_sick")
    advance(20)

    -- the Pharmacy gives the SECRETPOTION once
    warp(C.MAP_CIANWOOD_PHARMACY, 2, 4); face(KEY.UP); interact()
    wait(60); shot("ja5_spine_pharmacy_give")
    advance(60)
    expect(ja5KeyCount(C.ITEM_SECRET_POTION) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_SECRET_POTION), "the SECRETPOTION was given")
    face(KEY.UP); interact(); wait(40); shot("ja5_spine_pharmacy_shop_after")
    dismiss(60)
    expect(ja5KeyCount(C.ITEM_SECRET_POTION) == 1, "the pharmacist gives no second one (now a shop)")

    -- hand it in: refuse first (NO), then YES
    warp(C.MAP_OLIVINE_LIGHTHOUSE_6F, 8, 9); face(KEY.UP); interact()
    wait(100); shot("ja5_spine_cure_question")
    hold(KEY.B, 4); wait(30)   -- NO
    advance(30)
    expect(ja5KeyCount(C.ITEM_SECRET_POTION) == 1 and not flag(C.FLAG_JOHTO_STORY_AMPHY_CURED), "NO keeps the potion and AMPHY sick")
    face(KEY.UP); interact(); wait(100)
    hold(KEY.A, 4); wait(60)   -- YES
    for i = 1, 80 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(30)
        if i % 5 == 0 then shot("ja5_spine_cure_" .. i) end
    end
    wait(60); shot("ja5_spine_cured")
    expect(flag(C.FLAG_JOHTO_STORY_AMPHY_CURED), "AMPHY is cured")
    expect(ja5KeyCount(C.ITEM_SECRET_POTION) == 0, "the SECRETPOTION was taken back")
    expect(flag(C.FLAG_JOHTO_HIDE_OLIVINE_LIGHTHOUSE_JASMINE) and not ja5Here(8, 8), "JASMINE left the Lighthouse")
    expect(hascontrol(), "control is back")

    -- the gym
    warp(C.MAP_OLIVINE_GYM, 5, 4); wait(60)
    expect(ja5Here(5, 3), "JASMINE is in her gym")
    shot("ja5_spine_gym_jasmine")
    face(KEY.UP); interact()
    wait(30); shot("ja5_spine_jasmine_intro")
    expect(ka2ToBattle(300), "JASMINE's battle started")
    shot("ja5_spine_jasmine_battle")
    local sp, lv = ktrEnemy(1)
    expect(sp ~= nil and lv >= 60, "JASMINE's lead is a level " .. tostring(lv) .. " Pokemon")
    expect(ktrWinBattle(400), "won JASMINE's battle")
    shot("ja5_spine_jasmine_after_battle")
    advance(80)
    shot("ja5_spine_jasmine_after")
    expect(flag(C.FLAG_BADGE_JOHTO_6_GET), "the MINERALBADGE is in")
    expect(hmcount(C.ITEM_TM23) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_TM23_IRON_TAIL), "TM23 given once")
    face(KEY.UP); interact(); advance(30)
    expect(hmcount(C.ITEM_TM23) == 1, "talking again gives no second TM23")
    -- guide and statue
    warp(C.MAP_OLIVINE_GYM, 7, 12); face(KEY.DOWN)
end)
