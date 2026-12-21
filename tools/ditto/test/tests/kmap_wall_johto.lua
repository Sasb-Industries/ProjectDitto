-- The wall map in Johto is the Johto map made from Crystal's town map, with the head icon
-- on New Bark Town. Routes 26 to 28 and the League gate are Johto's too.
test(function()
    newgame()
    warp(C.MAP_NEW_BARK_TOWN, 13, 6)
    kmapOpenWallMap()
    shot("kmap_wall_johto")
    expect(kmapWhichPicture() == "johto", "the wall map in New Bark Town is Johto's picture (" .. kmapWhichPicture() .. ")")
    local px, py = kmapPlayerIcon()
    expect(px == 21 and py == 12, "the head icon is on New Bark Town's cell (21,12) (" .. tostring(px) .. "," .. tostring(py) .. ")")
    expect(kmapCloseWallMap() and at(C.MAP_NEW_BARK_TOWN, 13, 6), "B closes the wall map (" .. where() .. ")")
    for _, m in ipairs({{C.MAP_ROUTE_26, 10, 10, "route26"}, {C.MAP_ROUTE_27, 20, 10, "route27"}, {C.MAP_ROUTE_28, 10, 10, "route28"}, {C.MAP_VICTORY_ROAD_GATE, 5, 5, "league_gate"}}) do
        warp(m[1], m[2], m[3])
        kmapOpenWallMap()
        shot("kmap_wall_johto_" .. m[4])
        expect(kmapWhichPicture() == "johto", m[4] .. ": the wall map is Johto's picture (" .. kmapWhichPicture() .. ")")
        local x, y = kmapPlayerIcon()
        log(m[4] .. " head icon " .. tostring(x) .. "," .. tostring(y))
        kmapCloseWallMap()
    end
end)
