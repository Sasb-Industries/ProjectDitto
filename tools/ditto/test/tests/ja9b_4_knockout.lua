-- CELEBI knocked out counts as lost: it is back after the Hoenn league. The league is already
-- beaten here, so the shrine offers it again at once.
test(function()
    ja9bStart()
    setflag(C.FLAG_SYS_GAME_CLEAR)
    setvar(C.VAR_JOHTO_CELEBI_CHAIN, 5)
    warp(C.MAP_ILEX_FOREST, 8, 23)
    face(KEY.UP); interact()
    for _ = 1, 30 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(70)
    end
    ja9ToBattle()
    emu:write16(sym("gBattleMons") + 0x58 + 0x28, 1) -- the foe's HP (battler 1)
    for _ = 1, 40 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(40)
    end
    expect(ja9BackToField(), "back in the forest")
    expect(ja9Outcome() == 1, "won: CELEBI fainted (" .. ja9Outcome() .. ")")
    expect(not flag(C.FLAG_JOHTO_STORY_CAUGHT_CELEBI), "not caught")
    face(KEY.UP); interact()
    for _ = 1, 30 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(70)
    end
    expect(ktrInBattle(), "it can be met again")
end)
