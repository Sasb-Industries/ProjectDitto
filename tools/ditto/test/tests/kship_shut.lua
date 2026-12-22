-- Before the Hoenn league is beaten the S.S. AQUA is not sailing from either end.
test(function()
    kshipReady(false)
    warp(C.MAP_OLIVINE_PORT, 9, 15)
    walk(KEY.LEFT, 1) -- (8,15): the sailor at (7,15) stands in the way
    expect(walk(KEY.LEFT, 1) == 0, "the sailor blocks the way to the ship")
    face(KEY.LEFT); interact()
    kshipSaid(kshipRead("kship_shut_olivine"), "so you're not allowed in")
    expect(at(C.MAP_OLIVINE_PORT, 8, 15), "still on the quay; " .. where())

    warp(C.MAP_VERMILION_CITY, 23, 32)
    step(KEY.DOWN)
    local said = kshipRead("kship_shut_vermilion")
    expect(not said:find("AQUA", 1, true), "Vermilion says nothing about the S.S. AQUA: " .. said)
    kshipSaid(said, "Where do you want to sail")
    hold(KEY.B, 4); dismiss()
    expect(at(C.MAP_VERMILION_CITY), "still in Vermilion; " .. where())
    shot("kship_shut_end")
end)
