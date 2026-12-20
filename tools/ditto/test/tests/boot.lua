-- The game boots straight into Littleroot Town through the test hook, and the route
-- tester (a development aid) is standing where it should be.
test(function()
    newgame()
    expect(at(C.MAP_LITTLEROOT_TOWN, 10, 12), "a new game starts in Littleroot Town at (10,12) (" .. where() .. ")")
    expect(go(10, 16), "the player can walk to the tile above the route tester (" .. where() .. ")")
    interact()
    shot("boot_route_tester")
    expect(dismiss() > 0, "the route tester speaks")
end)
