-- Walking around the islands: a house door and out again, a town-to-route connection both
-- ways, and a cave ladder.
test(function()
    newgame()
    expect(enterdoor(C.MAP_ONE_ISLAND, 19, 9, C.MAP_ONE_ISLAND_HOUSE1),
        "One Island: walked into the house (" .. where() .. ")")
    shot("ksev_house")
    expect(leavesouth(4, 7) and at(C.MAP_ONE_ISLAND), "left the house (" .. where() .. ")")

    warp(C.MAP_TWO_ISLAND, 38, 10)
    expect(goany(36, 0), "Two Island: reached the north edge (" .. where() .. ")")
    local m0 = map()
    step(KEY.UP); wait(40)
    expect(at(C.MAP_TWO_ISLAND_CAPE_BRINK), "walked north onto Cape Brink (" .. where() .. ")")
    step(KEY.DOWN); wait(40)
    expect(at(C.MAP_TWO_ISLAND), "walked back to Two Island (" .. where() .. ")")

    warp(C.MAP_MT_EMBER_SUMMIT_PATH_1F, 11, 2)
    expect(pushwarp(KEY.UP) and at(C.MAP_MT_EMBER_SUMMIT_PATH_2F),
        "Mt. Ember: took the ladder up (" .. where() .. ")")
    shot("ksev_ember_2f")
end)
