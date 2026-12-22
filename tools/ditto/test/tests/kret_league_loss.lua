-- Kanto return: losing in the middle of the four wakes the player at Indigo, and the run starts
-- again from Lorelei with every door shut.
test(function()
    kretStart(8)
    warp(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 3)
    expect(go(4, 2) and pushwarp(KEY.UP, 200), "into the first room (" .. where() .. ")")
    kretAdvance(100)
    expect(go(6, 6), "up to Lorelei (" .. where() .. ")")
    face(KEY.UP); hold(KEY.A, 4); wait(100)
    expect(kretFight(), "Lorelei battles")
    kretAdvance(200)
    expect(flag(C.FLAG_KANTO_STORY_DEFEATED_LORELEI), "Lorelei beaten")
    go(6, 3)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM), "into Bruno's (" .. where() .. ")")
    kretAdvance(100)
    go(6, 6)
    face(KEY.UP); hold(KEY.A, 4); wait(100)
    -- hand Bruno the battle: every other Pokemon fainted, the lead on 1 HP with no PP
    for i = 2, 3 do emu:write16(sym("gPlayerParty") + (i - 1) * 100 + 86, 0) end
    emu:write16(sym("gPlayerParty") + 86, 1)
    for _ = 1, 400 do if ktrInBattle() then break end hold(KEY.A, 4); wait(16) end
    for _ = 1, 600 do
        if not ktrInBattle() and hascontrol() then break end
        if ktrInBattle() then for i = 0, 3 do emu:write8(sym("gBattleMons") + 0x24 + i, 0) end end
        hold(KEY.A, 4); wait(16)
    end
    shot("kret_league_loss_whiteout")
    kretAdvance(200)
    shot("kret_league_loss_woke")
    expect(at(C.MAP_INDIGO_PLATEAU_EXTERIOR) or at(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F), "woke at Indigo (" .. where() .. ")")
    expect(not flag(C.FLAG_DITTO_INDIGO_CLEARED), "not cleared")
    warp(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 3)
    expect(not flag(C.FLAG_KANTO_STORY_DEFEATED_LORELEI) and var(C.VAR_KANTO_LEAGUE_ROOM) == 0, "the run is reset")
    go(4, 2)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM), "back in (" .. where() .. ")")
    kretAdvance(100)
    go(6, 3)
    expect(not (pushwarp(KEY.UP, 100) and at(C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM)), "Lorelei's far door is shut again (" .. where() .. ")")
end)
