-- The Pokedex area screen shows the crossing: Relicanth's marker in Hoenn (the Hall), Seel's in
-- both Hoenn and Kanto (the last room is on Route 21).
-- markers and glows blink, so take a few pictures of each
local function look(name) for i = 1, 4 do shot("kcross_area_seel_" .. name .. i); wait(23) end end
test(function()
    newgame()
    kmenNationalDex()
    setflag(C.FLAG_KANTO_VISITED_PALLET_TOWN)
    givemon(C.SPECIES_SEEL, 5)
    kmenDexArea(86, 19)
    local n = emu:read32(sym("sPokedexAreaScreen"))
    expect(n ~= 0, "the area screen is open")
    look("hoenn")
    press(KEY.DOWN, 1, 150); look("kanto")
    kmenDexClose()
    warp(C.MAP_TIDAL_HOLLOW_WEST, 23, 15); wait(60)
    kmenDexArea(86, 19); look("from_west")
    kmenDexClose()
    expect(hascontrol(), "back in the field")
end)
