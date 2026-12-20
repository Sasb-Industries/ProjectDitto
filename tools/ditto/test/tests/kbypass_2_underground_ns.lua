-- BYPASS 2 (still possible, now harmless; kept as proof of the mechanics): from Vermilion,
-- Surf across Route 6's pond (surf at (12,26), land at (12,22)) reaches the Underground
-- Path's south door; the path comes out on Route 5 and Cerulean City. Since 2026-12-20
-- nothing reaches Vermilion before the S.S. Ticket (Route 2's Diglett's Cave pocket is
-- guarded, see kbypass_1), and by then Route 5's south road is open anyway, so the pond
-- skips nothing (check_kanto_gates.py: cerulean_south_road holds). The test starts in
-- Vermilion by warp.
test(function()
    kbStart()
    warp(C.MAP_VERMILION_CITY, 24, 3)
    expect(kbGo(24, 0), "Vermilion: walked to the north edge (" .. where() .. ")")
    step(KEY.UP); wait(40)
    expect(at(C.MAP_ROUTE6), "north onto Route 6 (" .. where() .. ")")
    expect(kbGo(12, 27), "Route 6: walked to the pond's south shore (" .. where() .. ")")
    expect(not surfing(), "on foot at the shore")
    expect(kbGo(12, 22), "Route 6: surfed across the pond and landed at (12,22) (" .. where() .. ")")
    expect(not surfing(), "on foot again north of the pond")
    shot("kbypass_2_route6_pond")
    expect(kbExit(19, 13, KEY.UP, C.MAP_UNDERGROUND_PATH_SOUTH_ENTRANCE), "into the Underground Path's south entrance (" .. where() .. ")")
    expect(kbExit(7, 4, KEY.UP, C.MAP_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL), "into the north-south tunnel (" .. where() .. ")")
    expect(kbExit(4, 3, KEY.UP, C.MAP_UNDERGROUND_PATH_NORTH_ENTRANCE), "walked the tunnel to its north end (" .. where() .. ")")
    shot("kbypass_2_tunnel_north")
    expect(kbExit(6, 8, KEY.DOWN, C.MAP_ROUTE5), "up out of the path onto Route 5 (" .. where() .. ")")
    expect(kbGo(29, 0), "Route 5: walked to the north edge (" .. where() .. ")")
    step(KEY.UP); wait(40)
    expect(at(C.MAP_CERULEAN_CITY) and hascontrol(), "and into Cerulean City (" .. where() .. ")")
    shot("kbypass_2_cerulean")
end)
