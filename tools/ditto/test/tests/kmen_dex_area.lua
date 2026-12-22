-- The Pokedex area screen: every region's map (UP and DOWN), the glows and markers, and the
-- MORN / DAY / NIGHT signs. Screenshots: kmen_dex_<species>_<region>.png.
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end

test(function()
    newgame()
    kmenNationalDex()
    -- every region and Sevii page must have been visited to be on the screen
    for _, f in ipairs({C.FLAG_KANTO_VISITED_PALLET_TOWN, C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN, C.FLAG_KANTO_VISITED_ONE_ISLAND,
            C.FLAG_KANTO_VISITED_FOUR_ISLAND, C.FLAG_KANTO_VISITED_SIX_ISLAND}) do setflag(f) end
    local species = {
        {"rattata", C.SPECIES_RATTATA, 19}, {"zubat", C.SPECIES_ZUBAT, 41},
        {"hoothoot", C.SPECIES_HOOTHOOT, 163}, {"mew", C.SPECIES_MEW, 151},
    }
    for _, s in ipairs(species) do givemon(s[2], 5) end
    local regions = {"hoenn", "kanto", "johto"}
    for _, s in ipairs(species) do
        kmenDexArea(s[3], 19)
        for i = 1, 3 do
            shot("kmen_dex_" .. s[1] .. "_" .. regions[i])
            press(KEY.DOWN, 1, 150)
        end
        shot("kmen_dex_" .. s[1] .. "_wrapped")
        press(KEY.UP, 1, 150)
        shot("kmen_dex_" .. s[1] .. "_up")
        kmenDexClose()
        expect(hascontrol(), s[1] .. ": back in the field (" .. string.format("%x", cb2()) .. ")")
    end
    -- From Kanto the screen opens on Kanto's map, with the player's head on it.
    warp(C.MAP_PALLET_TOWN, 9, 9); wait(60)
    kmenDexArea(19, 19)
    shot("kmen_dex_rattata_from_pallet")
    press(KEY.RIGHT, 1, 150)          -- on to the CRY page
    shot("kmen_dex_cry_after_area")
    kmenDexClose()
    expect(hascontrol(), "back in the field from the cry page")
end)
