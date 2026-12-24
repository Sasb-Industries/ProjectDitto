-- Spawns taken from the Legacy games (docs/ditto/legacy_spawns.md) are met where they were put:
-- MAWILE in Meteor Falls and MEDITITE on Route 112 on the first Hoenn visit, YANMA on Route 35.
MAX_FRAMES = 60 * 60 * 120

local function meet(map, x, y, x1, x2, species, name, label)
    warp(map, x, y); wait(60)
    local lv = klegFind(x1, x2, species, 90)
    expect(lv, name .. " is met (" .. label .. ")")
    local ok, desc = kwildFits(kclkTable(label, "land_mons"), species, lv or 0)
    expect(ok, "fits the table: " .. desc)
    shot("kleg_spawns_" .. name)
    if lv then fleebattle() end
end

test(function()
    newgame()
    kjtBeatAll()
    givemon(C.SPECIES_LAPRAS, 100) -- fast enough to always escape
    kclkSet(3, 12)
    meet(C.MAP_METEOR_FALLS_1F_1R, 7, 27, 4, 10, C.SPECIES_MAWILE, "MAWILE", "gMeteorFalls_1F_1R")
    meet(C.MAP_ROUTE112, 28, 45, 26, 31, C.SPECIES_MEDITITE, "MEDITITE", "gRoute112")
    meet(C.MAP_ROUTE_35, 12, 9, 9, 15, C.SPECIES_YANMA, "YANMA", "gJohto_Route35")
    kclkRelease()
end)
