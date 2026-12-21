-- JOHTO BYPASS 3: Azalea -> Ilex Forest -> Route 34 -> Goldenrod with the player's own Cut,
-- without the Farfetch'd quest or the Charcoal Master's HM. CURRENT BEHAVIOUR, not a decision.
-- The claim is CONFIRMED: the only thing in the way is one cut tree at (8,25), the forest's
-- Farfetch'd, apprentice, Charcoal Master, Kurt and lass are all hidden at the start, and the
-- teacher in the Route 34 gate walkway is hidden too. The tree stub is Emerald's normal one:
-- Cut it and walk on.
-- This test PASSES while the forest is open. When Sasha decides question 5 in
-- docs/ditto/johto_scripting.md (and the forest is scripted for real), invert or remove it.
test(function()
    jbStart()
    expect(jbNoJohtoBadges(), "no Johto badge")
    warp(C.MAP_AZALEA_TOWN, 5, 10)
    expect(kbExit(2, 10, KEY.LEFT, C.MAP_ILEX_FOREST_AZALEA_GATE), "Azalea: into the Ilex Forest gate (" .. where() .. ")")
    expect(kbExit(0, 4, KEY.LEFT, C.MAP_ILEX_FOREST), "gate: out into the forest (" .. where() .. ")")
    jbShot("jbypass_3_a")
    expect(jbVia({{2, 40}, {1, 37}, {1, 33}, {2, 30}, {4, 28}, {8, 28}, {8, 26}}), "forest: walked up to the cut tree (" .. where() .. ")")
    expect(keObjectAt(8, 25) ~= nil, "the cut tree stands at (8,25)")
    for _, o in ipairs({{14, 31}, {7, 28}, {5, 28}, {8, 29}, {3, 24}}) do
        expect(keObjectAt(o[1], o[2]) == nil, "nobody at (" .. o[1] .. "," .. o[2] .. "): Crystal's quest NPCs start hidden")
    end
    expect(kbCut(8, 25), "cut the tree at (8,25) with the player's own Cut (" .. where() .. ")")
    jbShot("jbypass_3_b")
    expect(jbVia({{8, 24}, {4, 24}, {0, 24}, {0, 20}, {1, 17}, {3, 15}, {4, 12}, {4, 8}, {2, 6}, {1, 6}}), "forest: walked north (" .. where() .. ")")
    expect(kbExit(1, 5, KEY.UP, C.MAP_ROUTE_34_ILEX_FOREST_GATE), "forest: through the north gate door (" .. where() .. ")")
    expect(kbExit(4, 0, KEY.UP, C.MAP_ROUTE_34), "gate: out onto Route 34 (" .. where() .. ")")
    jbShot("jbypass_3_c")
    expect(jbVia({{12, 33}, {12, 25}, {11, 18}, {10, 15}, {9, 12}, {9, 4}, {9, 1}}), "Route 34: walked north (" .. where() .. ")")
    expect(jbCross(9, 0, KEY.UP, C.MAP_GOLDENROD_CITY), "into Goldenrod City (" .. where() .. ")")
    jbShot("jbypass_3_d")
end)
