-- JOHTO BYPASS 3: Azalea -> Ilex Forest -> Route 34 -> Goldenrod with the player's own Cut, without
-- the Farfetch'd quest. AREA 2 CLOSED THIS (it was open: the cut tree at (8,25) was the only thing in
-- the way). Crystal shuts the forest with the unherded Farfetch'd; here a woodcutter stands at (8,26)
-- (hide flag FLAG_JOHTO_A2_HERDED_FARFETCHD) in front of the cut tree, so Cut alone no longer opens the
-- way. This test fails if the woodcutter is removed: it walks to the tree's foot, finds it unreachable,
-- then sets the quest flag (what the herding does) and walks the whole way to Goldenrod.
test(function()
    jbStart()
    expect(jbNoJohtoBadges(), "no Johto badge")
    warp(C.MAP_AZALEA_TOWN, 5, 10)
    expect(kbExit(2, 10, KEY.LEFT, C.MAP_ILEX_FOREST_AZALEA_GATE), "Azalea: into the Ilex Forest gate (" .. where() .. ")")
    expect(kbExit(0, 4, KEY.LEFT, C.MAP_ILEX_FOREST), "gate: out into the forest (" .. where() .. ")")
    jbShot("jbypass_3_a")
    expect(jbVia({{2, 40}, {1, 37}, {1, 33}, {2, 30}, {4, 28}, {8, 28}, {8, 27}}), "forest: walked up the corridor to the woodcutter (" .. where() .. ")")
    expect(keObjectAt(8, 26) ~= nil, "a woodcutter stands at (8,26)")
    expect(keObjectAt(8, 25) ~= nil, "the cut tree stands behind him at (8,25)")
    expect(not kbGo(8, 24, {replans = 6, quiet = true}), "the way north is SHUT without the quest (" .. where() .. ")")
    expect(not kbCut(8, 25), "Cut cannot reach the tree past him")
    jbShot("jbypass_3_b")
    -- the quest done (the herding sets this flag, see ja2_5_ilex_quest): the woodcutter is gone, Cut opens the way
    warp(C.MAP_ILEX_FOREST, 8, 28)
    setflag(C.FLAG_JOHTO_A2_HERDED_FARFETCHD)
    warp(C.MAP_ILEX_FOREST, 8, 28)
    expect(keObjectAt(8, 26) == nil, "with the quest done the woodcutter is gone")
    expect(jbVia({{8, 27}, {8, 26}}) and kbCut(8, 25), "cut the tree at (8,25) with the player's own Cut (" .. where() .. ")")
    expect(jbVia({{8, 24}, {4, 24}, {0, 24}, {0, 20}, {1, 17}, {3, 15}, {4, 12}, {4, 8}, {2, 6}, {1, 6}}), "forest: walked north (" .. where() .. ")")
    expect(kbExit(1, 5, KEY.UP, C.MAP_ROUTE_34_ILEX_FOREST_GATE), "forest: through the north gate door (" .. where() .. ")")
    expect(kbExit(4, 0, KEY.UP, C.MAP_ROUTE_34), "gate: out onto Route 34 (" .. where() .. ")")
    jbShot("jbypass_3_c")
    expect(jbVia({{12, 33}, {12, 25}, {11, 18}, {10, 15}, {9, 12}, {9, 4}, {9, 1}}), "Route 34: walked north (" .. where() .. ")")
    expect(jbCross(9, 0, KEY.UP, C.MAP_GOLDENROD_CITY), "into Goldenrod City (" .. where() .. ")")
    jbShot("jbypass_3_d")
end)
