-- The Space Center multi battle beside Steven against Maxie and Tabitha's new teams, with nothing
-- healed or forced. Three level 100 Pokemon: the bot only uses first moves, and at level 85 it won
-- 3 of 7 on one build and 0 of 7 on the next, so it says nothing about how hard the fight is.
MAX_FRAMES = 60 * 60 * 40

test(function()
    khrStart()
    setflag(C.FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE)
    warp(C.MAP_MOSSDEEP_CITY_GYM, 23, 9)
    face(KEY.UP)
    talkto(23, 7)
    khrRun(1500)
    warp(C.MAP_MOSSDEEP_CITY, 43, 21)
    khrStepInto(KEY.LEFT, 2)
    warp(C.MAP_MOSSDEEP_CITY_SPACE_CENTER_2F, 13, 8)
    khrRun(1500, true)
    expect(var(C.VAR_MOSSDEEP_SPACE_CENTER_STATE) == 2, "three grunts beaten")

    clearparty()
    givemon(C.SPECIES_SWAMPERT, 100, C.MOVE_SURF, C.MOVE_EARTHQUAKE, C.MOVE_ICE_BEAM, C.MOVE_PROTECT)
    givemon(C.SPECIES_MANECTRIC, 100, C.MOVE_THUNDERBOLT, C.MOVE_CRUNCH, C.MOVE_THUNDER_WAVE, C.MOVE_PROTECT)
    givemon(C.SPECIES_GARDEVOIR, 100, C.MOVE_PSYCHIC, C.MOVE_MOONBLAST, C.MOVE_CALM_MIND, C.MOVE_PROTECT)

    for _ = 1, 3 do
        talkto(1, 8)
        if not hascontrol() then break end
    end
    for _ = 1, 60 do
        hold(KEY.A, 4); wait(30)
        if (emu:read32(SYM.gMain + 4) & ~1) ~= (sym("CB2_Overworld") & ~1) then break end
    end
    wait(120)
    for i = 1, 3 do
        hold(KEY.A, 4); wait(30); hold(KEY.A, 4); wait(40)
        if i < 3 then hold(KEY.DOWN, 4); wait(20) end
    end
    hold(KEY.A, 4); wait(60)
    for _ = 1, 100 do if ktrInBattle() then break end; hold(KEY.A, 4); wait(20) end
    expect(ktrInBattle(), "the multi battle started")
    wait(200)
    -- Maxie's three fill enemy slots 1-3 and Tabitha's slots 4-6.
    local want = {{C.SPECIES_HOUNDOOM, 86}, {C.SPECIES_SHIFTRY, 86}, {C.SPECIES_CAMERUPT, 87},
                  {C.SPECIES_CROBAT, 84}, {C.SPECIES_AGGRON, 83}, {C.SPECIES_ZANGOOSE, 85}}
    for i, w in ipairs(want) do
        local level = klegHbEnemy(i)
        expect(ktrEnemy(i) == w[1] and level == w[2], "enemy " .. i .. ": " .. ktrEnemy(i) .. " at " .. level)
    end
    khrShot("kleg_hb_multi")
    klegHbFight(3, "mossdeep")
    khrRun(2500)
    expect(flag(C.FLAG_DEFEATED_MAGMA_SPACE_CENTER), "Maxie and Tabitha beaten")
    khrShot("kleg_hb_space_done")
end)
