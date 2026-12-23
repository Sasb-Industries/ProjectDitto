-- The first ride up is also the first visit to the BATTLE FRONTIER: the FRONTIER PASS and SCOTT
-- come in the tower. Back to Johto; save; up again with no second scene; out into the Frontier and
-- back in by its own doors, where the reception gate does not replay.
MAX_FRAMES = 60 * 60 * 30
test(function()
    kbtwReady(true)
    warp(C.MAP_ROUTE_40_BATTLE_TOWER_GATE, 4, 5)
    shot("kbtw_ride_gate")
    walk(KEY.UP, 6); wait(60)
    expect(map() == C.MAP_BATTLE_TOWER_OUTSIDE, "through the gate; " .. where())
    warp(C.MAP_BATTLE_TOWER_OUTSIDE, 8, 11); shot("kbtw_ride_open")
    walk(KEY.UP, 2); wait(90)
    expect(map() == C.MAP_BATTLE_TOWER_1F, "the doors are open; " .. where())
    local heal = kbtwHeal()
    local said = kbtwRideUp("kbtw_ride_up")
    kbtwSaid(said, "BATTLE FRONTIER")
    expect(map() == C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, "in the Frontier's tower; " .. where())
    local scene, last, scott = {}, "", false
    for i = 1, 120 do
        wait(100)
        local m = keMessage():gsub("\n", " ")
        if m ~= last then
            last = m; scene[#scene + 1] = m; shot("kbtw_ride_first_" .. #scene)
        end
        if m:find("SCOTT", 1, true) then scott = true end
        if incontrol() then break end
        hold(KEY.A, 4)
    end
    local all = table.concat(scene, " / ")
    kbtwSaid(all, "first time here"); kbtwSaid(all, "FRONTIER PASS"); expect(scott, "SCOTT came")
    expect(flag(C.FLAG_SYS_FRONTIER_PASS), "has the pass")
    expect(flag(C.FLAG_LANDMARK_BATTLE_FRONTIER), "Frontier marked on the map")
    expect(var(C.VAR_HAS_ENTERED_BATTLE_FRONTIER) == 1, "the first visit is done")
    expect(at(C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 3, 4), "beside the guide; " .. where())
    expect(kbtwHeal() == heal, "heal location untouched")
    shot("kbtw_ride_arrived")
    press(KEY.START, 1, 60); shot("kbtw_ride_startmenu"); press(KEY.B, 1, 30)

    -- NO keeps the player; YES goes back
    face(KEY.UP); interact()
    kbtwRead("kbtw_ride_guide"); wait(60); press(KEY.B); kbtwRead(); dismiss()
    expect(map() == C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, "stayed")
    face(KEY.UP); interact(); kbtwRead(); wait(60); hold(KEY.A, 4)
    for _ = 1, 120 do wait(20); if map() == C.MAP_BATTLE_TOWER_1F then break end; hold(KEY.A, 2) end
    wait(150); shot("kbtw_ride_back")
    kbtwSaid(kbtwRead(), "Thanks for visiting"); dismiss(); wait(30)
    expect(at(C.MAP_BATTLE_TOWER_1F, 7, 7), "back in Johto; " .. where())
    kboxSave(); kboxReload("kbtw_ride_reload_johto")
    expect(at(C.MAP_BATTLE_TOWER_1F, 7, 7) and incontrol(), "continues at the desk; " .. where())
    walk(KEY.DOWN, 3); wait(90)
    expect(map() == C.MAP_BATTLE_TOWER_OUTSIDE, "walks out; " .. where())

    -- up again: no second scene
    kbtwRideUp()
    for _ = 1, 20 do wait(30); if incontrol() then break end end
    expect(incontrol() and at(C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 3, 4), "no scene again; " .. where())

    -- save here, reset, continue
    kboxSave("kbtw_ride_save"); kboxReload("kbtw_ride_reload")
    expect(at(C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 3, 4), "continues in the lobby; " .. where())
    wait(90); shot("kbtw_ride_reloaded")
    expect(incontrol() and objat(3, 3) ~= nil, "no scene, and the guide is there")

    -- out into the Frontier, then back in by the normal door
    expect(go(12, 8), "to the door; " .. where()); walk(KEY.DOWN, 3); wait(120)
    expect(map() == C.MAP_BATTLE_FRONTIER_OUTSIDE_EAST, "out in the Frontier; " .. where())
    shot("kbtw_ride_outside")
    walk(KEY.UP, 1); wait(120)
    expect(map() == C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, "back in; " .. where())
    shot("kbtw_ride_reentered")
    expect(objat(3, 3) ~= nil, "the guide is still there")

    warp(C.MAP_BATTLE_FRONTIER_RECEPTION_GATE, 4, 12)
    wait(200); shot("kbtw_ride_gate_after")
    expect(incontrol(), "the reception gate does not replay its scene")
end)
