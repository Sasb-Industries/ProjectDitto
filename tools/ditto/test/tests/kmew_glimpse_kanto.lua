-- The truck at Vermilion, after the S.S. ANNE has sailed: the sailor lets the player look around,
-- and surfing round from the pier finds Mew. Screenshots: kmew_truck_*.png.
test(function()
    kmewReady(false, 12)
    setflag(C.FLAG_KANTO_GOT_SS_TICKET)
    giveitem(C.ITEM_SS_TICKET)
    setvar(C.VAR_KANTO_STORY_VERMILION_SCENE, 3)
    setflag(C.FLAG_KANTO_HIDE_SS_ANNE)
    warp(C.MAP_VERMILION_CITY, 22, 31)
    step(KEY.DOWN); step(KEY.DOWN); wait(100)
    for i = 1, 6 do
        shot("kmew_truck_sailor_" .. i)
        hold(KEY.A, 4); wait(170)
        if hascontrol() then break end
    end
    expect(hascontrol() and var(C.VAR_KANTO_STORY_VERMILION_TICKET) == 1, "the sailor lets them look")
    step(KEY.DOWN)
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_SSANNE_EXTERIOR), "on the pier; " .. where())
    shot("kmew_truck_pier")
    -- the gangplank door is shut
    go(32, 13); step(KEY.DOWN); wait(60)
    expect(at(C.MAP_SSANNE_EXTERIOR, 32, 13), "no way into the departed ship; " .. where())
    shot("kmew_truck_gangplank")
    expect(go(32, 9), "up the pier")
    expect(goany(52, 5) or goany(50, 5), "to below the truck pier; " .. where())
    shot("kmew_truck_water")
    step(KEY.UP) -- off the water onto the pier
    expect(not surfing(), "on the pier")
    step(KEY.RIGHT)
    for i = 1, 14 do shot("kmew_truck_" .. string.format("%02d", i)); wait(20) end
    for _ = 1, 40 do if hascontrol() then break end wait(20) end
    expect(flag(C.FLAG_DITTO_MEW_SEEN_KANTO) and hascontrol(), "seen by the truck; " .. where())
    shot("kmew_truck_after")
    -- back again: nothing more, and the way home works
    local x, y = pos()
    step(KEY.DOWN); step(KEY.UP); wait(60)
    expect(hascontrol(), "not again")
    expect(goany(33, 9), "back to the pier; " .. where())
    expect(go(32, 6), "up to the city end")
    step(KEY.UP); pushwarp(KEY.UP)
    expect(at(C.MAP_VERMILION_CITY), "back in the city; " .. where())
    -- once seen, the sailor no longer offers
    step(KEY.UP); wait(30)
    step(KEY.UP); wait(30)
    step(KEY.DOWN); step(KEY.DOWN); wait(100)
    dismiss(20); wait(60)
    shot("kmew_truck_sailor_after")
    local px, py = pos()
    expect(py <= 33 and var(C.VAR_KANTO_STORY_VERMILION_TICKET) == 0, "turned back (" .. px .. "," .. py .. ")")
end)
