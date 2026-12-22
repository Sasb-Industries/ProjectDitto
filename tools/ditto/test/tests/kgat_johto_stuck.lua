-- Gate check: the way into Johto used to be one-way for a player with seven Kanto badges and no Waterfall
-- (Route 27's ledge does not climb and Tohjo Falls need HM07). The League gate's guard now asks for HM07 too,
-- so that player cannot get in at all.
test(function()
    newgame()
    repel()
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF)
    giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE05_GET)
    kantobadges(7)

    warp(C.MAP_VICTORY_ROAD_GATE, 10, 10)
    face(KEY.DOWN); interact(); wait(90)
    shot("kgat_stuck_guard_refuses")
    expect(dismiss() > 0 and not flag(C.FLAG_DITTO_JOHTO_GATE_OPEN), "no HM07: the guard refuses")
    expect(not go(10, 15, {replans = 6}) and at(C.MAP_VICTORY_ROAD_GATE), "no way south to Route 26 (" .. where() .. ")")
end)
