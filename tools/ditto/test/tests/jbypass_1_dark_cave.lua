-- JOHTO BYPASS 1: Route 31 -> Dark Cave (Violet side, Rock Smash) -> Blackthorn / Route 45.
-- CURRENT BEHAVIOUR, not a decision. The claim is REFUTED. The player can smash the one rock
-- in the way (16,14) and cross the cave, but both ways out are dead ends for someone coming
-- from Violet:
--   * the cave stairs (17,1) lead into a sealed pocket of the Blackthorn-side cave (cliff
--     edges all round, one-way hops that only drop INTO it from the east): no way on to Route 45;
--   * the cave's other exit (35,33) comes out on Route 46's south half, whose door tile (14,5)
--     is a warp back into the cave (one more step north from it) and whose ledges (12..15,11) only drop south: the north
--     strip, Route 45 and Blackthorn are out of reach; the way on is Route 29 (back west).
-- (Corrected: the strip at (14,6) DOES run east onto a south-west pocket of Route 45, but only a
-- pocket; see jbypass_6. Blackthorn and the rest of Route 45 are out of reach.)
-- This test PASSES while the way is shut. If it starts failing, the route opened: tell Sasha.
-- When question 5 in docs/ditto/johto_scripting.md is decided, invert or remove it.
test(function()
    jbStart()
    expect(jbNoJohtoBadges(), "no Johto badge")
    warp(C.MAP_ROUTE_31, 30, 6)
    expect(kbExit(34, 5, KEY.UP, C.MAP_DARK_CAVE_VIOLET_ENTRANCE), "Route 31 into Dark Cave (" .. where() .. ")")
    -- Rock Smash is needed once: the rock at (16,14) blocks the way east along the cave's north half
    expect(not kbGo(25, 10, {replans = 6, quiet = true}) or at(C.MAP_DARK_CAVE_VIOLET_ENTRANCE) == false, "the way east is shut until the rock is smashed (" .. where() .. ")")
    if not at(C.MAP_DARK_CAVE_VIOLET_ENTRANCE) then warp(C.MAP_DARK_CAVE_VIOLET_ENTRANCE, 3, 15); wait(30) end
    expect(keObjectAt(16, 14) ~= nil, "the rock stands at (16,14)")
    expect(jbSmashFrom({{2, 14}, {10, 14}}, 15, 14, KEY.RIGHT, 16, 14), "smashed the rock at (16,14) (" .. where() .. ")")
    expect(jbVia({{22, 14}, {23, 9}, {27, 9}, {28, 12}, {30, 16}, {30, 19}, {30, 24}, {30, 30}, {32, 32}, {35, 32}}),
        "Violet-side cave: crossed to the Route 46 stairs (" .. where() .. ")")
    jbShot("jbypass_1_a")
    expect(kbExit(35, 33, KEY.DOWN, C.MAP_ROUTE_46), "out onto Route 46 (" .. where() .. ")")
    local px, py = pos()
    expect(px == 14 and py == 6, "the player stands just south of the cave door (14,5) (" .. where() .. ")")
    jbShot("jbypass_1_b")
    -- the door tile is a warp: the player can stand on it, but going on north from it takes them
    -- back into the cave instead of out onto the north strip
    expect(step(KEY.UP), "stepped onto the door tile (14,5)")
    step(KEY.UP); wait(60)
    expect(at(C.MAP_DARK_CAVE_VIOLET_ENTRANCE), "going on north from the door (14,5) goes back into the cave (" .. where() .. ")")
    -- and Route 46's south half cannot climb to the north: the ledges at (12..15,11) drop south only
    warp(C.MAP_ROUTE_46, 13, 12); wait(30)
    expect(at(C.MAP_ROUTE_46, 13, 12), "on Route 46 south of the ledges (" .. where() .. ")")
    expect(not step(KEY.UP), "the ledge at (13,11) cannot be climbed")
    expect(at(C.MAP_ROUTE_46, 13, 12), "still at (13,12) (" .. where() .. ")")
    jbShot("jbypass_1_c")
    -- the other stairs: the Blackthorn-side cave pocket
    warp(C.MAP_DARK_CAVE_VIOLET_ENTRANCE, 17, 2); wait(30)
    expect(kbExit(17, 1, KEY.UP, C.MAP_DARK_CAVE_BLACKTHORN_ENTRANCE), "up the stairs (17,1) into the Blackthorn-side cave (" .. where() .. ")")
    expect(not kbGo(23, 4, {replans = 6, quiet = true}), "no path from the arrival pocket to the Route 45 stairs (23,3)")
    local qx = pos()
    expect(at(C.MAP_DARK_CAVE_BLACKTHORN_ENTRANCE) and qx <= 5, "the player is still in the sealed pocket, x <= 5 (" .. where() .. ")")
    jbShot("jbypass_1_d")
end)
