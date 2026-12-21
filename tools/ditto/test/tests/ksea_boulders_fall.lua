-- Seafoam Islands: a boulder pushed onto a hole falls to the floor below. 1F's two boulders go down
-- to B1F, B1F's to B2F, B2F's to B3F; each shows on the floor below only once it has fallen.
test(function()
    kseaStart()
    warp(C.MAP_SEAFOAM_ISLANDS_1F, 22, 13)
    expect(kseaBoulderAt(22, 12) and kseaBoulderAt(32, 9), "1F shows both boulders " .. where())
    shot("ksea_fall_1_1f")

    -- boulder 1: north to (22,8), then west into the hole at (21,8)
    expect(kseaPush(22, 13, KEY.UP, 22, 12, 4), "pushed north")
    expect(kseaBoulderAt(22, 8), "the boulder is at (22,8) " .. where())
    expect(kseaPush(23, 8, KEY.LEFT, 22, 8, 1), "pushed west")
    shot("ksea_fall_2_1f_after")
    expect(not kseaBoulderAt(21, 8) and not kseaBoulderAt(22, 8), "the boulder fell through the hole at (21,8)")
    expect(kseaBoulderAt(32, 9), "the other 1F boulder stayed")
    expect(map() == C.MAP_SEAFOAM_ISLANDS_1F, "the player is still on 1F " .. where())

    -- boulder 2: north to (32,8), west x2 into the hole at (30,8)
    expect(kseaPush(32, 10, KEY.UP, 32, 9, 1), "pushed north")
    expect(kseaBoulderAt(32, 8), "the second boulder is at (32,8) " .. where())
    expect(kseaPush(33, 8, KEY.LEFT, 32, 8, 2), "pushed west")
    expect(not kseaBoulderAt(30, 8) and not kseaBoulderAt(31, 8) and not kseaBoulderAt(32, 8), "boulder 2 fell")

    -- B1F: both boulders are there now
    warp(C.MAP_SEAFOAM_ISLANDS_B1F, 21, 10)
    expect(kseaBoulderAt(22, 8) and kseaBoulderAt(30, 8), "B1F shows both fallen boulders " .. where())
    shot("ksea_fall_3_b1f")
    expect(kseaPush(21, 8, KEY.RIGHT, 22, 8, 1), "pushed east")
    expect(not kseaBoulderAt(22, 8) and not kseaBoulderAt(23, 8), "B1F boulder 1 fell")
    warp(C.MAP_SEAFOAM_ISLANDS_B1F, 31, 9)
    expect(kseaPush(31, 8, KEY.LEFT, 30, 8, 2), "pushed west")
    expect(not kseaBoulderAt(30, 8) and not kseaBoulderAt(29, 8) and not kseaBoulderAt(28, 8), "B1F boulder 2 fell")

    -- B2F
    warp(C.MAP_SEAFOAM_ISLANDS_B2F, 21, 9)
    expect(kseaBoulderAt(22, 8) and kseaBoulderAt(30, 8), "B2F shows both fallen boulders " .. where())
    shot("ksea_fall_4_b2f")
    expect(kseaPush(21, 8, KEY.RIGHT, 22, 8, 2), "pushed east")
    expect(not kseaBoulderAt(22, 8) and not kseaBoulderAt(23, 8) and not kseaBoulderAt(24, 8), "B2F boulder 1 fell")
    warp(C.MAP_SEAFOAM_ISLANDS_B2F, 31, 9)
    expect(kseaPush(31, 8, KEY.LEFT, 30, 8, 3), "pushed west")
    expect(not kseaBoulderAt(30, 8) and not kseaBoulderAt(28, 8) and not kseaBoulderAt(27, 8), "B2F boulder 2 fell")

    -- B3F: the two boulders now dam the current at (23,8) and (24,8)
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 20, 10)
    expect(kseaBoulderAt(23, 8) and kseaBoulderAt(24, 8), "B3F shows the two dam boulders " .. where())
    shot("ksea_fall_5_b3f")
end)
