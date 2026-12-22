-- END TO END, part 9 (Johto): Route 44, the Ice Path (four boulders, then the slide), Blackthorn,
-- the gym's boulders, CLAIR, the Dragon's Den, the Shrine's test, the RISINGBADGE, TM55 and HM10.
-- No flag is set by hand. The boulder routes and the quiz picks are those of the ja8 tests.
local KEYS = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
local function bail(c, what)
    if not expect(c, what .. " (" .. where() .. ")") then error("lost; " .. where()) end
end
local function goTo(x, y, what)
    for _ = 1, 4 do
        if je2eSlide(x, y) then break end
        if not ke2eControl() then ke2eAdvance() end
    end
    local px, py = pos()
    bail(px == x and py == y, what)
end
local function hop(x, y, mapName)
    for _ = 1, 4 do
        if ke2eHere() == mapName then break end
        ke2eUseWarp(x, y)
        if not ke2eControl() then ke2eAdvance() end
    end
    bail(ke2eHere() == mapName, "through " .. x .. "," .. y .. " to " .. mapName)
end
-- ja8Route, but STRENGTH is switched on by talking to the first boulder, as a player does
local function route(r, label)
    local m0 = map()
    local on = false
    local ex, ey = pos()
    for i = 1, #r do
        local c = r:sub(i, i)
        if c == c:upper() then
            local d = ({U = {0, -1}, D = {0, 1}, L = {-1, 0}, R = {1, 0}})[c]
            ex, ey = ex + d[1], ey + d[2]
            if not step(KEYS[c]) then
                -- a step can be swallowed while a boulder is still settling: once more
                shot("je2e_route_retry"); wait(60)
                if not ke2eControl() then ke2eAdvance() end
                local x, y = pos()
                if x ~= ex or y ~= ey then step(KEYS[c]) end
            end
        else
            if not on then
                face(KEYS[c:upper()]); interact(); ke2eAdvance(); on = true
            end
            hold(KEYS[c:upper()], 12); wait(70)
        end
        local x, y = pos()
        bail(x == ex and y == ey and map() == m0, label .. ": after step " .. i)
        if not ke2eControl() then shot("je2e_route_scene"); ke2eAdvance() end
    end
end

-- Starts Surf facing dir from where the player stands, rides to (tx, ty).
local function surfTo(dir, tx, ty, what)
    face(dir); interact(); ke2eAdvance()
    bail(surfing(), "surfing")
    ke2eSurf = true
    bail(ke2eGo(tx, ty), what)
end
local function toDenMouth()
    ke2eSurf = false
    bail(ke2eGo(13, 14), "to the water west of the gym")
    surfTo(KEY.UP, 20, 3, "across the water to the Den's mouth")
end
local function fromDenMouth()
    surfTo(KEY.DOWN, 13, 14, "back across the water")
