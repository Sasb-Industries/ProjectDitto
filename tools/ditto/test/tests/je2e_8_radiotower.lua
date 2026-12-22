-- END TO END, part 8 (Johto): the Radio Tower takeover. Goldenrod, the tower's left side, the fake
-- director (BASEMENT KEY), the Underground (rival, switches), the Director in the warehouse (CARD KEY),
-- the shutter, the executives, GIOVANNI, the CLEAR BELL. No flag is set by hand.
local function hop(x, y, mapName)
    for _ = 1, 4 do
        if ke2eHere() == mapName then break end
        ke2eUseWarp(x, y)
        if not ke2eControl() then ke2eAdvance() end
    end
    if not expect(ke2eHere() == mapName, "through " .. x .. "," .. y .. " to " .. mapName .. " (" .. where() .. ")") then
        error("lost; " .. where())
    end
end
local function walkTo(x, y, what)
    for _ = 1, 4 do
        if ke2eGo(x, y) then break end
        if not ke2eControl() then ke2eAdvance() end
    end
    local px, py = pos()
    expect(px == x and py == y, what .. " (" .. where() .. ")")
end
-- Talks to whoever stands at (nx, ny) from the tile below, on the floor the player is on.
local function talkUp(nx, ny, what)
    walkTo(nx, ny + 1, "beside " .. what)
    face(KEY.UP); interact(); ke2eAdvance()
end
local function switch(x, y)
    walkTo(x, y, "to the switch at " .. x .. "," .. y)
    face(KEY.UP)
    for _ = 1, 3 do hold(KEY.A, 4); wait(200) end
    dismiss(10)
end

