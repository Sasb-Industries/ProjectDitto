-- KATE really hands over the SOFT SAND she offers; and the Slowpoke Well's head grunt spoken to from the
-- west still ends with Kurt beside the player, facing them.
test(function()
    ja2Start()
    ja2BeatMost()
    warp(C.MAP_ROUTE_34, 5, 51)
    wait(20); face(KEY.RIGHT); interact()
    ja2ReadAll(24); dismiss()
    expect(ja2Count(C.ITEM_SOFT_SAND) == 1, "SOFT SAND from KATE")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_SOFT_SAND_FROM_KATE), "flag set")
    interact()
    local again = ja2ReadAll(24); dismiss()
    expect(ja2Count(C.ITEM_SOFT_SAND) == 1 and ja2Has(again, "sorry"), "only once (got '" .. again:gsub("\n", " / ") .. "')")

    clearflag(C.FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS)
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_GRUNTM_1")))
    warp(C.MAP_SLOWPOKE_WELL_B1F, 4, 2)
    wait(30); face(KEY.RIGHT); interact()
    expect(kjtToBattle(900), "battle from the west (" .. where() .. ")")
    if not ktrInBattle() then return end
    for _ = 1, 400 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(16)
    end
    local bad = emu:read16(SYM.gDittoBadStepCount)
    local sawKurt = false
    for i = 1, 60 do
        if at(C.MAP_KURTS_HOUSE) and hascontrol() then break end
        local m = keMessage()
        if not sawKurt and m:find("KURT", 1, true) and at(C.MAP_SLOWPOKE_WELL_B1F) then
            wait(90)
            if keObjectAt(5, 2) then sawKurt = true; shot("jp2_4_kurt_west") end
        end
        hold(KEY.A, 4); wait(60)
    end
    expect(sawKurt, "Kurt came round to (5,2), beside the player")
    expect(at(C.MAP_KURTS_HOUSE) and hascontrol(), "woke in Kurt's house (" .. where() .. ")")
    expect(emu:read16(SYM.gDittoBadStepCount) == bad, "no bad step")
end)
