-- JOHTO BYPASS 5: Route 30 north of Cherrygrove before the Mr. Pokemon errand is done. FIXED in
-- area 1: Crystal shuts the road with Joey's scene objects (west corridor), but Route 30 has a second,
-- eastern road (x 12..15) that joins the first again past a cut tree at (8,6), and the player has Cut.
-- A hand-made blocker NPC at (9,6) now stands there with Joey's hide flag, FLAG_JOHTO_HIDE_ROUTE_30_BATTLE,
-- which Elm's lab sets when PROF.ELM has the Mystery Egg. This test walks both roads and asserts that
-- the player cannot get past, then sets the flag and walks through. (Before the blocker the same walk
-- reached Route 31 on arrival: this test failed to hold the road shut.)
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
    -- the eastern road: a blocker NPC at (9,6), east of the cut tree at (8,6)
    warp(C.MAP_ROUTE_30, 12, 31); wait(30)
    expect(jbVia({{13, 28}, {14, 25}, {13, 22}, {11, 20}, {12, 17}, {12, 13}, {12, 9}, {11, 6}, {10, 6}}), "Route 30: walked the eastern road north to (10,6) (" .. where() .. ")")
    expect(keObjectAt(9, 6) ~= nil, "the blocker stands at (9,6)")
    expect(not step(KEY.LEFT), "cannot walk into the blocker")
    face(KEY.LEFT); interact(); wait(60)
    log("blocker says: " .. keMessage():gsub("\n", " / "))
    jbShot("jbypass_5_blocker")
    expect(keMessage():find("closed", 1, true) ~= nil, "the blocker says the road is closed")
    dismiss(); wait(30)
    -- no way round him: the tiles beside him are walls or water
    for _, d in ipairs({{KEY.UP, 10, 5}, {KEY.DOWN, 10, 7}}) do
        if hascontrol() and at(C.MAP_ROUTE_30, 10, 6) then
            local moved = step(d[1])
            if moved then
                local x, y = pos()
                expect(not (x <= 9 and y <= 7 and x >= 6), "walked around the blocker (" .. where() .. ")")
                kbGo(10, 6)
            end
        end
    end
    expect(not kbGo(7, 6) and not kbGo(6, 1), "the north end of Route 30 is not reachable (" .. where() .. ")")
    -- the errand is done: Prof. Elm has the egg
    warp(C.MAP_ROUTE_30, 12, 31); wait(30)
    setflag(C.FLAG_JOHTO_HIDE_ROUTE_30_BATTLE)
    warp(C.MAP_CHERRYGROVE_CITY, 30, 8); wait(30)
    expect(jbVia({{30, 4}, {26, 4}, {18, 4}, {17, 1}}), "Cherrygrove: walked to the north exit (" .. where() .. ")")
    expect(jbCross(16, 0, KEY.UP, C.MAP_ROUTE_30), "north onto Route 30 (" .. where() .. ")")
    expect(jbVia({{6, 49}, {9, 48}, {12, 47}, {12, 43}, {12, 35}, {12, 31}, {9, 30}, {7, 28}, {5, 27}, {5, 10}, {5, 4}, {6, 1}}), "with the flag set the west corridor is open to the north end (" .. where() .. ")")
    expect(jbCross(6, 0, KEY.UP, C.MAP_ROUTE_31), "north onto Route 31 (" .. where() .. ")")
    jbShot("jbypass_5_c")
end)
