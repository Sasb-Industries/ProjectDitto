-- JOHTO BYPASS 5: Route 30 north of Cherrygrove before the starter is taken. CURRENT
-- BEHAVIOUR, not a decision. The brief says the road is shut by Joey's scene objects until
-- FLAG_JOHTO_HIDE_ROUTE_30_BATTLE is set. REFUTED: the flag is clear (nothing sets it yet, and
-- no Johto story flag is set here), so Joey (5,26) and two Zigzagoons (5,24), (5,25) do stand in
-- the west corridor (and the ledge tiles beside them only drop south), but Route 30 has a second,
-- eastern road (x 12..15) that joins the first again at (6..7,5..6); a cut tree at (8,6) closes its north end, and the player has Cut. The player
-- walks past without meeting them: no coordinate trigger is placed. Talking to Joey only shows a
-- placeholder line. Cherrygrove -> Route 30 -> Route 31 (and so Violet) is open on arrival.
-- This test PASSES while the eastern road is open. When Sasha decides question 5 in
-- docs/ditto/johto_scripting.md, or when Joey's scene is scripted with a trigger, revisit it.
test(function()
    jbStart()
    expect(jbNoJohtoBadges(), "no Johto badge")
    expect(not flag(C.FLAG_JOHTO_HIDE_ROUTE_30_BATTLE), "FLAG_JOHTO_HIDE_ROUTE_30_BATTLE is clear")
    warp(C.MAP_CHERRYGROVE_CITY, 30, 8)
    expect(jbVia({{30, 4}, {26, 4}, {18, 4}, {17, 1}}), "Cherrygrove: walked to the north exit (" .. where() .. ")")
    expect(jbCross(16, 0, KEY.UP, C.MAP_ROUTE_30), "north onto Route 30 (" .. where() .. ")")
    -- the west corridor: Joey and the Zigzagoons
    expect(jbVia({{6, 49}, {9, 48}, {12, 47}, {12, 43}, {12, 35}, {12, 31}, {9, 30}, {7, 28}, {5, 27}}), "Route 30: walked up to the corridor (" .. where() .. ")")
    jbShot("jbypass_5_a")
    for _, o in ipairs({{5, 26}, {5, 25}, {5, 24}}) do
        expect(keObjectAt(o[1], o[2]) ~= nil, "an object stands at (" .. o[1] .. "," .. o[2] .. ") in the corridor")
    end
    face(KEY.UP); interact(); wait(60)
    local msg = keMessage()
    log("Joey says: " .. msg:gsub("\n", " / "))
    jbShot("jbypass_5_talk")
    expect(msg ~= "", "talking to the youngster at (5,26) opens a message")
    dismiss(); wait(30)
    expect(at(C.MAP_ROUTE_30, 5, 27) and hascontrol(), "no battle; still at (5,27) (" .. where() .. ")")
    expect(kbGo(4, 26), "walked round to (4,26), beside Joey")
    expect(not step(KEY.UP), "the ledge tile (4,25) cannot be climbed")
    expect(at(C.MAP_ROUTE_30, 4, 26), "still south of the corridor (" .. where() .. ")")
    -- the eastern road
    -- (a cut tree at (8,6) closes the road's north end: Cut, which the player has, opens it)
    warp(C.MAP_ROUTE_30, 12, 31); wait(30)
    expect(jbVia({{13, 28}, {14, 25}, {13, 22}, {11, 20}, {12, 17}, {12, 13}, {12, 9}, {11, 6}, {9, 6}}), "Route 30: walked the eastern road north (" .. where() .. ")")
    expect(kbCut(8, 6), "cut the tree at (8,6) (" .. where() .. ")")
    expect(jbVia({{7, 6}, {6, 5}, {6, 1}}), "and on to the north end (" .. where() .. ")")
    jbShot("jbypass_5_b")
    expect(jbCross(6, 0, KEY.UP, C.MAP_ROUTE_31), "north onto Route 31 (" .. where() .. ")")
    jbShot("jbypass_5_c")
end)
