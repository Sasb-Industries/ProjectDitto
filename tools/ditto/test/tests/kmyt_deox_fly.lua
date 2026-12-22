-- The maze cannot strand the player: Fly works from it, on the Sevii map, back to Seven Island.
test(function()
    newgame()
    kmapFlyKit()
    givemon(C.SPECIES_LAPRAS, 80, C.MOVE_SURF)
    warp(C.MAP_SEVEN_ISLAND, 12, 4)
    warp(C.MAP_SEVEN_ISLAND_BIRTH_SEA, 11, 11)
    kmapOpenFly()
    shot("kmyt_fly_map")
    press(KEY.A, 1, 90)
    for _ = 1, 40 do
        wait(60)
        if map() == C.MAP_SEVEN_ISLAND and hascontrol() then break end
        hold(KEY.A, 4)
    end
    expect(map() == C.MAP_SEVEN_ISLAND, "flew to Seven Island (" .. where() .. ")")
end)
