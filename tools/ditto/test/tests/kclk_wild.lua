-- Johto Route 29's morning, day and night grass tables differ (Crystal's): the species met
-- in each period come from that period's table. Route 1 (Kanto) and Route 101 (Hoenn) have a
-- single table and give the same Pokemon at night. Screenshots: tools look at palettes.
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF)
    local label = "gJohto_Route29"
    local day, morn, night = kclkTable(label, "land_mons"), kclkTable(label, "land_mons_morning"), kclkTable(label, "land_mons_night")
    expect(#day == 12 and #night == 12, "Route 29 has a 12-slot day and night table")
    expect(#morn == 0 or #morn == 12, "Route 29's morning table is absent or 12 slots")
    local nightOnly = 0
    for _, period in ipairs({{"morning", 6}, {"day", 12}, {"night", 22}}) do
        local name, hour = period[1], period[2]
        local tbl = (name == "morning" and #morn > 0) and morn or (name == "night" and night or day)
        warp(C.MAP_ROUTE_29, 40, 10)
        kclkSet(3, hour)
        wait(60)
        for i = 1, 5 do
            warp(C.MAP_ROUTE_29, 40, 10)
            wait(30)
            local sp, lv = kclkEncounter(38, 42)
            if sp then
                local ok = kclkHas(tbl, sp)
                expect(ok, string.format("%s: encounter %d species %d level %d is in the %s table", name, i, sp, lv, name))
                if name == "night" and not kclkHas(day, sp) then nightOnly = nightOnly + 1 end
                if name ~= "night" and kclkHas(night, sp) and not kclkHas(day, sp) then
                    expect(false, name .. ": met a species only in the night table")
                end
            else
                expect(false, name .. ": no wild battle started")
            end
        end
    end
    expect(nightOnly > 0, "at night at least one Pokemon was met that the day table does not have")

    -- Kanto Route 1 and Hoenn Route 101 are unchanged at night: still their single table
    kclkSet(3, 22)
    warp(C.MAP_ROUTE1, 12, 7)
    local sp = kclkEncounter(11, 20)
    expect(sp and kclkHas(kwildTable("gKanto_Route1", "land_mons"), sp), "Route 1 at night: species is in its one table")
    warp(C.MAP_ROUTE101, 10, 12)
    sp = kclkEncounter(8, 14)
    expect(sp and kclkHas(kclkTable("gRoute101", "land_mons"), sp), "Route 101 at night: species is in its one table")
    kclkRelease()
end)
