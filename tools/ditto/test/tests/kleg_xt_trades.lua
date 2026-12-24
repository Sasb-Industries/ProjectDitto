-- Hoenn's three in-game trades with Emerald Legacy's Pokemon.
test(function()
    kextStart()
    givemon(C.SPECIES_MAGIKARP, 5)
    local trades = {
        {C.MAP_RUSTBORO_CITY_HOUSE1, 1, 6, 4, C.SPECIES_SHROOMISH, C.SPECIES_NUMEL, C.FLAG_RUSTBORO_NPC_TRADE_COMPLETED, "numel"},
        {C.MAP_FORTREE_CITY_HOUSE1, 1, 1, 3, C.SPECIES_WHISMUR, C.SPECIES_SNORUNT, C.FLAG_FORTREE_NPC_TRADE_COMPLETED, "snorunt"},
        {C.MAP_PACIFIDLOG_TOWN_HOUSE3, 2, 4, 2, C.SPECIES_RELICANTH, C.SPECIES_BAGON, C.FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED, "bagon"},
    }
    for i, t in ipairs(trades) do
        local name = t[8]
        givemon(t[5], 20 + i)
        local slot = ja1PartyCount()
        expect(kextTalk(t[1], t[2], t[3], t[4]), "reached " .. name)
        shot("kleg_xt_trade_" .. name)
        expect(ja1UntilPartyMenu(), name .. " party menu")
        for _ = 1, slot - 1 do hold(KEY.DOWN, 4); wait(20) end
        hold(KEY.A, 4); wait(200)
        ja1Mash(nil, 300)
        local sp, lv = ja1Mon(slot)
        expect(sp == t[6] and lv == 20 + i, name .. " received: " .. sp .. " lv " .. lv)
        expect(flag(t[7]), name .. " flag")
        interact(); shot("kleg_xt_traded_" .. name); dismiss()
        cmd(7); givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT); givemon(C.SPECIES_MAGIKARP, 5)
    end
end)
