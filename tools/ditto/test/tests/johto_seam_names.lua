-- New Bark Town's east edge: surfing across the connection into Route 27. Also the map-name
-- pop-ups on entering Johto places by connection and through doors.
test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF)
    giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE05_GET)

    warp(C.MAP_NEW_BARK_TOWN, 17, 7)
    expect(startsurf(KEY.RIGHT), "surfing off New Bark's east shore (" .. where() .. ")")
    walk(KEY.RIGHT, 1)
    local crossed = pushuntilmap(KEY.RIGHT, 60)
    wait(60)
    shot("johto_name_route27_connection")
    expect(crossed and at(C.MAP_ROUTE_27, 0, 7) and surfing(), "surfing east crosses into Route 27 at (0,7) (" .. where() .. ")")
    expect(step(KEY.RIGHT) and at(C.MAP_ROUTE_27, 1, 7), "and keeps going (" .. where() .. ")")
    expect(step(KEY.LEFT) and step(KEY.LEFT) and at(C.MAP_NEW_BARK_TOWN, 19, 7), "and back west into New Bark (" .. where() .. ")")
    wait(60)
    shot("johto_name_newbark_connection")

    -- A town after leaving a building, and a dungeon entered through its door.
    warp(C.MAP_VIOLET_CITY, 23, 6)
    local inTower = pushuntilmap(KEY.UP, 120) and waitmap(C.MAP_SPROUT_TOWER_1F, 200)
    wait(40); shot("johto_name_sprout_tower_a")
    wait(40); shot("johto_name_sprout_tower")
    expect(inTower, "Sprout Tower's door leads in (" .. where() .. ")")
    wait(60)
    local outTower = pushuntilmap(KEY.DOWN, 120) and waitmap(C.MAP_VIOLET_CITY, 200)
    wait(40); shot("johto_name_violet_from_door_a")
    wait(40); shot("johto_name_violet_from_door_b")
    wait(40); shot("johto_name_violet_from_door")
    expect(outTower and at(C.MAP_VIOLET_CITY), "and back out into Violet City (" .. where() .. ")")
end)
