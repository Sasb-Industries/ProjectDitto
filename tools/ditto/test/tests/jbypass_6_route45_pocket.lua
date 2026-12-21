-- JOHTO BYPASS 6: Route 46's east edge -> Route 45's south-west pocket. CURRENT BEHAVIOUR,
-- not a decision. After jbypass_1's walk out of the Dark Cave the player stands at (14,6), on the
-- strip that runs east to Route 45. The corrected reach search (check_johto_reach.py) says that
-- strip does lead onto Route 45, but only to a pocket in its south-west corner (x 0..5,
-- y 76..87, and the bottom strip to x 11): one-way ledges (3..5,77) and (10..11,85) drop
-- south, the rest is cliff. Blackthorn City and the rest of Route 45 stay out of reach.
-- (jbypass_1's header said Route 45 was out of reach: only its north is.)
-- This test PASSES while the pocket is closed to the north. When Sasha decides question 5 in
-- docs/ditto/johto_scripting.md, invert or remove it.
test(function()
    jbStart()
    expect(jbNoJohtoBadges(), "no Johto badge")
    warp(C.MAP_ROUTE_46, 14, 6); wait(30)
    expect(jbVia({{19, 6}}), "Route 46: walked east along the strip to its east edge (" .. where() .. ")")
    expect(jbCross(19, 6, KEY.RIGHT, C.MAP_ROUTE_45), "onto Route 45 (" .. where() .. ")")
    jbShot("jbypass_6_a")
    expect(at(C.MAP_ROUTE_45, 0, 78), "at the pocket's west edge (0,78) (" .. where() .. ")")
    expect(kbGo(4, 78), "walked to (4,78), below the ledge row (" .. where() .. ")")
    expect(not step(KEY.UP), "the ledge (4,77) cannot be climbed")
    expect(at(C.MAP_ROUTE_45, 4, 78), "still at (4,78) (" .. where() .. ")")
    expect(kbGo(0, 76), "walked to the pocket's north-west corner (0,76) (" .. where() .. ")")
    expect(not kbGo(4, 70, {replans = 6, quiet = true}), "no way to the rest of Route 45 north of the ledges, (4,70)")
    expect(kbGo(10, 86, {replans = 60}), "walked to the bottom strip (10,86) (" .. where() .. ")")
    expect(not step(KEY.UP), "the ledge (10,85) cannot be climbed")
    expect(not kbGo(16, 82, {replans = 6, quiet = true}), "no way to the east side of Route 45, (16,82)")
    jbShot("jbypass_6_b")
end)
