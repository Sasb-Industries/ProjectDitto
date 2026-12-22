-- The way back: the sailor takes the player to Lilycove with no Lati in the party, and a blackout on
-- the island wakes the player at the last Pokemon Center, from where the lookout works again.
test(function()
    kmytReady(C.SPECIES_WURMPLE, C.MOVE_TACKLE)
    kmytCaughtRoamer()
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 7, 4)
    cmd(7)
    givemon(C.SPECIES_LATIOS, 2, C.MOVE_PSYCHIC)
    kmytLookout(true)
    expect(map() == C.MAP_SOUTHERN_ISLAND_EXTERIOR, "arrived")
    kmytToLati()
    for _ = 1, 40 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(60)
        hold(KEY.A, 4); wait(60)
    end
    expect(kmytToField(), "blacked out")
    expect(map() ~= C.MAP_SOUTHERN_ISLAND_INTERIOR, "woke elsewhere (" .. where() .. ")")
    shot("kmyt_blackout")
    kmytLookout(true)
    expect(at(C.MAP_SOUTHERN_ISLAND_EXTERIOR, 13, 22), "flew again")
    cmd(7)
    givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_EXTREME_SPEED)
    expect(go(13, 22), "dock")
    face(KEY.DOWN); interact(); wait(150)
    shot("kmyt_sailor")
    hold(KEY.A, 4); wait(150); hold(KEY.A, 4)
    for _ = 1, 40 do
        wait(30)
        if map() == C.MAP_LILYCOVE_CITY_HARBOR and hascontrol() then break end
        hold(KEY.A, 4)
    end
    expect(map() == C.MAP_LILYCOVE_CITY_HARBOR, "sailed to Lilycove (" .. where() .. ")")
end)
