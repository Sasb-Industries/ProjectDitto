-- Ice Path: before any boulder falls B2F has no rocks and the slide cannot reach the B3F ladder;
-- a boulder left part way resets on re-entry; all four are then pushed down their holes on B1F (real
-- inputs) and appear on B2F, where the old slide route reaches B3F.
test(function()
    ja8Ready()
    local B1, B2 = C.MAP_ICE_PATH_B1F, C.MAP_ICE_PATH_B2F_MAHOGANY_SIDE
    warp(B2, 17, 2)
    expect(keObjectAt(11, 3) == nil and keObjectAt(4, 7) == nil and keObjectAt(3, 12) == nil and keObjectAt(12, 13) == nil,
           "no rocks on B2F before any boulder has fallen")
    shot("ja8_ice_b2f_before")

    -- reset: push a boulder, leave, come back
    warp(B1, 11, 8); setflag(C.FLAG_SYS_USE_STRENGTH)
    hold(KEY.UP, 16); wait(70)
    expect(keObjectAt(11, 6) ~= nil, "the first boulder moved up one (" .. where() .. ")")
    warp(B2, 17, 2); warp(B1, 11, 9)
    expect(keObjectAt(11, 7) ~= nil and keObjectAt(11, 6) == nil, "re-entering B1F puts it back")

    warp(B1, 3, 15)
    shot("ja8_ice_b1f_start")
    if not ja8Route("ULLUUUUUUUUUURURRRDDDDDDRRrRURdDdDdDRDDLuURUlLlLlLlLlLRRDDLLLULUURdDLDr", "boulder 3") then return end
    wait(60); advance(20)
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_3) and not flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_3A), "boulder 3 fell (" .. where() .. ")")
    shot("ja8_ice_fell_3")
    if not ja8Route("RDRRDDRRRDRRRRRRRRUULULLLUULUUULuUuULUUURRDDlLDLuUuULUrRrRLDDRRUuULLUURRRDl", "boulder 1") then return end
    wait(60); advance(20)
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_1) and not flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_1A), "boulder 1 fell (" .. where() .. ")")
    shot("ja8_ice_fell_1")
    if not ja8Route("ULLLLLLDLLDDDDDDDRRRUlLlLDLuUuUuURUULdDRDlLULd", "boulder 2") then return end
    wait(60); advance(20)
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_2) and not flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_2A), "boulder 2 fell (" .. where() .. ")")
    shot("ja8_ice_fell_2")
    if not ja8Route("DRDDDRRRRDDDDDDDRRRRRRRRUULUUURUULUUrRURdDdDdDdDdDLDLDDRRURUlLlLlLULdDRDlLlLl", "boulder 4") then return end
    wait(60); advance(20)
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_4) and not flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_4A), "boulder 4 fell (" .. where() .. ")")
    shot("ja8_ice_fell_4")

    local tiles = {{11, 3, 11, 5}, {4, 7, 4, 9}, {3, 12, 3, 14}, {12, 13, 12, 15}}
    for i, t in ipairs(tiles) do
        warp(B2, t[3], t[4])
        expect(keObjectAt(t[1], t[2]) ~= nil, "boulder " .. i .. " is on B2F at its landing tile")
        shot("ja8_ice_b2f_after_" .. i)
    end
    -- and they stay fallen
    warp(B1, 9, 8)
    expect(keObjectAt(11, 7) == nil and keObjectAt(7, 8) == nil, "the fallen boulders are gone from B1F after re-entry")
end)
