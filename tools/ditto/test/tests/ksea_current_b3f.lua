-- Seafoam Islands B3F: falling in from B2F's holes at (23,9)/(24,9) carries the player down the fast current
-- to B4F, unless both dam boulders have been pushed in (then the map switches to the "current stopped"
-- layout and the player stays).
test(function()
    kseaStart()
    -- no boulders: the current runs
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 23, 9)
    shot("ksea_b3f_1_landing")
    local m0 = map()
    expect(leftmap(m0, 900) and map() == C.MAP_SEAFOAM_ISLANDS_B4F, "the current carried the player down to B4F " .. where())
    shot("ksea_b3f_2_arrived_b4f")
    expect(not flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT), "B3F's current is not marked stopped")
    wait(120)
    expect(hascontrol(), "the player has control again " .. where())

    -- with both boulders there, the current is stopped
    kseaStart()
    clearflag(C.FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_1)
    clearflag(C.FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_2)
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 23, 9)
    wait(200)
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B3F, "with the dam in place the player stays on B3F " .. where())
    expect(flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT), "B3F's current is stopped")
    shot("ksea_b3f_3_stopped")
    expect(kbBehavior(23, 9) ~= 0x53 and kbBehavior(24, 9) ~= 0x53, "the tiles under the boulders are no longer current")
end)
