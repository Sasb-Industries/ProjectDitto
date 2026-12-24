-- Builds the PLACES list of every species and writes it to kdex_places.txt in the output folder.
-- tools/ditto/check_dex_places.py compares it with the encounter tables, read separately.
MAX_FRAMES = 60 * 60 * 60
test(function()
    newgame()
    kmenNationalDex()
    kdexSet(1, true)
    kdexOpen(1, 1)
    for _ = 1, 2 do press(KEY.RIGHT, 1, 40) end
    local f = assert(io.open(OUT .. "/kdex_places.txt", "w"))
    local p, most, done = emu:read32(sym("sDexData")), 0, 0
    for species = 1, C.SPECIES_CHIMECHO do
        if species < C.SPECIES_OLD_UNOWN_B or species > C.SPECIES_OLD_UNOWN_Z then
            emu:write16(p + 6, species)
            local a = p + emu:read32(sym("gDittoTestDexPlacesOffset"))
            for i = 0, 15 do emu:write8(a + i, 0) end   -- cursor, bounds, region, built
            press(KEY.RIGHT, 1, 3)
            local n = 0
            while (kdexPlaces() == nil or kdexState().page ~= 3) and n < 120 do wait(1); n = n + 1 end
            local l = kdexPlaces()
            if not expect(l ~= nil, "species " .. species .. ": list built") then return end
            for i = 0, l.first[4] - 1 do
                local r = l.rows[i]
                f:write(table.concat({species, r.place, r.method, r.morning, r.day, r.night, r.min, r.max}, " ") .. "\n")
            end
            most, done = math.max(most, l.first[4]), done + 1
            wait(12)
            press(KEY.LEFT, 1, 6)
            n = 0
            while kdexState().page ~= 2 and n < 60 do wait(1); n = n + 1 end
            wait(12)
        end
    end
    f:close()
    expect(done == 386, "all " .. done .. " species")
    expect(most < 400, "the longest list, " .. most .. " rows, fits MAX_PLACES_LISTED")
end)
