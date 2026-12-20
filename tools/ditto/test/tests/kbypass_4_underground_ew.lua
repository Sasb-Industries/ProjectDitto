-- BYPASS 4 (documents CURRENT behaviour; if Sasha closes this bypass, invert or remove it):
-- from Lavender Town, Route 8's two cut trees (47,12) and (33,15) lead to the Underground
-- Path's east door; the path comes out on Route 7, and Celadon City is reached with no
-- badge, around Saffron's gates.
test(function()
    kbStart()
    warp(C.MAP_LAVENDER_TOWN, 2, 11)
    expect(kbGo(0, 11), "Lavender: walked to the west edge (" .. where() .. ")")
    step(KEY.LEFT); wait(40)
    expect(at(C.MAP_ROUTE8), "west onto Route 8 (" .. where() .. ")")
    expect(kbCut(47, 12), "Route 8: cut the tree at (47,12) (" .. where() .. ")")
    expect(kbCut(33, 15), "Route 8: cut the tree at (33,15) (" .. where() .. ")")
    shot("kbypass_4_route8_cut")
    expect(kbExit(13, 4, KEY.UP, C.MAP_UNDERGROUND_PATH_EAST_ENTRANCE), "into the Underground Path's east entrance (" .. where() .. ")")
    expect(kbExit(7, 4, KEY.UP, C.MAP_UNDERGROUND_PATH_EAST_WEST_TUNNEL), "into the east-west tunnel (" .. where() .. ")")
    expect(kbExit(3, 4, KEY.LEFT, C.MAP_UNDERGROUND_PATH_WEST_ENTRANCE), "walked the tunnel to its west end (" .. where() .. ")")
    shot("kbypass_4_tunnel_west")
    expect(kbExit(6, 8, KEY.DOWN, C.MAP_ROUTE7), "out of the path onto Route 7 (" .. where() .. ")")
    expect(kbGo(0, 5), "Route 7: walked to the west edge (" .. where() .. ")")
    step(KEY.LEFT); wait(40)
    expect(at(C.MAP_CELADON_CITY) and hascontrol(), "and into Celadon City (" .. where() .. ")")
    shot("kbypass_4_celadon")
end)
