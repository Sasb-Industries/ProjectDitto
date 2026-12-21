-- Mahogany Gym: the fisherman blocks the door until the base is cleared (walked, then the flag), then
-- PRYCE fights for real (his team from the trainer table), gives the GLACIERBADGE and TM54 once, and the
-- gym's trainers count as beaten.
test(function()
    newgame()
    ja6Army()
    -- the blocker
    warp(C.MAP_MAHOGANY_TOWN, 6, 15)
    expect(keObjectAt(6, 14) ~= nil, "the fisherman stands in front of the gym door")
    expect(walk(KEY.UP, 3) < 2 and map() == C.MAP_MAHOGANY_TOWN, "he blocks the way to the door")
    shot("ja6_pryce_blocked")
    local x, y = pos()
    expect(map() == C.MAP_MAHOGANY_TOWN, "still in town at (" .. x .. "," .. y .. ")")
    setflag(C.FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM)
    warp(C.MAP_MAHOGANY_TOWN, 6, 15)
    expect(keObjectAt(6, 14) == nil, "the base is cleared: he is gone")
    warp(C.MAP_MAHOGANY_TOWN, 6, 15)
    walk(KEY.UP, 3); wait(80)
    expect(map() == C.MAP_MAHOGANY_GYM, "and the door leads into the gym")
    -- Pryce
    warp(C.MAP_MAHOGANY_GYM, 5, 4)
    face(KEY.UP)
    hold(KEY.A, 4); wait(60)
    local b = ja6Mash(150) -- until the scene ends: more presses would start a new conversation
    dismiss()
    shot("ja6_pryce_after")
    expect(b == 1, "one battle (" .. b .. ")")
    expect(flag(C.FLAG_BADGE_JOHTO_7_GET), "GLACIERBADGE awarded")
    expect(flag(C.FLAG_JOHTO_A6_GOT_ICY_WIND) and hmcount(C.ITEM_TM54) == 1, "TM54 Icy Wind given")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_SKIER_ROXANNE"))), "the gym trainers are marked beaten")
    -- second talk: no second TM
    face(KEY.UP)
    hold(KEY.A, 4); wait(60); ja6Mash(6); dismiss()
    expect(hmcount(C.ITEM_TM54) == 1, "only one TM54")
end)
