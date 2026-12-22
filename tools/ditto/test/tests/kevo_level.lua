-- Kadabra and Haunter evolve at 42, Graveler and Machoke at 38, not one level below.
-- Also: Slowpoke still evolves into Slowbro at 37.
test(function()
    newgame()
    local cases = {
        {"kadabra", C.SPECIES_KADABRA, C.SPECIES_ALAKAZAM, 42},
        {"haunter", C.SPECIES_HAUNTER, C.SPECIES_GENGAR, 42},
        {"graveler", C.SPECIES_GRAVELER, C.SPECIES_GOLEM, 38},
        {"machoke", C.SPECIES_MACHOKE, C.SPECIES_MACHAMP, 38},
        {"slowpoke", C.SPECIES_SLOWPOKE, C.SPECIES_SLOWBRO, 37},
    }
    for _, c in ipairs(cases) do
        local name, from, to, lv = c[1], c[2], c[3], c[4]
        kevoFresh()
        givemon(from, lv - 2)
        for _, step in ipairs({{lv - 1, from}, {lv, to}}) do
            giveitem(C.ITEM_RARE_CANDY, 1)
            kevoUse(C.ITEM_RARE_CANDY)
            kevoPick(1)
            kevoFinish(name .. "_" .. step[1])
            local m = kitmMon(0)
            expect(m.level == step[1] and m.species == step[2],
                   name .. " at " .. step[1] .. ": species " .. m.species .. " level " .. m.level)
        end
    end
end)
