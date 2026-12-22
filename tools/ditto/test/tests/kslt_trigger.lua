-- The warehouse's Admin 2 turns to the player at the trigger tiles, once.
test(function()
    ksltReady()
    keBeatKantoTrainers()
    warp(C.MAP_FIVE_ISLAND_ROCKET_WAREHOUSE, 23, 13)
    step(KEY.UP); step(KEY.UP); wait(60)
    expect(var(C.VAR_TEMP_1) == 1, "the trigger ran (" .. where() .. ")")
    shot("kslt_trigger")
end)
