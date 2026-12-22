-- Friday's Lapras is caught with 31 in every IV and EVs 252 HP, 6 Speed, 252 Sp. Atk.
local function data(slot, field) cmd(20, slot, field); return emu:read16(SYM.gDittoTest + 12) end

test(function()
    ja2Start()
    ja2BeatMost()
    giveitem(C.ITEM_MASTER_BALL)
    kclkSet(5, 12)
    warp(C.MAP_UNION_CAVE_B2F, 11, 33)
    face(KEY.UP); step(KEY.UP); face(KEY.UP); interact()
    SYM_BCF = sym("gBattlerControllerFuncs")
    for _ = 1, 120 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(25)
    end
    expect(kitmWaitBattleMenu(), "the action menu is up")
    shot("ksml_lapras_battle")
    ja9Catch()
    expect(ja9BackToField(), "back")
    wait(30)
    expect(data(2, 11 --[[MON_DATA_SPECIES]]) == C.SPECIES_LAPRAS, "Lapras is in the party")
    local want = {
        {39 --[[MON_DATA_HP_IV]], 31}, {40 --[[MON_DATA_ATK_IV]], 31}, {41 --[[MON_DATA_DEF_IV]], 31},
        {42 --[[MON_DATA_SPEED_IV]], 31}, {43 --[[MON_DATA_SPATK_IV]], 31}, {44 --[[MON_DATA_SPDEF_IV]], 31},
        {26 --[[MON_DATA_HP_EV]], 252}, {27 --[[MON_DATA_ATK_EV]], 0}, {28 --[[MON_DATA_DEF_EV]], 0},
        {29 --[[MON_DATA_SPEED_EV]], 6}, {30 --[[MON_DATA_SPATK_EV]], 252}, {31 --[[MON_DATA_SPDEF_EV]], 0},
    }
    for i, w in ipairs(want) do
        local got = data(2, w[1])
        expect(got == w[2], "stat " .. i .. " is " .. w[2] .. " (" .. got .. ")")
    end
    expect(data(2, 56 --[[MON_DATA_LEVEL]]) == 55, "Lv 55")
    log("max HP " .. data(2, 58 --[[MON_DATA_MAX_HP]]) .. " SpA " .. data(2, 62 --[[MON_DATA_SPATK]]))
end)
