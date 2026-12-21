-- JOHTO BYPASS 2: the Dark Cave route on to Olivine (Routes 38/39) and, with Surf, Cianwood
-- (Routes 40/41). CURRENT BEHAVIOUR, not a decision.
-- The claim is REFUTED as stated: the Dark Cave does not lead east (see jbypass_1). What this
-- test proves is the other half, which does hold: ONCE THE PLAYER IS IN ECRUTEAK (here: just
-- outside the Route 38 gate), Olivine and Cianwood are open with nothing but Surf, no Johto
-- badge, no story flag: Route 38 -> Route 39 -> Olivine -> Route 40 -> Route 41 (by sea, round
-- the whirlpools) -> Cianwood. So these maps depend entirely on whatever shuts Ecruteak
-- (Route 37's Sudowoodo, jbypass_4; the Route 42/Mahogany side, jbypass_3).
-- This test PASSES while Routes 38 to 41 are open. When question 5 in
-- docs/ditto/johto_scripting.md is decided, keep or invert it to match.
test(function()
    jbStart()
    expect(jbNoJohtoBadges(), "no Johto badge")
    warp(C.MAP_ROUTE_38, 34, 9) -- where the Ecruteak gate lets the player out
    expect(jbVia({{33, 6}, {25, 6}, {17, 6}, {10, 5}, {4, 7}, {4, 9}, {2, 9}}), "Route 38: walked west (" .. where() .. ")")
    expect(jbCross(0, 9, KEY.LEFT, C.MAP_ROUTE_39), "onto Route 39 (" .. where() .. ")")
    expect(jbVia({{15, 13}, {15, 21}, {13, 30}, {12, 33}}), "Route 39: walked south (" .. where() .. ")")
    expect(jbCross(10, 35, KEY.DOWN, C.MAP_OLIVINE_CITY), "into Olivine City (" .. where() .. ")")
    jbShot("jbypass_2_a")
    -- the rival scene at (13,12)/(13,13) is a conversation, not a gate; mark it seen so the walk goes on
    setvar(C.VAR_JOHTO_OLIVINE_RIVAL_SCENE, 1)
    expect(jbVia({{20, 8}, {20, 12}, {13, 13}, {9, 13}, {9, 17}, {13, 17}, {16, 18}, {16, 22}, {12, 22}, {4, 22}}), "Olivine: walked west (" .. where() .. ")")
    expect(jbCross(0, 22, KEY.LEFT, C.MAP_ROUTE_40), "onto Route 40 (" .. where() .. ")")
    expect(jbVia({{19, 8}, {19, 12}, {18, 15}, {18, 19}, {18, 27}, {18, 31}, {18, 34}}), "Route 40: surfed south (" .. where() .. ")")
    expect(surfing(), "surfing")
    expect(jbCross(18, 35, KEY.DOWN, C.MAP_ROUTE_41), "onto Route 41 (" .. where() .. ")")
    jbShot("jbypass_2_b")
    expect(jbVia({{48, 4}, {45, 5}, {37, 5}, {29, 5}, {21, 5}, {13, 5}, {5, 5}, {1, 5}}), "Route 41: surfed west along the north (" .. where() .. ")")
    expect(jbCross(0, 5, KEY.LEFT, C.MAP_CIANWOOD_CITY), "into Cianwood City (" .. where() .. ")")
    expect(jbVia({{29, 9}, {29, 17}, {29, 25}, {29, 29}, {26, 30}, {18, 30}, {15, 29}, {15, 21}, {12, 20}, {10, 20}}), "Cianwood: to the middle of the town (" .. where() .. ")")
    jbShot("jbypass_2_c")
end)
