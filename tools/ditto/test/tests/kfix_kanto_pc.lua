-- A Kanto Pokemon Center's PC keeps its own tile through on and off, and can be used again
-- (it used to turn into Hoenn's metatile number, another tile in Kanto's tileset).
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_VENUSAUR, 32)
    warp(C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F, 11, 2)
    face(KEY.UP)
    shot("kfix_pc_0_before")
    local before = tile(11, 1)
    for i = 1, 2 do
        hold(KEY.A, 4); wait(150)
        shot("kfix_pc_" .. i .. "_on")
        expect(not hascontrol(), "time " .. i .. ": the PC answers")
        expect(tile(11, 1) == 0x63, "time " .. i .. ": the screen is lit (" .. string.format("%x", (tile(11, 1))) .. ")")
        dismiss(); wait(60)
        expect(hascontrol(), "time " .. i .. ": and lets go")
        expect(tile(11, 1) == before and before == 0x62, "time " .. i .. ": the PC's own tile is back")
    end
    shot("kfix_pc_3_after")
end)
