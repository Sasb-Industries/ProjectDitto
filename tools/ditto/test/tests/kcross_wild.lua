-- The crossing's wild Pokemon fit their tables: walking in all three rooms of Tidal Hollow,
-- surfing in the Hall, on Route 135 and off the Tidal Isle.
local function battle(name, label, kind, x1, x2)
    expect(kwildPace(x1, x2, 900), name .. ": a wild battle started (" .. where() .. ")")
    if not kwildInBattle() then return end
    local species, level = kwildEnemy()
    local ok, desc = kwildFits(kwildTable(label, kind), species, level)
    expect(ok, name .. ": fits " .. label .. " (" .. desc .. ")")
    wait(400); shot("kcross_wild_" .. name)
    expect(fleebattle(), name .. ": ran away (" .. where() .. ")")
end
local function surf(name, label, m, x, y, dir)
    warp(m, x, y)
    expect(startSurf(dir), name .. ": surfing (" .. where() .. ")")
    local sx = pos()
    battle(name, label, "water_mons", sx, sx + 1)
end
test(function()
    newgame()
    setflag(C.FLAG_BADGE05_GET)
    beaten("TRAINER_DITTO_TIDAL_SAILOR", "TRAINER_DITTO_TIDAL_POKEMANIAC")
    giveitem(C.ITEM_HM03); givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF)
    warp(C.MAP_TIDAL_HOLLOW_EAST, 23, 12); battle("east", "gTidalHollow_East", "land_mons", 22, 24)
    warp(C.MAP_TIDAL_HOLLOW_HALL, 6, 18); battle("hall", "gTidalHollow_Hall", "land_mons", 5, 7)
    warp(C.MAP_TIDAL_HOLLOW_WEST, 23, 14); battle("west", "gTidalHollow_West", "land_mons", 22, 24)
    surf("hall_sea", "gTidalHollow_Hall", C.MAP_TIDAL_HOLLOW_HALL, 5, 14, KEY.UP)
    surf("isle_sea", "gRoute21_TidalIsle", C.MAP_ROUTE21_TIDAL_ISLE, 15, 12, KEY.RIGHT)
    surf("r135_sea", "gRoute135", C.MAP_ROUTE135, 5, 16, KEY.DOWN)
end)
