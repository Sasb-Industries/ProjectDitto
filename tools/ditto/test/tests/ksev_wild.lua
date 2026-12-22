-- Wild battles on the Sevii Islands fit their tables, at the island stage's levels: Mt.
-- Ember's cave floor (islands 1-3) and Berry Forest.
local function battle(mapConst, x, y, x2, label, name)
    warp(mapConst, x, y)
    expect(kwildPace(x, x2, 500), name .. ": a wild battle started (" .. where() .. ")")
    if not kwildInBattle() then return end
    local species, level = kwildEnemy()
    local ok, desc = kwildFits(kwildTable(label, "land_mons"), species, level)
    expect(ok, name .. ": the wild Pokemon fits " .. label .. " (" .. desc .. ")")
    expect(kmusWaitFor(C.MUS_RG_VS_WILD, 400), name .. ": plays FireRed wild battle music")
    wait(400)
    shot("ksev_wild_" .. name)
    expect(fleebattle(), name .. ": ran away (" .. where() .. ")")
end

test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF)
    battle(C.MAP_MT_EMBER_SUMMIT_PATH_1F, 2, 8, 3, "gKanto_MtEmber_SummitPath_1F", "mt_ember")
    battle(C.MAP_THREE_ISLAND_BERRY_FOREST, 4, 6, 5, "gKanto_ThreeIsland_BerryForest", "berry_forest")
end)
