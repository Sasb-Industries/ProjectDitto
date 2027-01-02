-- KANTO to JOHTO without WATERFALL is a dead end: nobody blocks the League gate, the attendant calls out
-- where the road ends, the ledges on Route 27 are gone, the falls cannot be climbed, a blackout out here
-- does not wake the player past them, and the way back is always open.
local function hometown()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    return (emu:read8(sb1 + 0x1C) << 8) | emu:read8(sb1 + 0x1D), C.MAP_PLAYERS_HOUSE_1F
end

local function cross(dir, mapConst, what)
    step(dir); wait(30)
    return expect(at(mapConst), what .. " (" .. where() .. ")")
end

test(function()
    newgame()
    repel(); kjtBeatAll()
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF)
    giveitem(C.ITEM_HM03)
    setflag(C.FLAG_BADGE05_GET) -- SURF, and no KANTO badge at all

    -- The gate: heading south, the attendant calls out once; nothing bars the way.
    warp(C.MAP_VICTORY_ROAD_GATE, 10, 9)
    step(KEY.DOWN)
    step(KEY.DOWN)
    wait(60)
    shot("kopt_gate_callout_1")
    hold(KEY.A, 4); wait(90)
    shot("kopt_gate_callout_2")
    dismiss()
    expect(hascontrol() and at(C.MAP_VICTORY_ROAD_GATE, 10, 11), "called out at the booth (" .. where() .. ")")
    face(KEY.LEFT); interact()
    wait(60)
    shot("kopt_gate_talk_1")
    hold(KEY.A, 4); wait(90)
    shot("kopt_gate_talk_2")
    expect(dismiss() > 0, "the attendant speaks across the counter")
    step(KEY.UP); step(KEY.DOWN)
    expect(hascontrol() and at(C.MAP_VICTORY_ROAD_GATE, 10, 11), "no second call this visit")
    expect(walk(KEY.DOWN, 5) == 5, "walked straight past (" .. where() .. ")")
    expect(go(10, 16) and pushwarp(KEY.DOWN) and at(C.MAP_ROUTE_26), "out onto Route 26 (" .. where() .. ")")

    -- West along Route 27 as far as the water goes.
    expect(goany(0, 100), "Route 26 walked south (" .. where() .. ")")
    cross(KEY.LEFT, C.MAP_ROUTE_27, "onto Route 27")
    -- The old ledges: cliff now, from the east and from above.
    warp(C.MAP_ROUTE_27, 31, 8)
    expect(not step(KEY.LEFT), "no way west off (31,8) (" .. where() .. ")")
    expect(not step(KEY.DOWN), "no way down at (31,8) (" .. where() .. ")")
    shot("kopt_route27_cliff")
    for x = 32, 35 do
        expect(step(KEY.RIGHT) and not step(KEY.DOWN), "no hop down at x=" .. x .. " (" .. where() .. ")")
    end
    expect(goany(36, 6) and pushwarp(KEY.UP) and at(C.MAP_TOHJO_FALLS), "into Tohjo Falls from the east (" .. where() .. ")")
    expect(goany(20, 10), "surfed to the foot of the east falls (" .. where() .. ")")
    walk(KEY.UP, 3); wait(60)
    expect(at(C.MAP_TOHJO_FALLS, 20, 10), "the falls carry the player back (" .. where() .. ")")
    face(KEY.UP); interact()
    wait(60)
    shot("kopt_falls_no_waterfall")
    dismiss()
    local home, house = hometown()
    expect(home ~= house, string.format("the respawn is not past the falls (%04x)", home))

    -- And back the way they came.
    expect(goany(25, 14) and pushwarp(KEY.DOWN) and at(C.MAP_ROUTE_27), "back out to Route 27 (" .. where() .. ")")
    expect(goany(79, 10), "back to the Route 26 edge (" .. where() .. ")")
    cross(KEY.RIGHT, C.MAP_ROUTE_26, "east onto Route 26")
    expect(goany(7, 5) and pushwarp(KEY.UP) and at(C.MAP_VICTORY_ROAD_GATE), "into the gate (" .. where() .. ")")
    expect(walk(KEY.UP, 3) >= 1 and hascontrol(), "heading north, no call (" .. where() .. ")")
    expect(go(17, 7) and pushwarp(KEY.DOWN) and at(C.MAP_ROUTE22), "and home to KANTO (" .. where() .. ")")
end)
