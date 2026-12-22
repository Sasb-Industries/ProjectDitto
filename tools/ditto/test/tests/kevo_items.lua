-- The six trade items (and the Water Stone) used on a Pokemon like a stone: wrong Pokemon,
-- cancel, then the right one.
test(function()
    newgame()
    local cases = {
        {"slowking", C.ITEM_KINGS_ROCK, C.SPECIES_SLOWPOKE, C.SPECIES_SLOWKING},
        {"politoed", C.ITEM_KINGS_ROCK, C.SPECIES_POLIWHIRL, C.SPECIES_POLITOED},
        {"steelix", C.ITEM_METAL_COAT, C.SPECIES_ONIX, C.SPECIES_STEELIX},
        {"scizor", C.ITEM_METAL_COAT, C.SPECIES_SCYTHER, C.SPECIES_SCIZOR},
        {"kingdra", C.ITEM_DRAGON_SCALE, C.SPECIES_SEADRA, C.SPECIES_KINGDRA},
        {"porygon2", C.ITEM_UP_GRADE, C.SPECIES_PORYGON, C.SPECIES_PORYGON2},
        {"huntail", C.ITEM_DEEP_SEA_TOOTH, C.SPECIES_CLAMPERL, C.SPECIES_HUNTAIL},
        {"gorebyss", C.ITEM_DEEP_SEA_SCALE, C.SPECIES_CLAMPERL, C.SPECIES_GOREBYSS},
        {"poliwrath", C.ITEM_WATER_STONE, C.SPECIES_POLIWHIRL, C.SPECIES_POLIWRATH},
    }
    for _, c in ipairs(cases) do
        local name, item, from, to = c[1], c[2], c[3], c[4]
        kevoFresh()
        givemon(C.SPECIES_ZIGZAGOON, 20)
        givemon(from, 30)
        giveitem(item, 1)

        kevoUse(item)
        shot(name .. "_party")       -- NO USE on Zigzagoon, a normal entry on the right one
        kevoPick(1)
        shot(name .. "_wrong")       -- "It won't have any effect."
        kevoBack()
        expect(kitmCount("items", item) == 1 and kitmMon(0).species == C.SPECIES_ZIGZAGOON,
               name .. ": wrong Pokemon keeps the item")

        kevoUse(item)
        press(KEY.B, 1, 120)         -- cancel at the party menu
        shot(name .. "_cancel")
        kevoBack()
        expect(kitmCount("items", item) == 1 and kitmMon(1).species == from, name .. ": cancelled")

        kevoUse(item)
        kevoPick(2)
        kevoFinish(name)
        local m = kitmMon(1)
        expect(m.species == to, name .. ": evolved, species " .. m.species)
        expect(kitmCount("items", item) == 0, name .. ": item used up")
    end
end)
