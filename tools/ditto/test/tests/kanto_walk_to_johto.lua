-- The Kanto spine on foot from Pallet Town to the League gate: Route 1, Viridian City,
-- Route 22 and its gatehouse doorway. Ledges and one-way tiles are learned by bumping.
local function leave(dir, mapConst, what)
    step(dir); wait(30)
    return expect(at(mapConst), what .. " (" .. where() .. ")")
end

test(function()
    newgame()
    -- Route 1 and Route 22 have wild Pokemon: a strong lead and a Repel keep them away
    givemon(C.SPECIES_RHYDON, 100)
    repel()
    warp(C.MAP_PALLET_TOWN, 12, 12)
    expect(go(12, 0, {replans = 60}), "Pallet Town: walked to the north edge (" .. where() .. ")")
    leave(KEY.UP, C.MAP_ROUTE1, "north onto Route 1")
    expect(go(12, 0, {replans = 60}), "Route 1: walked north past its ledges (" .. where() .. ")")
    leave(KEY.UP, C.MAP_VIRIDIAN_CITY, "north into Viridian City")
    expect(go(0, 17, {replans = 60}), "Viridian City: walked to the west edge (" .. where() .. ")")
    leave(KEY.LEFT, C.MAP_ROUTE22, "west onto Route 22")
    shot("kanto_walk_route22")
    expect(go(8, 17, {replans = 60}), "Route 22: walked to the gatehouse doorway (" .. where() .. ")")
    step(KEY.LEFT)
    expect(pushwarp(KEY.LEFT) and at(C.MAP_VICTORY_ROAD_GATE), "and into the League gate (" .. where() .. ")")
end)
