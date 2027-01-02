-- Crystal's hop tiles are real Emerald ledges: one way, landing where Crystal lands. Route 27's two that
-- skipped Tohjo Falls are closed.
test(function()
    newgame()
    warp(C.MAP_ROUTE_29, 24, 7)
    expect(step(KEY.DOWN) and at(C.MAP_ROUTE_29, 24, 8), "Route 29: (24,7) to (24,8) is a plain step (" .. where() .. ")")
    step(KEY.DOWN); wait(30)
    shot("johto_ledge_route29")
    expect(at(C.MAP_ROUTE_29, 24, 10), "Route 29: hopping south from (24,8) lands on (24,10) (" .. where() .. ")")
    expect(not step(KEY.UP), "and the ledge cannot be climbed back (" .. where() .. ")")

    -- Route 27's ledges east of Tohjo Falls are solid cliff here (the falls are the only way through).
    warp(C.MAP_ROUTE_27, 31, 8)
    expect(not step(KEY.LEFT), "Route 27: no hop west from (31,8) (" .. where() .. ")")
    expect(not step(KEY.DOWN), "nor south (" .. where() .. ")")
    shot("johto_ledge_route27")
end)
