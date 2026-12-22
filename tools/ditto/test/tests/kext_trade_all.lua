-- The other eight Kanto trades, each done once with the requested species at a set level.
test(function()
    kextStart()
    local trades = {
        {C.MAP_CERULEAN_CITY_HOUSE3, 1, 2, 2, C.SPECIES_POLIWHIRL, C.SPECIES_JYNX, C.FLAG_KANTO_STORY_TRADE_ZYNX, "jynx", 2, 3},
        {C.MAP_UNDERGROUND_PATH_NORTH_ENTRANCE, 1, 5, 6, C.SPECIES_NIDORAN_M, C.SPECIES_NIDORAN_F, C.FLAG_KANTO_STORY_TRADE_MS_NIDO, "nido"},
        {C.MAP_VERMILION_CITY_HOUSE2, 1, 4, 4, C.SPECIES_SPEAROW, C.SPECIES_FARFETCHD, C.FLAG_KANTO_STORY_TRADE_CHDING, "farfetchd", 4, 5},
        {C.MAP_ROUTE11_EAST_ENTRANCE_2F, 1, 7, 3, C.SPECIES_NIDORINO, C.SPECIES_NIDORINA, C.FLAG_KANTO_STORY_TRADE_NINA, "nina"},
        {C.MAP_ROUTE18_EAST_ENTRANCE_2F, 1, 5, 3, C.SPECIES_GOLDUCK, C.SPECIES_LICKITUNG, C.FLAG_KANTO_STORY_TRADE_MARC, "lick", 4, 3},
        {C.MAP_CINNABAR_ISLAND_POKEMON_LAB_LOUNGE, 2, 4, 6, C.SPECIES_RAICHU, C.SPECIES_ELECTRODE, C.FLAG_KANTO_STORY_TRADE_ESPHERE, "electrode"},
        {C.MAP_CINNABAR_ISLAND_POKEMON_LAB_LOUNGE, 3, 10, 5, C.SPECIES_VENONAT, C.SPECIES_TANGELA, C.FLAG_KANTO_STORY_TRADE_TANGENY, "tangela"},
        {C.MAP_CINNABAR_ISLAND_POKEMON_LAB_EXPERIMENT_ROOM, 1, 11, 8, C.SPECIES_PONYTA, C.SPECIES_SEEL, C.FLAG_KANTO_STORY_TRADE_SEELOR, "seel", 11, 7},
    }
    givemon(C.SPECIES_MAGIKARP, 5) -- slot 2, replaced by each requested species in turn
    for i, t in ipairs(trades) do
        local m, id, x, y, want, give, fl, name = t[1], t[2], t[3], t[4], t[5], t[6], t[7], t[8]
        givemon(want, 20 + i)
        local slot = ja1PartyCount()
        expect(kextTalk(m, id, x, y, t[9], t[10]), "reached " .. name)
        expect(ja1UntilPartyMenu(), name .. " party menu")
        for _ = 1, slot - 1 do hold(KEY.DOWN, 4); wait(20) end
        hold(KEY.A, 4); wait(200)
        ja1Mash(nil, 300)
        local sp, lv = ja1Mon(slot)
        expect(sp == give and lv == 20 + i, name .. " received: " .. sp .. " lv " .. lv)
        expect(flag(fl), name .. " flag")
        if name == "jynx" then shot("kext_trade_6_" .. name) end
        cmd(7) -- clear party
        givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
        givemon(C.SPECIES_MAGIKARP, 5)
    end
end)
