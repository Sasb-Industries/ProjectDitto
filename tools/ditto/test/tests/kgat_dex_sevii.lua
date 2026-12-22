-- The Pokedex area screen on the Sevii pages: dungeons, which the island maps do not draw, get a marker
-- (sSeviiDungeonCells). Murkrow lives only in the Lost Cave (page 45), Slugma on Mt. Ember (page 123) among
-- others. Screenshots kgat_dex_*.png.
test(function()
    newgame()
    kmenNationalDex()
    -- every region and Sevii page must have been visited to be on the screen
    for _, f in ipairs({C.FLAG_KANTO_VISITED_PALLET_TOWN, C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN, C.FLAG_KANTO_VISITED_ONE_ISLAND,
            C.FLAG_KANTO_VISITED_FOUR_ISLAND, C.FLAG_KANTO_VISITED_SIX_ISLAND}) do setflag(f) end
    givemon(C.SPECIES_MURKROW, 5)
    givemon(C.SPECIES_SLUGMA, 5)
    local pages = {"hoenn", "kanto", "johto", "sevii123", "sevii45", "sevii67"}
    for _, s in ipairs({{"murkrow", 198}, {"slugma", 218}}) do
        kmenDexArea(s[2], 198)
        for i = 1, 6 do
            shot("kgat_dex_" .. s[1] .. "_" .. pages[i])
            if (s[1] == "murkrow" and i == 5) or (s[1] == "slugma" and i == 4) then
                for f = 1, 6 do wait(11); shot("kgat_dex_blink_" .. s[1] .. "_" .. f) end
            end
            press(KEY.DOWN, 1, 150)
        end
        kmenDexClose()
        expect(hascontrol(), s[1] .. ": back in the field")
    end
    -- standing on an island, the screen opens on that island's page
    warp(C.MAP_FIVE_ISLAND, 12, 12); wait(60)
    kmenDexArea(198, 198)
    shot("kgat_dex_murkrow_from_five_island")
    kmenDexClose()
    expect(hascontrol(), "back in the field on Five Island")
end)