end
test(function()
    je2eLoad(8); repel() -- SHORTCUT (as part 3): no wild Pokemon on the long walks
    expect(flag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED) and not flag(C.FLAG_BADGE_JOHTO_8_GET), "part 8's end state")

    -- ---- east again, to the Ice Path ----
    ke2eAvoid = {DarkCaveVioletEntrance = true, DarkCaveBlackthornEntrance = true, MountMortar1FOutside = true}
    je2eTo("Route42", 59, 7, "back along Route 42")
    for _ = 1, 8 do
        local x = pos()
        if ke2eHere() == "MahoganyTown" and x >= 4 then break end
        step(KEY.RIGHT); wait(10)
        if not ke2eControl() then ke2eAdvance() end
    end
    ke2eAvoid = nil
    je2eTo("IcePath1F", nil, nil, "Route 44 to the Ice Path")
    je2eShot("120_ice_path")
    goTo(37, 6, "across the ice of 1F")
    hop(37, 5, "IcePathB1F")

    -- ---- the four boulders ----
    route("ULLUUUUUUUUUURURRRDDDDDDRRrRURdDdDdDRDDLuURUlLlLlLlLlLRRDDLLLULUURdDLDr", "boulder 3")
    wait(60); ke2eAdvance()
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_3) == true, "boulder 3 fell")
    route("RDRRDDRRRDRRRRRRRRUULULLLUULUUULuUuULUUURRDDlLDLuUuULUrRrRLDDRRUuULLUURRRDl", "boulder 1")
    wait(60); ke2eAdvance()
    route("ULLLLLLDLLDDDDDDDRRRUlLlLDLuUuUuURUULdDRDlLULd", "boulder 2")
    wait(60); ke2eAdvance()
    route("DRDDDRRRRDDDDDDDRRRRRRRRUULUUURUULUUrRURdDdDdDdDdDLDLDDRRURUlLlLlLULdDRDlLlLl", "boulder 4")
    wait(60); ke2eAdvance()
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_1) and flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_2)
        and flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_4), "boulders 1, 2 and 4 fell")
    je2eShot("121_boulders_down")
    -- (the ladder is on the way there: the slide takes it)
    je2eSlide(17, 4); wait(60)
    if ke2eHere() == "IcePathB1F" then hop(17, 3, "IcePathB2FMahoganySide") end
    bail(ke2eHere() == "IcePathB2FMahoganySide", "down the ladder")
    local rocks = {["11,3"] = true, ["4,7"] = true, ["3,12"] = true, ["12,13"] = true}
    bail(je2eSlide(9, 10, rocks), "the slide between the fallen boulders")
    step(KEY.DOWN); wait(150); ke2eAdvance()
    bail(ke2eHere() == "IcePathB3F", "down to B3F")
    hop(15, 5, "IcePathB2FBlackthornSide")
    -- the last three ladders: walk (or slide) onto each
    local function ladder(x, y, mapName)
        for _ = 1, 4 do
            je2eSlide(x, y); wait(150)
            if ke2eHere() == mapName then break end
            if not ke2eControl() then ke2eAdvance() end
        end
        bail(ke2eHere() == mapName, "on to " .. mapName)
    end
    ladder(3, 15, "IcePathB1F")
    ladder(5, 25, "IcePath1F")
    goTo(36, 26, "out of the Ice Path")
    step(KEY.DOWN); wait(150)
    if ke2eHere() ~= "BlackthornCity" then hold(KEY.DOWN, 20); wait(150) end
    bail(ke2eHere() == "BlackthornCity", "into Blackthorn")
    je2eShot("122_blackthorn")

    -- ---- too early: the Dragon's Den before CLAIR ----
    toDenMouth()
    expect(keObjectAt(20, 2) ~= nil, "her grandfather stands in the way")
    face(KEY.UP); interact(); ke2eAdvance()
    expect(not step(KEY.UP) and ke2eHere() == "BlackthornCity", "the Den is shut before CLAIR")

    -- ---- the gym ----
    fromDenMouth()
    ke2eSurf = false
    bail(ke2eGo(18, 12), "to the gym door")
    step(KEY.UP); wait(150)
    bail(ke2eHere() == "BlackthornGym1F", "into the gym")
    expect(not ke2eGo(5, 4, {tries = 2}), "CLAIR cannot be reached before the boulders fall")
    local routes = {"DDRRDDDDRRRUUUUUULUUUUUUrRrRrRd", "UUURRuUuULdDd", "DDRRDDDDRRRRRdDdDdDLDLuUuUuUuUuUuUuUuUuULUrRr"}
    local fell = {C.FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_1, C.FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_2,
                  C.FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_3}
    for i, r in ipairs(routes) do
        hop(1, 7, "BlackthornGym2F")
        route(r, "gym boulder " .. i)
        wait(60); ke2eAdvance()
        expect(flag(fell[i]), "gym boulder " .. i .. " fell")
        if i < 3 then
            goTo(1, 8, "back to the ladder")
            hop(1, 7, "BlackthornGym1F")
        end
    end
    goTo(7, 8, "across 2F")
    hop(7, 9, "BlackthornGym1F")
    bail(kbGo(5, 4, {replans = 60}), "over the fallen boulders to CLAIR")
    face(KEY.UP); interact()
    je2eBattle("123_clair", "CLAIR")
    expect(flag(C.FLAG_JOHTO_A8_BEAT_CLAIR) and not flag(C.FLAG_BADGE_JOHTO_8_GET), "beaten, but no badge yet")
    -- out the way she was reached: up to 2F, across it, down the first ladder
    bail(kbGo(7, 8, {replans = 60}), "back to the ladder by CLAIR")
    hop(7, 9, "BlackthornGym2F")
    goTo(1, 8, "back across 2F")
    hop(1, 7, "BlackthornGym1F")
    bail(kbGo(5, 16, {replans = 60}), "back to the door")

    -- ---- the Den and the Shrine ----
    step(KEY.DOWN)
    if ke2eHere() ~= "BlackthornCity" then hold(KEY.DOWN, 20) end
    wait(150)
    bail(ke2eHere() == "BlackthornCity", "out of the gym")
    toDenMouth()
    expect(keObjectAt(20, 2) == nil, "the grandfather has stepped aside")
    -- into the cave, its first ladder (to another part of the same floor), then down
    ke2eSurf = false
    bail(ke2eGo(20, 2), "up to the cave mouth")
    step(KEY.UP); wait(150)
    bail(ke2eHere() == "DragonsDen1F", "into the Den")
    bail(kbGo(3, 4), "to the ladder")
    step(KEY.UP); wait(150)
    local x, y = pos(); bail(y > 8, "down the ladder")
    bail(kbGo(5, 14), "to the stairs")
    step(KEY.DOWN)
    for _ = 1, 3 do
        wait(60)
        if ke2eHere() == "DragonsDenB1F" then break end
        hold(KEY.DOWN, 20)
    end
    wait(150)
    bail(ke2eHere() == "DragonsDenB1F", "down into the Den")
    je2eShot("124_den")
    -- across the lake: down the whirlpool at (10,20), round to the shrine's island
    local function enterShrine()
        for _ = 1, 4 do
            if kbGo(19, 30) then break end
            shot("je2e_lake_stuck"); wait(120); ke2eAdvance(); repel()
        end
        bail(kbGo(19, 30), "across the lake to the shrine")
        step(KEY.UP)
        for _ = 1, 3 do
            wait(60)
            if ke2eHere() == "DragonShrine" then break end
            hold(KEY.UP, 20)
        end
        bail(ke2eHere() == "DragonShrine", "into the shrine")
    end
    bail(kbGo(13, 6), "to the shore")
    face(KEY.RIGHT); interact(); ke2eAdvance()
    bail(kbGo(10, 19), "across to the whirlpool")
    face(KEY.DOWN); interact(); ke2eAdvance(); wait(60)
    enterShrine()
    wait(300)
    local picks = {{"to you?", 0}, {"win battles", 0}, {"wish to", 1}, {"raising", 0}, {"important?", 1}}
    local q, n = 1, 0
    while n < 400 and not (q == 6 and hascontrol()) do
        n = n + 1
        if ja8MenuOpen() then
            local p = picks[q]
            bail(p and ja3Text():gsub("\n", " "):find(p[1], 1, true), "question " .. q)
            wait(30)
            for _ = 1, p[2] do hold(KEY.DOWN, 4); wait(20) end
            hold(KEY.A, 4); wait(60)
            q = q + 1
        else
            hold(KEY.A, 4); wait(50)
        end
    end
    ke2eAdvance()
    expect(flag(C.FLAG_BADGE_JOHTO_8_GET), "RISINGBADGE")
    je2eShot("125_badge")
    bail(kbGo(4, 9), "to the shrine's door")
    step(KEY.DOWN)
    for _ = 1, 3 do
        wait(60)
        if ke2eHere() == "DragonsDenB1F" then break end
        hold(KEY.DOWN, 20)
    end
    wait(150)
    bail(ke2eHere() == "DragonsDenB1F", "out of the shrine")
    ke2eAdvance()
    expect(flag(C.FLAG_JOHTO_A8_GOT_TM55) and hmcount(C.ITEM_TM55) == 1, "TM55 from CLAIR")

    -- ---- the elder's gifts on the next visit ----
    enterShrine()
    wait(150); step(KEY.UP); step(KEY.UP)
    bail(kbGo(5, 2), "up to the elder")
    face(KEY.UP); interact(); ke2eAdvance()
    expect(hmcount(C.ITEM_HM10) == 1 and flag(C.FLAG_DITTO_RECEIVED_HM10), "HM10 Rock Climb")
    je2eShot("126_hm10")
    je2eSave(9)
end)
