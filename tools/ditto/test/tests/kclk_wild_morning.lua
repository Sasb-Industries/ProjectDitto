-- Route 30 has a morning table (Ledyba) that differs from its day and night tables.
-- Every encounter at each hour comes from that period's table.
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF)
    local label = "gJohto_Route30"
    local t = {morning = kclkTable(label, "land_mons_morning"), day = kclkTable(label, "land_mons"), night = kclkTable(label, "land_mons_night")}
    expect(#t.morning == 12, "Route 30 has a morning table")
    expect(kclkHas(t.morning, C.SPECIES_LEDYBA) and not kclkHas(t.day, C.SPECIES_LEDYBA), "Ledyba is morning-only here")
    local seenLedyba = 0
    for _, period in ipairs({{"morning", 7}, {"day", 14}, {"night", 2}}) do
        for i = 1, 5 do
            warp(C.MAP_ROUTE_30, 12, 34)
            kclkSet(2, period[2])
            wait(30)
            local sp, lv = kclkEncounter(10, 15)
            if sp then
                expect(kclkHas(t[period[1]], sp), string.format("%s: species %d level %d is in the %s table", period[1], sp, lv, period[1]))
                if sp == C.SPECIES_LEDYBA then seenLedyba = seenLedyba + 1 end
            else
                expect(false, period[1] .. ": no wild battle started")
            end
        end
    end
    kclkRelease()
end)
