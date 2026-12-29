-- Kanto by day and night (DAY_NIGHT in tools/ditto/import_frlg_wild.py; Sasha, 2026-12-29): each
-- encounter comes from the table of its time, and Vulpix's chance on Route 7 grows at night.
local function share(tbl, species)
    local rates, n = {20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1}, 0
    for i, slot in ipairs(tbl) do if (slot.species or slot[1]) == species then n = n + rates[i] end end
    return n
end
local SPOTS = { -- label, map, x, y, pacing from, to
    {"gKanto_Route1", C.MAP_ROUTE1, 12, 7, 11, 20},
    {"gKanto_MtMoon_1F", C.MAP_MT_MOON_1F, 20, 7, 19, 22},
}
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF)
    for _, s in ipairs(SPOTS) do
        local label, map, x, y, from, to = table.unpack(s)
        local day, night = kclkTable(label, "land_mons"), kclkTable(label, "land_mons_night")
        expect(#day == 12 and #night == 12, label .. " has a day and a night table")
        for _, t in ipairs({{"morning", 6, day}, {"day", 12, day}, {"night", 22, night}}) do
            kclkSet(3, t[2])
            for i = 1, 4 do
                warp(map, x, y); wait(30)
                local sp, lv = kclkEncounter(from, to)
                expect(sp and kclkHas(t[3], sp), string.format("%s, %s: species %s level %s is in its table", label, t[1], tostring(sp), tostring(lv)))
            end
        end
    end
    local day, night = kclkTable("gKanto_Route7", "land_mons"), kclkTable("gKanto_Route7", "land_mons_night")
    expect(share(day, C.SPECIES_VULPIX) == 5 and share(night, C.SPECIES_VULPIX) == 30,
        "Vulpix on Route 7: " .. share(day, C.SPECIES_VULPIX) .. "% by day, " .. share(night, C.SPECIES_VULPIX) .. "% at night")
    expect(share(night, C.SPECIES_GROWLITHE) == 0 and share(day, C.SPECIES_GROWLITHE) == 20, "Growlithe only by day there")
    kclkRelease()
end)
