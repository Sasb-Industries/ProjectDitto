-- Once a Kanto POKéMON CENTER is used, a blackout wakes the player there, not at home,
-- and returning through Tidal Isle does not put the respawn back to the house.
test(function()
    krlStart()
    kphArrive()
    warp(C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F, 7, 8)
    wait(40)
    kphBlackout(300)
    shot("kph_center_1_wake")
    expect(map() == C.MAP_VIRIDIAN_CITY, "woke at Viridian (" .. where() .. ")")
    expect(keHp(1) > 0, "healed")
    wait(30)
    -- cross the sea link again: the respawn stays Viridian
    kphArrive()
    kphBlackout(300)
    shot("kph_center_2_again")
    expect(map() == C.MAP_VIRIDIAN_CITY, "still Viridian after another arrival (" .. where() .. ")")
end)
