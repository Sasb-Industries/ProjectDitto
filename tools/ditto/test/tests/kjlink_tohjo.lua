-- The Kanto-Johto link played on foot and by water: from the League gate's Route 26 door
-- south to Route 27, through Tohjo Falls (up the east waterfall, down the west one) and
-- west by sea to New Bark Town; then all the way back.
local function cross(dir, mapConst, what)
    step(dir); wait(30)
    return expect(at(mapConst), what .. " (" .. where() .. ")")
end

test(function()
    newgame()
    repel() -- Johto's wild Pokemon are imported: a repel only works against a stronger lead (level 100 below)
    kjtBeatAll() -- Johto's trainers are real now: this walk is not about them
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF, C.MOVE_WATERFALL)
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM07) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE05_GET)
    kantobadges(7)

    -- Kanto to Johto.
    warp(C.MAP_ROUTE_26, 7, 6)
    expect(goany(0, 100), "Route 26: walked south to the Route 27 edge (" .. where() .. ")")
    cross(KEY.LEFT, C.MAP_ROUTE_27, "Route 26 leads west onto Route 27")
    shot("kjlink_route27_east")
    expect(goany(36, 6), "Route 27: reached Tohjo Falls' east entrance (" .. where() .. ")")
    expect(pushwarp(KEY.UP) and at(C.MAP_TOHJO_FALLS), "and went in (" .. where() .. ")")
    shot("kjlink_tohjo_east_inside")
    -- Rows 16-17 below both exits are walled off one-sidedly; the only way is by water.
    expect(goany(20, 10), "Tohjo Falls: surfed to the foot of the east falls (" .. where() .. ")")
    face(KEY.UP)
    expect(climbwaterfall() and at(C.MAP_TOHJO_FALLS, 20, 5), "climbed the east falls (" .. where() .. ")")
    shot("kjlink_tohjo_top")
    expect(goany(10, 7), "surfed west along the top to the west falls (" .. where() .. ")")
    expect(walk(KEY.DOWN, 5) == 5, "and went down the west falls (" .. where() .. ")")
    expect(goany(13, 14), "and on to the west exit (" .. where() .. ")")
    shot("kjlink_tohjo_west_side")
    expect(pushwarp(KEY.DOWN) and at(C.MAP_ROUTE_27), "the west exit leads to Route 27 (" .. where() .. ")")
    -- The fisher by the door speaks up at the first step away from it.
    step(KEY.DOWN); wait(40)
    for _ = 1, 40 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(45)
    end
    expect(flag(C.FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER), "the fisher greets the player into JOHTO")
    expect(goany(0, 8), "Route 27: surfed west to New Bark Town's edge (" .. where() .. ")")
    cross(KEY.LEFT, C.MAP_NEW_BARK_TOWN, "and on into New Bark Town")
    shot("kjlink_new_bark")

    -- And back.
    expect(goany(19, 8), "New Bark: back at the east edge (" .. where() .. ")")
    cross(KEY.RIGHT, C.MAP_ROUTE_27, "east onto Route 27")
    expect(goany(26, 6), "Route 27: reached Tohjo Falls' west entrance (" .. where() .. ")")
    expect(pushwarp(KEY.UP) and at(C.MAP_TOHJO_FALLS), "and went in (" .. where() .. ")")
    expect(goany(10, 12), "Tohjo Falls: surfed to the foot of the west falls (" .. where() .. ")")
    face(KEY.UP)
    expect(climbwaterfall() and at(C.MAP_TOHJO_FALLS, 10, 7), "climbed the west falls (" .. where() .. ")")
    expect(goany(20, 5), "surfed east along the top to the east falls (" .. where() .. ")")
    expect(walk(KEY.DOWN, 5) == 5, "and went down the east falls (" .. where() .. ")")
    expect(goany(25, 14), "and on to the east exit (" .. where() .. ")")
    shot("kjlink_tohjo_back_east")
    expect(pushwarp(KEY.DOWN) and at(C.MAP_ROUTE_27), "the east exit leads to Route 27 (" .. where() .. ")")
    expect(goany(79, 10), "Route 27: reached the Route 26 edge (" .. where() .. ")")
    cross(KEY.RIGHT, C.MAP_ROUTE_26, "east onto Route 26")
    expect(goany(7, 6), "Route 26: walked north to the gate (" .. where() .. ")")
    expect(go(7, 5) and pushwarp(KEY.UP) and at(C.MAP_VICTORY_ROAD_GATE), "and into the League gate (" .. where() .. ")")
end)

