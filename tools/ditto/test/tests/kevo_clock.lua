-- A friendly EEVEE becomes ESPEON in the morning or day (4:00-17:59) and UMBREON at night
-- (18:00-3:59): checked at both edges with the clock pinned.
test(function()
    newgame()
    for _, c in ipairs({{3, C.SPECIES_UMBREON}, {4, C.SPECIES_ESPEON},
                        {17, C.SPECIES_ESPEON}, {18, C.SPECIES_UMBREON}}) do
        local hour, to = c[1], c[2]
        kclkSet(1, hour)
        kevoFresh()
        givemon(C.SPECIES_EEVEE, 20)
        ksltFriend()
        giveitem(C.ITEM_RARE_CANDY, 1)
        kevoUse(C.ITEM_RARE_CANDY)
        kevoPick(1)
        kevoFinish("eevee_" .. hour)
        local m = kitmMon(0)
        expect(m.level == 21 and m.species == to,
               "at " .. hour .. ":00 species " .. m.species .. " level " .. m.level .. ", wanted " .. to)
    end
    kclkRelease()
end)
