-- (256 is the R button.) Fly on the Sevii Islands: its own map with only the visited islands, no mainland; the mainland map
-- offers no island; 4-7 on further pages after Indigo; the ferry still brings the player home.
local function which()
    for name, f in pairs({kanto = "kanto_map.bin", s123 = "sevii123_map.bin", s45 = "sevii45_map.bin",
                          s67 = "sevii67_map.bin"}) do
        if kmapTilemapDiff(f) == 0 then return name end
    end
    return "unknown"
end

local function find(page)
    -- the cursor cell of the lit marker furthest from the cursor's start, or nil
    local can = kmapFlyMarkers()
    local t = {}
    for _, c in ipairs(can) do t[#t + 1] = c end
    table.sort(t, function(a, b) return a[1] < b[1] end)
    return t
end

test(function()
    ksstStart(7)
    clearparty()
    kmapFlyKit()
    setvar(C.VAR_KANTO_SEVII, 5)
    giveitem(C.ITEM_TRI_PASS)
    expect(not flag(C.FLAG_KANTO_VISITED_ONE_ISLAND), "no island visited yet")
    warp(C.MAP_THREE_ISLAND, 20, 10)
    warp(C.MAP_ONE_ISLAND, 14, 8)
    expect(flag(C.FLAG_KANTO_VISITED_ONE_ISLAND) and flag(C.FLAG_KANTO_VISITED_THREE_ISLAND)
           and not flag(C.FLAG_KANTO_VISITED_TWO_ISLAND), "visits are remembered")

    kmapOpenFly()
    shot("ksst_fly_123")
    expect(which() == "s123", "the Sevii map (" .. which() .. ")")
    local lit = find()
    expect(#lit == 2, "two islands lit: One and Three (" .. #lit .. ")")
    hold(256, 4); wait(150)
    expect(which() == "s123", "no other page before Indigo (" .. which() .. ")")
    local one = {kmapCursor()}
    local three = lit[2]
    expect(kmapMoveTo(three[1], three[2]), "cursor to Three Island")
    press(KEY.A, 1, 60)
    expect(kmapWaitFlight(C.MAP_THREE_ISLAND), "flew to Three Island (" .. where() .. ")")
    shot("ksst_fly_landed_three")
    kmapOpenFly()
    expect(kmapMoveTo(one[1], one[2]), "cursor to One Island")
    press(KEY.A, 1, 60)
    expect(kmapWaitFlight(C.MAP_ONE_ISLAND), "flew back to One Island (" .. where() .. ")")

    -- the ferry brings the player home, and the mainland map has no island
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    ksstSail(0)
    expect(at(C.MAP_VERMILION_CITY), "ferry home (" .. where() .. ")")
    kmapOpenFly()
    expect(which() == "kanto", "Kanto's map on the mainland (" .. which() .. ")")
    shot("ksst_fly_kanto")
    hold(256, 4); wait(150)
    expect(which() == "kanto", "R does nothing in Kanto")
    kmapCloseFly()

    -- after Indigo: pages
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    setflag(C.FLAG_DITTO_SEVII_4567_OPEN)
    warp(C.MAP_SEVEN_ISLAND, 12, 10)
    setflag(C.FLAG_KANTO_STORY_FOUR_ISLAND_RIVAL); setflag(C.FLAG_KANTO_STORY_SIX_ISLAND_RIVAL) -- their scenes are kslt_rival's
    warp(C.MAP_FOUR_ISLAND, 12, 20)
    kmapOpenFly()
    shot("ksst_fly_45")
    expect(which() == "s45", "Four Island opens on the 4-5 page (" .. which() .. ")")
    local four = {kmapCursor()}
    hold(256, 4); wait(200)
    shot("ksst_fly_67")
    expect(which() == "s67", "R: the 6-7 page (" .. which() .. ")")
    local seven = find()
    expect(#seven == 1, "only Seven Island lit (" .. #seven .. ")")
    expect(kmapMoveTo(seven[1][1], seven[1][2]), "cursor to Seven Island")
    press(KEY.A, 1, 60)
    expect(kmapWaitFlight(C.MAP_SEVEN_ISLAND), "flew from Four to Seven Island (" .. where() .. ")")
    kmapOpenFly()
    expect(which() == "s67", "opens on the player's page (" .. which() .. ")")
    hold(256, 4); wait(200)
    expect(which() == "s123", "R wraps to 1-3 (" .. which() .. ")")
    shot("ksst_fly_123_from_seven")
    kmapCloseFly()
    expect(hascontrol() and at(C.MAP_SEVEN_ISLAND), "B closes it (" .. where() .. ")")

    -- a wall map / dungeon on the islands shows the Sevii picture
    warp(C.MAP_THREE_ISLAND_BERRY_FOREST, 20, 20)
    kmapOpenWallMap()
    shot("ksst_wall_berry")
    expect(which() == "s123", "wall map in Berry Forest (" .. which() .. ")")
    expect(kmapCloseWallMap(), "closed")
end)