test(function()
    je2eLoad(7)
    expect(flag(C.FLAG_BADGE_JOHTO_7_GET) and flag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER), "part 7's end state")
    -- over the west edge by hand (the router cannot cross this seam)
    expect(ke2eGo(1, 7), "to Mahogany's west edge (" .. where() .. ")")
    for _ = 1, 8 do
        if ke2eHere() == "Route42" and pos() <= 57 then break end
        step(KEY.LEFT)
        if not ke2eControl() then ke2eAdvance() end
    end
    ke2eAvoid = {DarkCaveVioletEntrance = true, DarkCaveBlackthornEntrance = true, MountMortar1FOutside = true}
    je2eTo("RadioTower1F", nil, nil, "from Mahogany to the Radio Tower")
    ke2eAvoid = nil
    je2eShot("100_tower_1f")

    -- ---- up the left side to the fake director ----
    je2eTo("RadioTower2F", nil, nil, "up to 2F")
    je2eTo("RadioTower3F", nil, nil, "up to 3F")
    -- too early: the shutter is shut and the right-hand stairs cut off
    expect(not flag(C.FLAG_JOHTO_A7_USED_CARD_KEY) and ja7Solid(15, 4), "the shutter is shut")
    expect(not ja7Reach(17, 1, {{0, 0}, {7, 0}}), "no way to the right-hand stairs")
    walkTo(14, 3, "to the card slot")
    face(KEY.UP); interact(); dismiss()
    expect(ja7Solid(15, 4), "still shut without the CARD KEY")
    je2eShot("101_shutter_shut")
    je2eTo("RadioTower4F", nil, nil, "up to 4F")
    je2eTo("RadioTower5F", nil, nil, "up to 5F")
    if var(C.VAR_JOHTO_A7_TOWER_SCENE) == 0 then
        for _ = 1, 4 do
            ke2eGo(0, 4)
            if not ke2eControl() then ke2eAdvance() end
            if var(C.VAR_JOHTO_A7_TOWER_SCENE) == 1 then break end
        end
    end
    expect(flag(C.FLAG_JOHTO_A7_BEAT_FAKE_DIRECTOR) and ja1Count(C.ITEM_BASEMENT_KEY) == 1, "BASEMENT KEY")
    je2eShot("102_fake_director")

    -- ---- the Underground ----
    je2eTo("GoldenrodCity", nil, nil, "out to the Underground's entrance")
    -- (during the takeover a Rocket and a sign seal the south stairs off from the tower, as in
    -- Crystal: the north ones are the way down)
    walkTo(9, 6, "to the north stairs")
    hop(9, 5, "GoldenrodUndergroundSwitchRoomEntrances")
    hop(21, 25, "GoldenrodUnderground")
    walkTo(18, 7, "to the basement door")
    face(KEY.UP); interact(); ke2eAdvance()
    expect(flag(C.FLAG_JOHTO_A7_USED_BASEMENT_KEY), "the door opens with the key")
    hop(18, 6, "GoldenrodUnderground")
    je2eShot("103_lower_level")
    hop(22, 27, "GoldenrodUndergroundSwitchRoomEntrances")
    -- the rival waits on the way
    walkTo(19, 4, "past the rival")
    ke2eAdvance()
    expect(var(C.VAR_JOHTO_A7_UNDERGROUND_RIVAL) == 1, "SILVER's scene")
    je2eShot("104_rival")
    -- too early: the way to the warehouse is shut until the switches
    expect(not ja7Reach(22, 11), "no way to the warehouse yet")
    switch(2, 2); switch(10, 2); switch(16, 2)
    expect(var(C.VAR_JOHTO_A7_SWITCH_POSITION) == 6, "switches 3, 2, 1")
    walkTo(22, 11, "to the warehouse")
    hop(22, 10, "GoldenrodUndergroundWarehouse")
    talkUp(12, 8, "the Director")
    expect(flag(C.FLAG_JOHTO_A7_GOT_CARD_KEY) and ja1Count(C.ITEM_CARD_KEY) == 1, "CARD KEY")
    je2eShot("105_card_key")
    hop(17, 2, "GoldenrodDeptStoreB1F")
    -- on to the elevator and up (the router's picture of B1F has the shutter still down)
    local m0 = map()
    expect(go(9, 5, {replans = 40}), "across B1F to the elevator (" .. where() .. ")")
    step(KEY.UP); hold(KEY.UP, 20); wait(150)
    expect(map() ~= m0 and ke2eHere() == "GoldenrodDeptStoreElevator", "into the elevator (" .. where() .. ")")
    walkTo(3, 1, "to the elevator's panel")
    face(KEY.UP); interact(); wait(120)
    for _ = 1, 5 do hold(KEY.DOWN, 4); wait(20) end
    hold(KEY.A, 4); wait(300)
    walkTo(2, 2, "to the elevator's door")
    step(KEY.DOWN); hold(KEY.DOWN, 20)
    wait(120)
    expect(ke2eHere() == "GoldenrodDeptStore1F", "out on 1F (" .. where() .. ")")
    je2eShot("105b_dept_1f")

    -- ---- back up the tower ----
    je2eTo("RadioTower3F", 14, 3, "back to the card slot")
    face(KEY.UP); interact(); ke2eAdvance()
    expect(flag(C.FLAG_JOHTO_A7_USED_CARD_KEY) and not ja7Solid(15, 4), "the shutter opens")
    je2eShot("106_shutter_open")
    hop(17, 0, "RadioTower4F")
    hop(12, 0, "RadioTower5F")
    for _ = 1, 4 do
        if var(C.VAR_JOHTO_A7_TOWER_SCENE) == 2 then break end
        ke2eGo(16, 6)
        if not ke2eControl() then ke2eAdvance() end
    end
    expect(flag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED) and not flag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER), "the tower is cleared")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_CLEAR_BELL) and ja1Count(C.ITEM_CLEAR_BELL) == 1, "CLEAR BELL")
    je2eShot("107_cleared")
    walkTo(12, 1, "to the stairs down")
    local m = map()
    step(KEY.UP); if map() == m then hold(KEY.UP, 20) end
    wait(120); ke2eAdvance()
    expect(ke2eHere() == "RadioTower4F", "down to 4F (" .. where() .. ")")
    hop(17, 0, "RadioTower3F")
    walkTo(6, 3, "back through the shutter")
    je2eTo("GoldenrodCity", nil, nil, "out into Goldenrod")
    expect(not flag(C.FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS), "the city's people are back")
    je2eSave(8)
end)
