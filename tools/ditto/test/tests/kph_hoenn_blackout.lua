-- Hoenn's respawn is unchanged: using Petalburg's center, then blacking out, wakes the
-- player at Petalburg, and the Kanto home respawn is never set by Hoenn play.
test(function()
    krlStart()
    warp(C.MAP_PETALBURG_CITY_POKEMON_CENTER_1F, 7, 8)
    wait(40)
    kphBlackout(300)
    shot("kph_hoenn_1_petalburg")
    expect(map() == C.MAP_PETALBURG_CITY, "woke at Petalburg (" .. where() .. ")")
    expect(not flag(C.FLAG_DITTO_SEA_LINK_VISITED), "no sea link flag")
end)
