-- Route 24's Nugget Bridge reward: walking onto the end of the bridge makes the mystery
-- TRAINER give a NUGGET and fight; afterwards he only talks. Once Bill has given the
-- S.S. TICKET he is gone.
test(function()
    ka2Ready()
    ka2Beat("TRAINER_KANTO_CAMPER_ETHAN", "TRAINER_KANTO_LASS_RELI", "TRAINER_KANTO_YOUNGSTER_TIMMY",
            "TRAINER_KANTO_LASS_ALI", "TRAINER_KANTO_BUG_CATCHER_CALE", "TRAINER_KANTO_CAMPER_SHANE")
    warp(C.MAP_ROUTE24, 11, 18)
    expect(keObjectAt(12, 15) ~= nil, "the mystery TRAINER stands at the north end of the bridge")
    expect(ka2Count(C.ITEM_NUGGET) == 0, "no NUGGET yet")
    walk(KEY.UP, 3)
    wait(30)
    shot("ka2_route24_trigger")
    expect(not hascontrol(), "the trigger took control (" .. where() .. ")")
    local inbattle = ka2ToBattle()
    shot("ka2_route24_battle")
    expect(inbattle, "the battle started")
    expect(ka2Count(C.ITEM_NUGGET) == 1, "the NUGGET came first")
    expect(ka2Fight(10), "won")
    advance(100)
    shot("ka2_route24_after")
    expect(var(C.VAR_KANTO_SCENE_ROUTE24) == 1 and hascontrol(), "scene var set, control back (" .. where() .. ")")
    -- Talk to him: only the post-battle line
    expect(talkto(12, 15), "talked to him")
    advance(60)
    expect(ka2Count(C.ITEM_NUGGET) == 1, "no second NUGGET")
    -- walking over the trigger again does nothing
    warp(C.MAP_ROUTE24, 11, 18)
    walk(KEY.UP, 3)
    expect(hascontrol() and not ktrInBattle(), "the trigger does not fire again")
    -- After Bill's ticket he is gone
    setflag(C.FLAG_KANTO_HIDE_NUGGET_BRIDGE_ROCKET)
    warp(C.MAP_ROUTE24, 11, 18)
    expect(keObjectAt(12, 15) == nil, "he is gone once the S.S. TICKET is given")
end)
