-- Hoenn return: Tate and Liza, Team Magma walking into the Space Center, the three grunts, the
-- multi battle beside Steven against Maxie and Tabitha, and Dive at Steven's house.
test(function()
    khrStart()
    givemon(C.SPECIES_LATIAS, 100, C.MOVE_PSYCHIC, C.MOVE_SURF)
    setflag(C.FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE)
    warp(C.MAP_MOSSDEEP_CITY_GYM, 23, 9)
    face(KEY.UP)
    talkto(23, 7)
    khrRun(1500)
    expect(flag(C.FLAG_BADGE07_GET), "Tate and Liza beaten: Mind Badge")
    expect(var(C.VAR_MOSSDEEP_CITY_STATE) == 1, "Magma state armed")
    khrShot("tate")

    warp(C.MAP_MOSSDEEP_CITY, 43, 21)
    khrStepInto(KEY.LEFT, 2)
    expect(var(C.VAR_MOSSDEEP_CITY_STATE) == 2, "Magma walk into the Space Center")
    khrShot("magma_enter")

    warp(C.MAP_MOSSDEEP_CITY_SPACE_CENTER_2F, 13, 8)
    khrRun(1500, true)
    expect(var(C.VAR_MOSSDEEP_SPACE_CENTER_STATE) == 2, "three grunts beaten (" .. var(C.VAR_MOSSDEEP_SPACE_CENTER_STATE) .. ")")
    khrShot("grunts")

    for _ = 1, 3 do
        talkto(1, 8)
        if not hascontrol() then break end
    end
    -- the story, then "ready?" (YES) and the party-choice screen
    for _ = 1, 60 do
        hold(KEY.A, 4); wait(30)
        if (emu:read32(SYM.gMain + 4) & ~1) ~= (sym("CB2_Overworld") & ~1) then break end
    end
    wait(120)
    khrShot("choose")
    for i = 1, 3 do
        hold(KEY.A, 4); wait(30); hold(KEY.A, 4); wait(40)
        if i < 3 then hold(KEY.DOWN, 4); wait(20) end
    end
    hold(KEY.A, 4); wait(60)
    for _ = 1, 100 do if ktrInBattle() then break end; hold(KEY.A, 4); wait(20) end
    expect(ktrInBattle(), "the multi battle started")
    local lvl = emu:read8(sym("gPlayerParty") + 3 * 100 + 0x54)
    khrShot("multi")
    expect(lvl == 85, "Steven's Metang is level 85 (" .. lvl .. ")")
    khrRun(2500)
    expect(flag(C.FLAG_DEFEATED_MAGMA_SPACE_CENTER), "Maxie beaten at the Space Center")
    expect(var(C.VAR_STEVENS_HOUSE_STATE) == 1, "Steven waits at home")
    khrShot("space_done")

    warp(C.MAP_MOSSDEEP_CITY_STEVENS_HOUSE, 4, 8)
    khrRun()
    expect(flag(C.FLAG_RECEIVED_HM_DIVE) and hmcount(C.ITEM_HM08) == 1, "Steven gave Dive")
    khrShot("dive")
end)
