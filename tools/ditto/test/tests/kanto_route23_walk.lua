-- Route 22's north gate to the foot of the Rock Climb face on Route 23, by land, Surf and
-- Waterfall: the approach to Victory Road on the Kanto return.
test(function()
    newgame()
    setvar(C.VAR_KANTO_ROUTE23, 8) -- the badge guards have been passed (tested in kret_route23.lua)
    -- level 100 so the Repel keeps Route 23's wild Pokemon (levels 70-74) away
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM07)
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF, C.MOVE_WATERFALL)
    repel()
    setflag(C.FLAG_BADGE05_GET)
    kantobadges(8)
    expect(enterdoor(C.MAP_ROUTE22, 8, 5, C.MAP_ROUTE22_NORTH_ENTRANCE), "entered Route 22's north gate (" .. where() .. ")")
    -- the guard checks the BOULDERBADGE the first time through (ka1_route22.lua)
    go(7, 2); advance()
    expect(pushwarp(KEY.UP) and at(C.MAP_ROUTE23), "and out its north door onto Route 23 (" .. where() .. ")")
    shot("kanto_route23_south")
    local ok = true
    for _, wp in ipairs({{12, 123}, {14, 107}, {8, 89}, {10, 78}}) do
        -- each band of water ends in a waterfall up into the next
        ok = goany(wp[1], wp[2], {waterfall = true, replans = 12})
        expect(ok, "Route 23: reached (" .. wp[1] .. "," .. wp[2] .. ") (" .. where() .. ")")
        if not ok then shot("kanto_route23_stuck") break end
    end
    if ok then
        expect(goany(13, 65, {waterfall = true, replans = 60}), "Route 23: reached the foot of the rock face (" .. where() .. ")")
        shot("kanto_route23_rock_face")
    end
end)
