-- Gate check: the way into Johto without Waterfall is one-way. A player with Surf and seven Kanto badges but no
-- Waterfall walks in through the League gate, takes Crystal's ledge on Route 27 and reaches New Bark Town, and then
-- cannot walk back: the ledge does not climb and Tohjo Falls' waterfalls need HM07. There is no other way to Kanto
-- (check_johto_reach.py --states). PASSES while this is so; when the softlock is closed, invert it.
local function cross(dir, mapConst, what)
    step(dir); wait(30)
    return expect(at(mapConst), what .. " (" .. where() .. ")")
end

test(function()
    newgame()
    repel()
    kjtBeatAll()
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF)
    giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE05_GET)
    kantobadges(7)
    setflag(C.FLAG_DITTO_JOHTO_GATE_OPEN)

    warp(C.MAP_ROUTE_26, 7, 6)
    expect(goany(0, 100), "Route 26: walked south to the Route 27 edge (" .. where() .. ")")
    cross(KEY.LEFT, C.MAP_ROUTE_27, "onto Route 27")
    expect(goany(31, 8), "walked to the top of the ledge (" .. where() .. ")")
    shot("kgat_stuck_before_ledge")
    step(KEY.LEFT); wait(40)
    expect(at(C.MAP_ROUTE_27, 29, 8), "hopped west over the ledge (" .. where() .. ")")
    shot("kgat_stuck_after_ledge")
    step(KEY.RIGHT); wait(20)
    expect(at(C.MAP_ROUTE_27, 29, 8), "and cannot hop back (" .. where() .. ")")

    expect(goany(0, 8), "Route 27: on west to New Bark Town (" .. where() .. ")")
    cross(KEY.LEFT, C.MAP_NEW_BARK_TOWN, "into New Bark Town")
    expect(goany(19, 8), "New Bark: back to the east edge")
    cross(KEY.RIGHT, C.MAP_ROUTE_27, "east again")
    expect(not goany(31, 8, {blocked = {["26,5"] = true}}) and at(C.MAP_ROUTE_27), "no way back above the ledge (" .. where() .. ")")
    expect(goany(26, 6), "Tohjo Falls' west mouth (" .. where() .. ")")
    expect(pushwarp(KEY.UP) and at(C.MAP_TOHJO_FALLS), "went in (" .. where() .. ")")
    expect(goany(10, 12), "to the foot of the west falls (" .. where() .. ")")
    face(KEY.UP)
    expect(not climbwaterfall(), "cannot climb without HM07 (" .. where() .. ")")
    local _, y = pos()
    expect(y >= 12, "still at the foot (" .. where() .. ")")
    shot("kgat_stuck_falls")
    dismiss()
    expect(not goany(25, 14), "the east exit is not reached from here (" .. where() .. ")")
end)
