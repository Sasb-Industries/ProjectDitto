-- Legacy part 3 and 4: base stats and abilities as they are in the ROM.
test(function()
    newgame()
    local function info(species) return sym("gSpeciesInfo") + species * 28 end
    local function row(species) -- HP, Atk, Def, Speed, SpAtk, SpDef
        local t = {}
        for i = 0, 5 do t[i + 1] = emu:read8(info(species) + i) end
        return table.concat(t, " ")
    end
    local function abilities(species) return emu:read8(info(species) + 22), emu:read8(info(species) + 23) end
    for _, c in ipairs({{C.SPECIES_EKANS, "40 65 44 60 40 54"}, {C.SPECIES_YANMA, "75 105 65 95 65 45"},
                        {C.SPECIES_AGGRON, "90 110 180 30 60 60"}, {C.SPECIES_CHIMECHO, "75 50 80 65 95 90"}}) do
        expect(row(c[1]) == c[2], "species " .. c[1] .. " stats " .. row(c[1]))
    end
    for _, c in ipairs({{C.SPECIES_SNORUNT, C.ABILITY_INNER_FOCUS, C.ABILITY_INNER_FOCUS},
                        {C.SPECIES_GLALIE, C.ABILITY_LEVITATE, C.ABILITY_INTIMIDATE},
                        {C.SPECIES_MEOWTH, C.ABILITY_PICKUP, C.ABILITY_HUSTLE}}) do
        local a, b = abilities(c[1])
        expect(a == c[2] and b == c[3], "species " .. c[1] .. " abilities " .. a .. " " .. b)
    end
end)
