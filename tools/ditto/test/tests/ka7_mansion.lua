-- Area 7, the Pokemon Mansion statue switches: 1F's statue at (5,5) toggles barriers on every
-- floor (one flag); each floor redraws them on load; declining changes nothing.
local FLOOR, BARRIER = 0x285, 0x2F8

test(function()
    ka7Start(1)
    warp(C.MAP_POKEMON_MANSION_1F, 5, 8)
    expect(tile(22, 10) == BARRIER, "barrier closed at (22,10) before the switch; tile " .. tile(22, 10))
    expect(tile(31, 18) == FLOOR, "floor open at (31,18) before the switch; tile " .. tile(31, 18))
    expect(go(5, 6), "next to the statue " .. where())
    step(KEY.UP)
    -- say no first
    interact(); ka7Answer(false); wait(80); dismiss()
    expect(not flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "NO leaves the switch off")
    expect(tile(22, 10) == BARRIER, "and the barrier closed")
    shot("ka7_mansion_1_statue_prompt")
    -- press it
    ka7UseSwitch(true)
    expect(flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "YES turns the switch on")
    expect(tile(22, 10) == FLOOR, "(22,10) is floor now; tile " .. tile(22, 10))
    expect(tile(31, 18) == BARRIER, "(31,18) is a barrier now; tile " .. tile(31, 18))
    local _, coll = tile(22, 10)
    expect(coll == 0, "floor is walkable")
    local _, coll2 = tile(31, 18)
    expect(coll2 ~= 0, "barrier is solid")
    shot("ka7_mansion_2_pressed")

    -- the other floors redraw on load
    warp(C.MAP_POKEMON_MANSION_2F, 6, 15)
    expect(tile(24, 14) == FLOOR, "2F (24,14) is floor with the switch on; tile " .. tile(24, 14))
    warp(C.MAP_POKEMON_MANSION_1F, 5, 8)
    expect(tile(22, 10) == FLOOR, "1F redraws on load")

    -- pressing again resets it
    expect(go(5, 6), "back at the statue " .. where())
    step(KEY.UP)
    ka7UseSwitch(true)
    expect(not flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "the second press turns it off")
    expect(tile(22, 10) == BARRIER, "and the barrier is back")

    -- the statues on the other floors work too
    warp(C.MAP_POKEMON_MANSION_B1F, 27, 6)
    step(KEY.UP)
    ka7UseSwitch(true)
    expect(flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "B1F's statue turns it on")
end)
