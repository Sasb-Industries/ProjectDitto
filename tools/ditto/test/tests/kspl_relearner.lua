-- The move relearner shows the category. Look at the screenshot.
test(function()
    kansReady()
    givemon(C.SPECIES_PIDGEY, 30, C.MOVE_TACKLE)
    local M = C.MAP_TWO_ISLAND_HOUSE
    warp(M, 7, 7)
    expect(talkto(7, 5), "reached"); wait(90); shot("kspl_relearner_intro")
    expect(kansPlay(), "no mushroom: he only talks")
    giveitem(C.ITEM_BIG_MUSHROOM)
    talkto(7, 5); wait(90)
    for _ = 1, 20 do if kansInParty() then break end; hold(KEY.A, 4); wait(90) end
    expect(kansInParty(), "party menu")
    wait(60); press(KEY.DOWN, 1, 20); hold(KEY.A, 4); wait(240); hold(KEY.A, 4); wait(240); shot("kspl_relearner_moves")
    for _ = 1, 30 do if hascontrol() then break end; hold(KEY.A, 4); wait(90) end
    expect(hascontrol(), "finished")
    shot("kspl_relearner_done")
    local m = kitmMoves(1)
    expect(m[2] ~= 0, "learned a second move")
    expect(ka1BagCount(C.ITEM_BIG_MUSHROOM) == 0, "paid the mushroom")
end)
