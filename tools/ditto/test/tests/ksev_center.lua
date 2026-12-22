-- The One Island Pokemon Center: in by its door, the nurse heals, and out again.
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 80, C.MOVE_SURF)
    ksevHurt()
    expect(enterdoor(C.MAP_ONE_ISLAND, 14, 5, C.MAP_ONE_ISLAND_POKEMON_CENTER_1F),
        "walked into the One Island Center (" .. where() .. ")")
    shot("ksev_center")
    expect(go(5, 4), "reached the counter (" .. where() .. ")")
    face(KEY.UP); interact()
    for _ = 1, 40 do
        local hp, max = ksevHP()
        if hp == max then break end
        press(KEY.A, 1, 50)
    end
    local hp, max = ksevHP()
    expect(hp == max and max > 1, "the nurse healed the party (" .. hp .. "/" .. max .. ")")
    dismiss()
    expect(leavesouth(9, 9) and at(C.MAP_ONE_ISLAND), "left the Center (" .. where() .. ")")
end)
