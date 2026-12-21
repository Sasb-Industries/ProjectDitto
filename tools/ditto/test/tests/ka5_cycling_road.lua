-- Cycling Road (Routes 16-18). The player owns both bikes, so FireRed's "you need a bicycle"
-- triggers are not placed and the road is not forced onto the bike: it can be walked end to
-- end, north to south, on foot. Checks Route 17 from top to bottom and the gatehouse doors.
local function walkableAt(y, from, to)
    for x = from, to do
        local t = keTile(x, y)
        if t and (t >> 10) & 3 == 0 and (t >> 12) ~= 1 then return x end
    end
end

test(function()
    newgame()
    keBeatKantoTrainers()
    giveitem(C.ITEM_ACRO_BIKE); giveitem(C.ITEM_MACH_BIKE)

    -- the north gatehouse's door from Route 16, through 1F, out the other side
    -- the side doors face west and east: walk into the west one from (19, 6)
    warp(C.MAP_ROUTE16, 19, 6)
    expect(pushwarp(KEY.RIGHT) and at(C.MAP_ROUTE16_NORTH_ENTRANCE_1F) and hascontrol(), "gatehouse: entered from Route 16 (" .. where() .. ")")
    shot("ka5_cycling_gatehouse")

    -- Route 17, north to south, on foot
    local x0 = walkableAt(2, 6, 23)
    warp(C.MAP_ROUTE17, x0, 2)
    local x = walkableAt(157, 6, 23)
    expect(x ~= nil, "route 17: there is a walkable tile at its south end")
    expect(go(x, 157, {replans = 120}), "route 17: walked from the north end to the south end (" .. where() .. ")")
    shot("ka5_cycling_south_end")
    -- and on into Route 18 across the map connection
    walk(KEY.DOWN, 3)
    expect(map() == C.MAP_ROUTE18, "route 18: the way south continues into Route 18 (" .. where() .. ")")
end)
