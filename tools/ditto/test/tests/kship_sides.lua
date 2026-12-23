-- The other ways in: talking to the quay's sailor (from above and from the west), and the
-- sailor who slides over from the left-hand side of the B1F passage.
test(function()
    kshipReady(true)
    kclkSet(1, 12)
    for _, from in ipairs({{6, 14, KEY.DOWN, "above"}, {5, 15, KEY.RIGHT, "west"}}) do
        warp(C.MAP_OLIVINE_PORT, from[1], from[2])
        face(from[3]); interact()
        kshipRead()
        hold(KEY.A, 4)
        kshipRead()
        waitmap(C.MAP_FAST_SHIP_1F, 900); kshipSettle()
        expect(at(C.MAP_FAST_SHIP_1F, 25, 3), "boarded talking from " .. from[4] .. "; " .. where())
    end
    warp(C.MAP_FAST_SHIP_B1F, 31, 8)
    step(KEY.UP); wait(90); kshipSettle()
    shot("kship_sides_right")
    expect(walk(KEY.UP, 2) == 0, "the sailor slides over to the right-hand side; " .. where())
    walk(KEY.LEFT, 1); wait(90); kshipSettle()
    expect(walk(KEY.UP, 2) == 0, "and back to the left; " .. where())
    shot("kship_sides_left")
    kclkRelease()
end)
