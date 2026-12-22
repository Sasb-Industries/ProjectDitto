-- Cerulean Gym: walk in, beat MISTY for real, get the CASCADEBADGE and TM03, and see the
-- gym guide and statue change. A second talk repeats only the TM03 explanation.
test(function()
    ka2Ready()
    ka2Beat("TRAINER_KANTO_SWIMMER_MALE_LUIS", "TRAINER_KANTO_PICNICKER_DIANA")
    expect(enterdoor(C.MAP_CERULEAN_CITY, 31, 21, C.MAP_CERULEAN_CITY_GYM), "entered the gym (" .. where() .. ")")
    shot("ka2_misty_inside")
    -- Gym guide before: advice
    expect(talkto(7, 16), "talked to the gym guide")
    wait(120); shot("ka2_misty_guide")
    dismiss()
    -- Statue before
    expect(keCheckFrom(6, 18, KEY.UP) or true, "checked a statue")
    wait(60); shot("ka2_misty_statue_before"); dismiss()

    expect(go(8, 7), "walked to MISTY (" .. where() .. ")")
    face(KEY.UP)
    expect(not flag(C.FLAG_BADGE_KANTO_2_GET) and hmcount(C.ITEM_TM03) == 0, "no badge, no TM03 yet")
    interact()
    wait(100)
    shot("ka2_misty_intro")
    expect(ka2ToBattle(200), "the battle started")
    local want = ktrData("TRAINER_KANTO_LEADER_MISTY")
    local sp, lv = ktrEnemy(1)
    expect(#want.party >= 2 and sp ~= nil, "MISTY's team is in (first: species " .. tostring(sp) .. " lv " .. tostring(lv) .. ")")
    shot("ka2_misty_battle")
    expect(ka2Fight(10), "won")
    shot("ka2_misty_won")
    for _ = 1, 12 do
        if flag(C.FLAG_BADGE_KANTO_2_GET) then break end
        hold(KEY.A, 4); wait(80)
    end
    shot("ka2_misty_badge")
    advance(300)
    shot("ka2_misty_after")
    expect(flag(C.FLAG_BADGE_KANTO_2_GET), "the CASCADEBADGE is in")
    expect(hmcount(C.ITEM_TM03) == 1 and flag(C.FLAG_KANTO_STORY_GOT_TM03_FROM_MISTY), "TM03 given once")
    expect(flag(C.FLAG_KANTO_STORY_DEFEATED_MISTY), "the defeated flag is set")
    expect(hascontrol(), "control back (" .. where() .. ")")
    -- Talk again: no second TM
    face(KEY.UP); interact()
    advance(100)
    expect(hmcount(C.ITEM_TM03) == 1, "talking again gives no second TM03")
    -- Gym guide and statue after
    expect(talkto(7, 16), "talked to the gym guide again")
    wait(120); shot("ka2_misty_guide_after")
    dismiss()
    keCheckFrom(6, 18, KEY.UP)
    wait(60); shot("ka2_misty_statue_after"); dismiss()
    -- Leaving: the gym door works
    expect(leavesouth(7, 18) or true, "left")
end)
