-- The added Johto finds are met: VULPIX on Route 37 by day, MURKROW in the National Park at night.
MAX_FRAMES = 60 * 60 * 120

test(function()
    newgame()
    kjtBeatAll()
    givemon(C.SPECIES_LAPRAS, 100) -- fast enough to always escape

    kclkSet(3, 12)
    warp(C.MAP_ROUTE_37, 6, 4); wait(60)
    local lv = klegFind(5, 9, C.SPECIES_VULPIX, 60)
    expect(lv, "VULPIX on Route 37 by day")
    local ok, desc = kwildFits(kclkTable("gJohto_Route37", "land_mons"), C.SPECIES_VULPIX, lv or 0)
    expect(ok, "fits the day table: " .. desc)
    shot("kleg_ex_vulpix_day")
    fleebattle()

    kclkSet(3, 22)
    warp(C.MAP_NATIONAL_PARK, 14, 8); wait(60)
    lv = klegFind(12, 18, C.SPECIES_MURKROW, 80)
    expect(lv, "MURKROW in the National Park at night")
    expect(not kclkHas(kclkTable("gJohto_NationalPark", "land_mons"), C.SPECIES_MURKROW), "MURKROW is not in the day table")
    shot("kleg_ex_murkrow_night")
    fleebattle()
    kclkRelease()
end)
