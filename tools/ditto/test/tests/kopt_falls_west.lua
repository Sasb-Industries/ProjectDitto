-- The other direction: from NEW BARK with SURF but no WATERFALL the sea runs to the foot of TOHJO's west
-- falls and no further, and the way home stays open. (A state the story cannot reach, walked to prove
-- the ledge is closed from both sides.)
test(function()
    newgame()
    repel(); kjtBeatAll()
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF)
    giveitem(C.ITEM_HM03)
    setflag(C.FLAG_BADGE05_GET)
    setflag(C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN)
    setflag(C.FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER)

    warp(C.MAP_NEW_BARK_TOWN, 19, 8)
    expect(goany(19, 8), "at New Bark's east edge (" .. where() .. ")")
    step(KEY.RIGHT); wait(30)
    for _ = 1, 20 do if at(C.MAP_ROUTE_27) then break end step(KEY.RIGHT); wait(20) end
    expect(goany(26, 6) and pushwarp(KEY.UP) and at(C.MAP_TOHJO_FALLS), "into Tohjo Falls from the west (" .. where() .. ")")
    expect(goany(10, 12), "surfed to the foot of the west falls (" .. where() .. ")")
    walk(KEY.UP, 3); wait(60)
    expect(at(C.MAP_TOHJO_FALLS, 10, 12), "the falls carry the player back (" .. where() .. ")")
    face(KEY.UP); interact(); wait(60)
    shot("kopt_falls_west_side")
    dismiss()
    expect(not goany(20, 5, {replans = 6}) and map() == C.MAP_TOHJO_FALLS, "no way to the top (" .. where() .. ")")
    expect(goany(13, 14) and pushwarp(KEY.DOWN) and at(C.MAP_ROUTE_27), "back out to Route 27 (" .. where() .. ")")

    -- East of here the old ledge is cliff from below too.
    warp(C.MAP_ROUTE_27, 31, 10)
    for x = 31, 35 do
        expect(not step(KEY.UP), "no way up at x=" .. x .. " (" .. where() .. ")")
        if x < 35 then step(KEY.RIGHT) end
    end
    shot("kopt_falls_west_cliff")
end)
