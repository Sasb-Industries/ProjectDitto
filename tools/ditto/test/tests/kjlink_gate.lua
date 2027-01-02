-- The Kanto-Johto link at the League gate: Route 22's gatehouse doorway into
-- VictoryRoadGate, the attendant who warns of Tohjo Falls (nobody bars the way to Johto), the Mt.
-- Silver guard, the sealed north door, the south door to Route 26 and the east exit back to Route 22.
test(function()
    newgame()
    repel(); givemon(C.SPECIES_LAPRAS, 100) -- Johto's wild Pokemon are imported: a repel only works against a stronger lead
    -- Route 22's gatehouse doorway at (7,17) is a west arrow warp.
    warp(C.MAP_ROUTE22, 9, 17)
    shot("kjlink_route22_gatehouse")
    expect(go(7, 17), "walked onto the gatehouse doorway (" .. where() .. ")")
    expect(pushwarp(KEY.LEFT) and at(C.MAP_VICTORY_ROAD_GATE) and hascontrol(), "pressing LEFT on it leads into the League gate (" .. where() .. ")")
    shot("kjlink_gate_arrived")

    -- Nobody bars the way into Johto: the attendant behind the counter only warns about the falls.
    expect(go(10, 10), "walked down the corridor (" .. where() .. ")")
    step(KEY.DOWN); wait(60)
    shot("kjlink_attendant_calls")
    expect(dismiss() > 0 and hascontrol(), "heading south without HM07, the attendant calls out")
    face(KEY.LEFT); interact()
    shot("kjlink_attendant_talk")
    expect(dismiss() > 0, "and speaks across the counter")
    expect(go(10, 16), "the way south is open with no badge at all (" .. where() .. ")")

    -- The Mt. Silver guard blocks the way to Route 28.
    expect(go(4, 5), "walked to the Mt. Silver guard (" .. where() .. ")")
    face(KEY.LEFT); interact()
    shot("kjlink_mt_silver_guard")
    expect(dismiss() > 0, "the Mt. Silver guard speaks")
    expect(walk(KEY.LEFT, 4) == 0 and at(C.MAP_VICTORY_ROAD_GATE, 4, 5), "and the way to Route 28's door is shut (" .. where() .. ")")

    -- The sealed north door: neither warps nor lets the player through; its sign reads.
    for _, x in ipairs({9, 10}) do
        expect(go(x, 1), "walked below the north door at x=" .. x .. " (" .. where() .. ")")
        local moved = step(KEY.UP)
        expect(not moved and at(C.MAP_VICTORY_ROAD_GATE, x, 1), "the north door at x=" .. x .. " does not open (" .. where() .. ")")
        interact()
        if x == 9 then shot("kjlink_sealed_door_sign") end
        expect(dismiss() > 0, "its sign reads")
    end

    expect(go(10, 16), "back to the south door (" .. where() .. ")")

    -- The south door leads to Route 26 and back.
    expect(pushwarp(KEY.DOWN) and at(C.MAP_ROUTE_26) and hascontrol(), "the south door leads to Route 26 (" .. where() .. ")")
    shot("kjlink_route26_arrived")
    local x26, y26 = pos()
    expect(x26 == 7 and (y26 == 5 or y26 == 6), "at Route 26 (7,5) or the step below it (" .. where() .. ")")
    expect(go(7, 5) and pushwarp(KEY.UP) and at(C.MAP_VICTORY_ROAD_GATE) and hascontrol(), "and Route 26's door leads back into the gate (" .. where() .. ")")
    shot("kjlink_gate_from_route26")

    -- Northward the corridor is clear too.
    expect(go(10, 12) and go(10, 10), "walked north past the booth (" .. where() .. ")")

    -- The east room's exit mat (17,7)/(18,7) lies against its south wall, as in Crystal,
    -- and returns to Route 22 at the gatehouse doorway.
    expect(go(17, 7), "walked to the east exit (" .. where() .. ")")
    expect(pushwarp(KEY.DOWN) and at(C.MAP_ROUTE22) and hascontrol(), "the east exit leads back to Route 22 (" .. where() .. ")")
    local rx, ry = pos()
    expect(ry == 17 and (rx == 7 or rx == 8), "beside the gatehouse doorway (" .. where() .. ")")
    shot("kjlink_route22_back")
end)
