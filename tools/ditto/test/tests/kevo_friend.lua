-- The friendship evolutions are by level: not one below (even at friendship 255), yes at the
-- level. B stops it, and one already past the level evolves at its next level-up.
test(function()
    newgame()
    local function candy(tag)
        giveitem(C.ITEM_RARE_CANDY, 1)
        kevoUse(C.ITEM_RARE_CANDY)
        kevoPick(1)
        kevoFinish(tag, 120)
        return kitmMon(0)
    end
    local cases = {
        {"pichu", C.SPECIES_PICHU, C.SPECIES_PIKACHU, 15},
        {"cleffa", C.SPECIES_CLEFFA, C.SPECIES_CLEFAIRY, 15},
        {"igglybuff", C.SPECIES_IGGLYBUFF, C.SPECIES_JIGGLYPUFF, 15},
        {"azurill", C.SPECIES_AZURILL, C.SPECIES_MARILL, 15},
        {"togepi", C.SPECIES_TOGEPI, C.SPECIES_TOGETIC, 20},
        {"golbat", C.SPECIES_GOLBAT, C.SPECIES_CROBAT, 36},
        {"chansey", C.SPECIES_CHANSEY, C.SPECIES_BLISSEY, 40},
    }
    for _, c in ipairs(cases) do
        local name, from, to, lv = c[1], c[2], c[3], c[4]
        kevoFresh()
        givemon(from, lv - 2, C.MOVE_SPLASH)
        ksltFriend()
        local m = candy(name .. "_below")
        expect(m.level == lv - 1 and m.species == from, name .. " at " .. (lv - 1) .. ": species " .. m.species)
        m = candy(name)
        expect(m.level == lv and m.species == to, name .. " at " .. lv .. ": species " .. m.species)
    end

    kevoFresh()
    givemon(C.SPECIES_CHANSEY, 50, C.MOVE_SPLASH)
    giveitem(C.ITEM_RARE_CANDY, 1)
    kevoUse(C.ITEM_RARE_CANDY)
    kevoPick(1)
    for _ = 1, 30 do hold(KEY.B, 4); wait(40) end
    for _ = 1, 10 do hold(KEY.A, 4); wait(40) end
    kevoBack()
    local m = kitmMon(0)
    expect(m.level == 51 and m.species == C.SPECIES_CHANSEY, "B stops it: species " .. m.species)
    m = candy("chansey52")
    expect(m.level == 52 and m.species == C.SPECIES_BLISSEY, "next level-up: species " .. m.species)
end)
