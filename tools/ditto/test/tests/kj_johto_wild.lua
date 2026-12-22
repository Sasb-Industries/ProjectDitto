-- Johto wild Pokemon (tools/ditto/import_crystal_wild.py): walking in Route 29's grass
-- starts a wild battle whose species and level fit gJohto_Route29's table, and the levels
-- sit in the drafted "arrival" band (tools/ditto/johto_levels.py: 51-54).
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 100) -- fast enough to always escape
    kclkSet(3, 12) -- the day table, whatever the real time is
    local t = kwildTable("gJohto_Route29", "land_mons")
    expect(#t == 12, "Route 29 has a 12-slot land table")
    for _, s in ipairs(t) do
        expect(s.min >= 51 and s.max <= 54, "slot " .. s.name .. " " .. s.min .. "-" .. s.max .. " is in the drafted band 51-54")
    end
    warp(C.MAP_ROUTE_29, 12, 6)
    expect(kwildPace(11, 16, 600), "Route 29: a wild battle started in the grass (" .. where() .. ")")
    if kwildInBattle() then
        local species, level = kwildEnemy()
        local ok, desc = kwildFits(t, species, level)
        expect(ok, "the wild Pokemon fits gJohto_Route29 (" .. desc .. ")")
        wait(400)
        shot("kj_route29_wild")
        expect(fleebattle(), "ran away and got control back (" .. where() .. ")")
    end
end)
