-- Suicune is caught with a ball; then it is gone for good, as when beaten. A whiteout leaves it.
test(function()
    ja9Ready()
    giveitem(C.ITEM_MASTER_BALL)
    warp(C.MAP_TIN_TOWER_1F, 9, 15)
    ja9ToBattle()
    ja9Catch()
    for i = 1, 60 do -- EUSINE and the sages, page by page
        if not ktrInBattle() then
            if hascontrol() then break end
            wait(90); shot(string.format("ja9_eusine_%02d", i))
        end
        hold(KEY.B, 4); wait(30)
    end
    expect(ja9BackToField(), "back in the field")
    local n = emu:read8(SYM.gPlayerPartyCount)
    expect(n == 2, "Suicune joined the party (" .. n .. ")")
    local m = kitmMon(1) -- slots count from 0
    expect(m.species == C.SPECIES_SUICUNE, "it is Suicune (" .. tostring(m.species) .. " vs " .. C.SPECIES_SUICUNE .. ")")
    for i = 1, 60 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(50)
    end
    expect(flag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE) and flag(C.FLAG_JOHTO_HIDE_TIN_TOWER_1F_SUICUNE), "gone")
    shot("ja9_suicune_caught")
    kclkRelease()
end)
