-- Losing to Suicune: the player whites out and the meeting plays again on the next visit.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MAGIKARP, 5)
    ktrSetBattleStyle(); kjtBeatAll(); repel(); kclkSet(1, 12)
    warp(C.MAP_TIN_TOWER_1F, 9, 15)
    ja9ToBattle()
    for _ = 1, 80 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    for _ = 1, 60 do
        hold(KEY.A, 4); wait(60)
        if not ktrInBattle() and hascontrol() then break end
    end
    expect(map() ~= C.MAP_TIN_TOWER_1F, "whited out (" .. where() .. ")")
    expect(not flag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE), "Suicune is still there")
    givemon(C.SPECIES_MAGIKARP, 5)
    warp(C.MAP_TIN_TOWER_1F, 9, 15)
    ja9ToBattle()
    expect(ktrEnemy(1) == C.SPECIES_SUICUNE, "the meeting plays again")
    shot("ja9_suicune_again")
end)
