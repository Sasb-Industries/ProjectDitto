-- The Mt. Moon fossil left behind: Pewter's museum scientist gives it after Indigo, once, and Cinnabar revives it
-- even though the first fossil and the Old Amber are already done.
local function talk()
    face(KEY.UP); interact()
end

test(function()
    ka7Start(8)
    ka5FastText()
    setflag(C.FLAG_KANTO_GOT_FOSSIL_FROM_MT_MOON)
    setflag(C.FLAG_KANTO_GOT_DOME_FOSSIL) -- the Dome one was taken: he owes the Helix

    warp(C.MAP_PEWTER_CITY_MUSEUM_1F, 26, 5)
    talk(); shot("kan3_fossil_before_indigo"); dismiss(20)
    expect(ka7Count(C.ITEM_HELIX_FOSSIL) == 0 and not flag(C.FLAG_DITTO_SECOND_FOSSIL), "nothing before Indigo")

    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    talk(); wait(60); shot("kan3_fossil_offer")
    for _ = 1, 10 do press(KEY.A, 4, 60) end
    dismiss(20)
    expect(ka7Count(C.ITEM_HELIX_FOSSIL) == 1 and ka7Count(C.ITEM_DOME_FOSSIL) == 0, "the Helix Fossil, the one left behind")
    expect(flag(C.FLAG_DITTO_SECOND_FOSSIL), "flag set")
    talk(); shot("kan3_fossil_after"); dismiss(20)
    expect(ka7Count(C.ITEM_HELIX_FOSSIL) == 1, "only once")

    -- Cinnabar: Dome and Amber already revived, the Helix still goes in
    setflag(C.FLAG_KANTO_STORY_REVIVED_DOME)
    setflag(C.FLAG_KANTO_STORY_REVIVED_AMBER)
    warp(C.MAP_CINNABAR_ISLAND_POKEMON_LAB_EXPERIMENT_ROOM, 12, 5)
    -- he wanders: go to his spot, then try every side until the fossil is handed over
    go(12, 4)
    for i = 1, 120 do
        if ka7Count(C.ITEM_HELIX_FOSSIL) == 0 then break end
        if hascontrol() then face(({KEY.UP, KEY.LEFT, KEY.DOWN, KEY.RIGHT})[i % 4 + 1]) end
        hold(KEY.A, 4); wait(60)
    end
    dismiss(20)
    wait(100)
    shot("kan3_fossil_handed")
    expect(ka7Count(C.ITEM_HELIX_FOSSIL) == 0 and var(C.VAR_KANTO_STORY_FOSSIL_STATE) == 1
        and var(C.VAR_KANTO_STORY_FOSSIL_WHICH) == 1, "the scientist takes the second Mt. Moon fossil")
end)
