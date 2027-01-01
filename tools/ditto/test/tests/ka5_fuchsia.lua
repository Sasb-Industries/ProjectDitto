-- Fuchsia City's buildings: the Good Rod brother (and his Net Ball substitute), the Move
-- Deleter, and the Safari Zone's info attendant (the Safari game itself: tests/ksaf_*). The Secret House: kpla_gold_teeth.
test(function()
    newgame()
    ka5FastText()

    -- Good Rod brother (6,5). Page counts before the question: 2.
    warp(C.MAP_FUCHSIA_CITY_HOUSE2, 4, 6)
    talkto(6, 5)
    shot("ka5_goodrod_ask")
    ka5PagesThenAnswer(2, true)
    wait(60); dismiss(200)
    shot("ka5_goodrod_given")
    expect(ka5Count(C.ITEM_GOOD_ROD) == 1 and flag(C.FLAG_KANTO_GOT_GOOD_ROD), "good rod: given once")
    interact(); expect(dismiss() > 0 and ka5Count(C.ITEM_GOOD_ROD) == 1, "good rod: a second talk gives nothing")
    clearflag(C.FLAG_KANTO_GOT_GOOD_ROD)
    interact()
    ka5PagesThenAnswer(2, true)
    wait(60); dismiss(200)
    expect(ka5Count(C.ITEM_GOOD_ROD) == 1 and ka5Count(C.ITEM_NET_BALL) == 10, "good rod: owning one gives 10 Net Balls (" .. ka5Count(C.ITEM_NET_BALL) .. ")")

    -- Move Deleter (4,4): YES, then cancel out of the party menu, and a clean NO
    givemon(C.SPECIES_PIKACHU, 30, C.MOVE_THUNDERBOLT, C.MOVE_SURF, C.MOVE_QUICK_ATTACK)
    warp(C.MAP_FUCHSIA_CITY_HOUSE3, 4, 6)
    talkto(4, 4)
    shot("ka5_deleter_ask")
    wait(100)
    hold(KEY.A, 4); wait(150) -- YES/NO box is the first thing after the one-page question
    shot("ka5_deleter_yesno")
    hold(KEY.B, 4); wait(60)
    dismiss(100)
    expect(hascontrol(), "deleter: NO ends cleanly (" .. where() .. ")")
    interact(); wait(120); hold(KEY.A, 4); wait(100)
    shot("ka5_deleter_which")
    hold(KEY.A, 4); wait(150) -- "Which POKeMON should forget a move?" then the party menu opens
    shot("ka5_deleter_party")
    hold(KEY.B, 4); wait(40); hold(KEY.B, 4); wait(60)
    dismiss(100)
    expect(hascontrol(), "deleter: backing out of the party menu ends cleanly (" .. where() .. ")")

    -- info attendant (1,6): first-time YES
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 2, 6)
    face(KEY.LEFT); interact()
    ka5PagesThenAnswer(0, true)
    shot("ka5_safari_info")
    wait(60); dismiss(200)
    expect(hascontrol(), "safari: the info attendant explained and let go")
end)
