-- Before the HOENN LEAGUE is beaten: the doors are closed, the step in front of them turns the
-- player back, the people say Crystal's before-opening lines, and the receptionist takes no one up.
test(function()
    kbtwReady(false)
    warp(C.MAP_ROUTE_40_BATTLE_TOWER_GATE, 7, 6)
    shot("kbtw_closed_gate")
    for _, o in ipairs({{7, 4, KEY.DOWN}, {6, 5, KEY.RIGHT}, {7, 6, KEY.UP}}) do
        warp(C.MAP_ROUTE_40_BATTLE_TOWER_GATE, o[1], o[2]); face(o[3]); interact()
        if not incontrol() then break end
    end
    kbtwSaid(kbtwRead("kbtw_closed_twin"), "can't go in yet"); dismiss()

    warp(C.MAP_BATTLE_TOWER_OUTSIDE, 8, 13)
    shot("kbtw_closed_outside")
    walk(KEY.UP, 3)
    wait(60); shot("kbtw_closed_doors")
    kbtwSaid(kbtwRead(), "doors are closed"); dismiss(); wait(60)
    expect(at(C.MAP_BATTLE_TOWER_OUTSIDE, 8, 11), "turned back; " .. where())
    walk(KEY.RIGHT, 1); walk(KEY.UP, 1); wait(60)
    kbtwSaid(kbtwRead(), "doors are closed"); dismiss(); wait(60)
    expect(at(C.MAP_BATTLE_TOWER_OUTSIDE, 9, 11), "turned back at the other door; " .. where())

    warp(C.MAP_BATTLE_TOWER_OUTSIDE, 10, 11); face(KEY.UP); interact()
    local s = kbtwRead("kbtw_closed_sign"); kbtwSaid(s, "BATTLE TOWER")
    expect(not s:find("Ultimate", 1, true), "no challenge line yet"); dismiss()
    warp(C.MAP_BATTLE_TOWER_OUTSIDE, 6, 13); face(KEY.UP); interact()
    kbtwSaid(kbtwRead("kbtw_closed_youngster"), "neck"); dismiss()

    warp(C.MAP_BATTLE_TOWER_1F, 7, 7); face(KEY.UP); interact()
    kbtwSaid(kbtwRead("kbtw_closed_recept"), "doors are closed"); dismiss(); wait(60)
    expect(at(C.MAP_BATTLE_TOWER_1F, 7, 7), "stayed; " .. where())

    -- and the Frontier tower has no way to Johto for a player who never rode from there
    warp(C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 3, 5)
    wait(60); shot("kbtw_closed_frontier_lobby")
    expect(objat(3, 3) == nil, "no Johto guide")
end)
