-- JOHTO BYPASS 4: Route 36's Sudowoodo. CURRENT BEHAVIOUR, not a decision. The claim was that
-- the player can get from Violet to Ecruteak past or round Sudowoodo. It is REFUTED: the
-- Sudowoodo object (35,9) plugs the one-tile corridor that joins the Violet half of Route 36
-- to the north exit (Route 37 and Ecruteak), and the Goldenrod half (Route 35, the National
-- Park gate) has no way to that exit. Talking to it only shows a placeholder line.
-- This test PASSES while Sudowoodo blocks. When Sasha decides question 5 in
-- docs/ditto/johto_scripting.md (and Sudowoodo is scripted for real), invert or remove it.
test(function()
    jbStart()
    expect(jbNoJohtoBadges(), "no Johto badge")
    warp(C.MAP_VIOLET_CITY, 38, 24) -- where Route 31's gate lets the player out
    expect(jbVia({{36, 26}, {32, 26}, {29, 25}, {27, 23}, {27, 19}, {24, 18}, {12, 18}, {7, 15}, {7, 11}, {6, 8}, {2, 8}, {0, 8}}),
        "Violet: walked to the west edge (" .. where() .. ")")
    expect(jbCross(0, 8, KEY.LEFT, C.MAP_ROUTE_36), "west onto Route 36 (" .. where() .. ")")
    expect(jbVia({{52, 9}, {44, 10}, {40, 9}, {36, 9}}), "Route 36: walked up to Sudowoodo (" .. where() .. ")")
    jbShot("jbypass_4_a")
    local s = keObjectAt(35, 9)
    expect(s ~= nil and s.gid == keGfx("SUDOWOODO"), "Sudowoodo stands at (35,9) on the first visit")
    -- A: talk to it
    face(KEY.LEFT); interact()
    wait(60)
    local msg = keMessage()
    log("Sudowoodo says: " .. msg:gsub("\n", " / "))
    jbShot("jbypass_4_talk")
    expect(msg ~= "", "talking to Sudowoodo opens a message")
    dismiss()
    wait(30)
    expect(at(C.MAP_ROUTE_36, 36, 9) and hascontrol(), "no battle starts; the player is still at (36,9) (" .. where() .. ")")
    expect(keObjectAt(35, 9) ~= nil, "and Sudowoodo has not moved")
    -- walking into it, and every other way round, fails
    walk(KEY.LEFT, 3)
    expect(at(C.MAP_ROUTE_36, 36, 9), "walking west is blocked (" .. where() .. ")")
    expect(not kbGo(32, 9, {replans = 6, quiet = true}), "no path to the tile beyond it, (32,9)")
    expect(at(C.MAP_ROUTE_36), "still on Route 36 (" .. where() .. ")")
    expect(not kbGo(28, 1, {replans = 6, quiet = true}), "no path to the Route 37 exit")
    jbShot("jbypass_4_b")
    -- the Goldenrod half has no way to the Route 37 exit either
    warp(C.MAP_ROUTE_36, 17, 15); wait(30)
    expect(at(C.MAP_ROUTE_36, 17, 15), "warped to the Route 35 end of Route 36 (" .. where() .. ")")
    expect(not kbGo(28, 1, {replans = 6, quiet = true}), "from Route 35's side there is no way to the Route 37 exit either")
    expect(not kbGo(59, 8, {replans = 6, quiet = true}), "nor on to Violet's side")
    jbShot("jbypass_4_c")
end)
