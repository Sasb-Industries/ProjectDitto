-- The first routes' wild Pokemon by day and at night come from their own tables; ODDISH and ZUBAT
-- are met only at night.
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF)
    local spots = {{"gRoute101", C.MAP_ROUTE101, 10, 12, 8, 12}, {"gRoute102", C.MAP_ROUTE102, nil}, {"gRoute103", C.MAP_ROUTE103, nil},
        {"gRoute104", C.MAP_ROUTE104, nil}, {"gPetalburgWoods", C.MAP_PETALBURG_WOODS, nil}, {"gRoute116", C.MAP_ROUTE116, nil}}
    for _, s in ipairs(spots) do
        local day, night = kclkTable(s[1], "land_mons"), kclkTable(s[1], "land_mons_night")
        expect(#day == 12 and #night == 12, s[1] .. ": a day and a night table")
        local z = C.SPECIES_ZUBAT
        expect(kclkHas(night, z) and not kclkHas(day, z), s[1] .. ": ZUBAT only at night")
        expect(kclkHas(night, C.SPECIES_ODDISH) and not kclkHas(day, C.SPECIES_ODDISH), s[1] .. ": ODDISH only at night")
    end
    for _, p in ipairs({{"day", 12}, {"night", 22}}) do
        kclkSet(3, p[2])
        local tbl = kclkTable("gRoute101", p[1] == "day" and "land_mons" or "land_mons_night")
        for i = 1, 6 do
            warp(C.MAP_ROUTE101, 10, 12); wait(30)
            local sp, lv = kclkEncounter(8, 12)
            expect(sp and kclkHas(tbl, sp), p[1] .. " " .. i .. ": species " .. tostring(sp) .. " Lv " .. tostring(lv) .. " is in the table")
        end
    end
end)
