-- Story thread: row07, played as tests/ja7_boss.lua plays it, with the new pages watched.
-- The top office: the executive, then GIOVANNI, who escapes; the Director's CLEAR BELL; the tower is
-- normal again, with no second run.
test(function()
    kthrWatch({row07 = "A test, nothing more"})
    ja7Takeover()
    setvar(C.VAR_JOHTO_A7_TOWER_SCENE, 1)
    ja7Unbeat(C.TRAINER_JOHTO_EXECUTIVEM_1)
    ja7Unbeat(C.TRAINER_DITTO_GIOVANNI_TOWER)
    warp(C.MAP_RADIO_TOWER_5F, 16, 4)
    step(KEY.DOWN); wait(60)
    shot("ja7_boss_1")
    local b = 0
    for k = 1, 28 do
        b = b + ja6Mash(10)
        shot("ja7_boss_step" .. k)
    end
    b = b + ja7Mash(30)
    shot("ja7_boss_after")
    expect(b == 2, "two battles (" .. b .. ")")
    expect(ja7Beaten(C.TRAINER_JOHTO_EXECUTIVEM_1) and ja7Beaten(C.TRAINER_DITTO_GIOVANNI_TOWER), "both beaten")
    expect(flag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED) and not flag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER), "cleared")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_CLEAR_BELL) and ka2KeyItemCount(C.ITEM_CLEAR_BELL) == 1, "CLEAR BELL")
    expect(var(C.VAR_JOHTO_A7_TOWER_SCENE) == 2, "done")
    expect(flag(C.FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SUPER_NERD_BLOCKS_GYM), "Blackthorn's gym is unblocked")
    step(KEY.UP); step(KEY.DOWN); expect(ja7Mash(4) == 0, "does not repeat")
    -- everything is normal again
    warp(C.MAP_RADIO_TOWER_1F, 8, 5)
    shot("ja7_after_1f")
    expect(not flag(C.FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS) and flag(C.FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER), "civilians back")
    warp(C.MAP_RADIO_TOWER_2F, 0, 3); shot("ja7_after_2f")
    step(KEY.UP); step(KEY.UP); step(KEY.UP); wait(120)
    expect(map() == C.MAP_RADIO_TOWER_3F, "stairs open " .. where())
    ja7Talk(C.MAP_RADIO_TOWER_5F, 3, 5, KEY.DOWN); shot("ja7_after_director"); ja7Mash(6)
    expect(ka2KeyItemCount(C.ITEM_CLEAR_BELL) == 1, "one bell")
    expect(kthrSaw("row07") > 0, "row07: the line was shown (" .. kthrSaw("row07") .. " pages)")
end)
