-- CELEBI knocked out or run from is gone for good, as HO-OH and LUGIA are.
test(function()
    ja9bStart()
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)
    setvar(C.VAR_JOHTO_CELEBI_CHAIN, 4)
    giveitem(C.ITEM_GS_BALL)
    warp(C.MAP_ILEX_FOREST, 8, 23)
    face(KEY.UP); interact()
    for _ = 1, 60 do
        wait(70)
        if ktrInBattle() then break end
        hold(KEY.A, 4)
    end
    ja9ToBattle()
    expect(ja9Run(), "ran from CELEBI")
    expect(ja9BackToField(), "back in the forest")
    wait(60)
    expect(ja9bChain() == 5 and ja2Count(C.ITEM_GS_BALL) == 0, "the BALL is spent")
    expect(keObjectAt(8, 26) == nil and keObjectAt(8, 29) == nil and at(C.MAP_ILEX_FOREST, 8, 24), "no KURT (" .. where() .. ")")
    shot("ja9b_3_ran")
    step(KEY.UP); face(KEY.UP); interact()
    local t = ja9bScene()
    expect(not ja2Has(t, "hole") and not ktrInBattle(), "no second CELEBI")
end)
