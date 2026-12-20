-- Seafoam Islands: once the boulders dam the currents, the "current stopped" layouts load and the
-- still water joins what the currents kept apart (a flood fill over the layouts gives the same split: first the chamber is cut off, then joined).
--   B3F: the south-east chamber (and its ladder at (31,16)) joins the west side where the ladder to B4F is.
--   B4F: the pocket the holes from B3F land in (8,17) joins the stairs (15,9).
test(function()
    -- B3F as it is at first: fast currents
    kseaStart()
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 12, 10)
    local before = kseaCurrentTiles()
    expect(before > 0, "B3F has fast current tiles at first (" .. before .. ")")
    expect(not flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT), "and is not stopped")

    -- the dam boulders are in: current stopped, the layout without currents
    clearflag(C.FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_1)
    clearflag(C.FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_2)
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 12, 10)
    expect(flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT), "B3F is stopped")
    local after = kseaCurrentTiles()
    expect(after < before, "B3F has fewer current tiles (" .. after .. " < " .. before .. ")")
    shot("ksea_cross_1_b3f_stopped")
    expect(goany(29, 15), "from beside the west ladder to the south-east chamber over still water " .. where())
    shot("ksea_cross_2_b3f_se_chamber")
    -- and it stays stopped on the next visit, with Route 20 no longer resetting the boulders
    warp(C.MAP_ROUTE20, 72, 15); wait(30)
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 12, 10)
    expect(flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT) and kseaCurrentTiles() == after, "B3F stays stopped after leaving the cave")

    -- B4F: first the pocket at the landing, current running
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 8, 16)
    local b4before = kseaCurrentTiles()
    expect(b4before > 0 and not flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT), "B4F has currents at first (" .. b4before .. ")")
    clearflag(C.FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_1)
    clearflag(C.FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_2)
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 8, 17)
    wait(200)
    expect(flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT), "B4F is stopped")
    expect(kseaCurrentTiles() < b4before, "B4F has fewer current tiles (" .. kseaCurrentTiles() .. " < " .. b4before .. ")")
    shot("ksea_cross_3_b4f_stopped")
    local reached = goany(15, 10) or goany(15, 8) or goany(14, 9) or goany(16, 9)
    expect(reached, "from the landing pocket to the stairs at (15,9) over still water " .. where())
    shot("ksea_cross_4_b4f_stairs")
end)
