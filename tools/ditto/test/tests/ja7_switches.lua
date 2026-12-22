-- The switch room, played: Crystal's solution (switch 3, 2, 1) opens the way to the warehouse; the
-- state holds until the Underground or the warehouse is entered, which resets it.
test(function()
    ja7Takeover()
    setvar(C.VAR_JOHTO_A7_UNDERGROUND_RIVAL, 1)
    local M = C.MAP_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES
    warp(M, 23, 4)
    shot("ja7_sw_start")
    expect(not ja7Reach(22, 11), "no way to the warehouse at first")
    ja7Switch(2, 2)
    shot("ja7_sw_3")
    expect(flag(C.FLAG_JOHTO_A7_SWITCH_3) and var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 3, "switch 3 on")
    ja7Switch(10, 2)
    shot("ja7_sw_32")
    expect(var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 5, "position 5")
    ja7Switch(16, 2)
    shot("ja7_sw_321")
    expect(var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 6, "position 6")
    expect(go(22, 11), "the way to the warehouse is open (" .. where() .. ")")
    shot("ja7_sw_door")
    step(KEY.UP); wait(90)
    expect(map() == C.MAP_GOLDENROD_UNDERGROUND_WAREHOUSE, "in the warehouse")
    expect(not flag(C.FLAG_JOHTO_A7_SWITCH_1) and var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 0, "reset on entering")
    step(KEY.DOWN); step(KEY.DOWN); wait(90)
    if map() ~= M then warp(M, 22, 11) end
    shot("ja7_sw_back")
    expect(not ja7Reach(23, 4), "shutters back: the corridor is closed from here")
    -- the emergency switch (right room) lets the player out
    ja7Switch(20, 12)
    shot("ja7_sw_emergency")
    expect(flag(C.FLAG_JOHTO_A7_EMERGENCY_SWITCH) and var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 6, "emergency: 7 then 6")
    expect(go(23, 4), "back out to the entrance (" .. where() .. ")")
    -- toggling off walks the byte down
    ja7Switch(16, 2)
    expect(var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 5, "6 - 1")
    -- leaving for the Underground resets everything
    warp(C.MAP_GOLDENROD_UNDERGROUND, 22, 28)
    expect(var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 0 and not flag(C.FLAG_JOHTO_A7_EMERGENCY_SWITCH), "reset")
end)
