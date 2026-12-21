-- Seafoam Islands B3F and B4F: the holes at (6,18) and (9,18) on B3F drop the player onto B4F's current,
-- which dumps them on land; boulders pushed into those two holes land on B4F at (8,18) and (9,18), and with
-- both there B4F's current is stopped.
test(function()
    kseaStart()
    -- falling in with no boulders on B4F: carried along the current and dumped on land, in control
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 8, 17)
    shot("ksea_b4f_1_landing")
    wait(400)
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B4F and hascontrol(), "the current carried the player round and let go " .. where())
    local x, y = pos()
    expect(not surfing(), "on foot again at (" .. x .. "," .. y .. ")")
    expect(not flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT), "B4F is not stopped")
    shot("ksea_b4f_2_dumped")

    -- B3F: the two boulders over the holes
    kseaStart()
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 6, 15)
    expect(kseaBoulderAt(6, 17) and kseaBoulderAt(12, 16) and kseaBoulderAt(9, 16), "B3F shows its four boulders " .. where())
    shot("ksea_b4f_3_b3f")
    expect(kseaPush(6, 16, KEY.DOWN, 6, 17, 1), "pushed the boulder at (6,17) down")
    expect(not kseaBoulderAt(6, 17) and not kseaBoulderAt(6, 18), "it fell through the hole at (6,18)")
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B3F, "the player stayed on B3F " .. where())
    -- the boulder at (12,16) can only go down from (12,15), inside the nook the boulders at (12,16) and
    -- (13,16) plug: push the one at (13,16) up into the nook first, then walk in beside it. A boulder that
    -- fell stays gone (its hide flag is set, as in FireRed, until Route 20 resets the puzzle) and the B4F boulder
    -- it revealed stays, so the second visit starts with the first boulder done.
    warp(C.MAP_SEAFOAM_ISLANDS_B2F, 21, 9)
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 13, 18)
    expect(not kseaBoulderAt(6, 17) and kseaBoulderAt(12, 16), "the fallen boulder stays gone, the others are still there " .. where())
    expect(kseaPush(13, 17, KEY.UP, 13, 16, 2), "pushed the boulder at (13,16) up into the nook")
    expect(kseaBoulderAt(13, 14), "it is at (13,14) " .. where())
    expect(kseaPush(12, 15, KEY.DOWN, 12, 16, 1), "pushed the boulder at (12,16) down")
    expect(kseaBoulderAt(12, 17), "it is at (12,17) " .. where())
    expect(kseaPush(13, 17, KEY.LEFT, 12, 17, 3), "pushed it west along row 17")
    expect(kseaBoulderAt(9, 17), "it is at (9,17) " .. where())
    -- the decoy at (9,16) is above it: shove it one tile west, then push the boulder down the hole
    expect(kseaPush(10, 16, KEY.LEFT, 9, 16, 1), "pushed the decoy at (9,16) west")
    expect(kseaBoulderAt(8, 16) and not kseaBoulderAt(9, 16), "it is at (8,16) " .. where())
    expect(kseaPush(9, 16, KEY.DOWN, 9, 17, 1), "pushed the boulder down")
    expect(not kseaBoulderAt(9, 17) and not kseaBoulderAt(9, 18), "it fell through the hole at (9,18)")
    shot("ksea_b4f_4_b3f_done")

    -- B4F now shows both boulders and stops the current
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 8, 16)
    wait(30)
    expect(kseaBoulderAt(8, 18) and kseaBoulderAt(9, 18), "B4F shows the two boulders " .. where())
    expect(flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT), "B4F's current is stopped")
    shot("ksea_b4f_5_stopped")
    -- and a fall into the holes' landing no longer rides a current
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 8, 17)
    wait(300)
    local x2, y2 = pos()
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B4F and hascontrol() and x2 == 8 and y2 == 17, "the player stays where they landed " .. where())
end)
