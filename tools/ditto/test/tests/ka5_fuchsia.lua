-- Fuchsia City's buildings: the Good Rod brother (and his Net Ball substitute), the Move
-- Deleter, the Safari Zone entrance (welcome stub, info attendant, an open way through
-- to the Safari Zone) and the Secret House attendant (HM03, or PP Ups if Surf is owned).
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

    -- Safari entrance: the welcome stub fires once at the counter, then the way north is open
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 5)
    expect(walk(KEY.UP, 2) >= 1, "safari: walked up to the counter")
    wait(60)
    shot("ka5_safari_welcome")
    dismiss(100)
    expect(hascontrol() and var(C.VAR_TEMP_1) == 1, "safari: the welcome stub ran and set its once-only var")
    expect(go(4, 2) or true, "safari: moved on")
    expect(pushwarp(KEY.UP) and at(C.MAP_SAFARI_ZONE_CENTER), "safari: the north door leads into the Safari Zone (" .. where() .. ")")
    shot("ka5_safari_center")
    -- info attendant (1,6): first-time YES
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 2, 6)
    face(KEY.LEFT); interact()
    ka5PagesThenAnswer(0, true)
    shot("ka5_safari_info")
    wait(60); dismiss(200)
    expect(hascontrol(), "safari: the info attendant explained and let go")

    -- Secret House (6,5): HM03 if missing, PP Ups if the bag has it
    warp(C.MAP_SAFARI_ZONE_SECRET_HOUSE, 5, 6)
    talkto(6, 5)
    wait(60); dismiss(200)
    shot("ka5_secret_hm03")
    expect(hmcount(C.ITEM_HM03) == 1 and flag(C.FLAG_KANTO_GOT_HM03) and ka5Count(C.ITEM_PP_UP) == 0, "secret house: without HM03, FireRed's HM03 is given")
    clearflag(C.FLAG_KANTO_GOT_HM03)
    interact(); wait(60); dismiss(200)
    shot("ka5_secret_ppup")
    expect(hmcount(C.ITEM_HM03) == 1 and ka5Count(C.ITEM_PP_UP) == 3 and flag(C.FLAG_KANTO_GOT_HM03), "secret house: owning HM03 gives 3 PP Ups instead")
    interact(); expect(dismiss() > 0 and ka5Count(C.ITEM_PP_UP) == 3, "secret house: a second talk gives nothing")
end)
