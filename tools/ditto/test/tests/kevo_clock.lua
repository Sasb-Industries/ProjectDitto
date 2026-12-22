-- EEVEE evolves at Lv 30, not below: ESPEON in the morning or day (4:00-17:59), UMBREON at
-- night (18:00-3:59). Friendship (255 here) does nothing under 30. The stones still work.
test(function()
    newgame()
    local function candy(tag)
        giveitem(C.ITEM_RARE_CANDY, 1)
        kevoUse(C.ITEM_RARE_CANDY)
        kevoPick(1)
        kevoFinish(tag, 120)
        return kitmMon(0)
    end
    for _, c in ipairs({{3, C.SPECIES_UMBREON}, {4, C.SPECIES_ESPEON},
                        {17, C.SPECIES_ESPEON}, {18, C.SPECIES_UMBREON}}) do
        local hour, to = c[1], c[2]
        kclkSet(1, hour)
        kevoFresh()
        givemon(C.SPECIES_EEVEE, 28, C.MOVE_SPLASH)
        ksltFriend()
        local m = candy("eevee29_" .. hour)
        expect(m.level == 29 and m.species == C.SPECIES_EEVEE, "at " .. hour .. ":00, 29: species " .. m.species)
        m = candy("eevee30_" .. hour)
        expect(m.level == 30 and m.species == to,
               "at " .. hour .. ":00 species " .. m.species .. " level " .. m.level .. ", wanted " .. to)
    end
    kevoFresh()
    givemon(C.SPECIES_EEVEE, 10)
    giveitem(C.ITEM_THUNDER_STONE, 1)
    kevoUse(C.ITEM_THUNDER_STONE)
    kevoPick(1)
    kevoFinish("eevee_stone")
    expect(kitmMon(0).species == C.SPECIES_JOLTEON, "Thunder Stone: " .. kitmMon(0).species)
    kclkRelease()
end)
