-- The takeover Rockets are at 65-70: the fake director (executive M3) sends out a Weezing at 66, and a
-- Radio Tower grunt (M10, 4F) is at 65 or above.
local function firstFoe(tag)
    SYM_BCF = sym("gBattlerControllerFuncs")
    for _ = 1, 60 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(kitmWaitBattleMenu(), "battle menu " .. tag)
    local sp, lvl = ktrEnemy(1)
    expect(lvl >= 65 and lvl <= 70, tag .. " level " .. tostring(lvl) .. " is 65-70")
    shot("jans_4_" .. tag)
    return lvl
end

test(function()
    ja7Takeover()
    ja7Unbeat(C.TRAINER_JOHTO_EXECUTIVEM_3)
    warp(C.MAP_RADIO_TOWER_5F, 0, 2)
    step(KEY.DOWN); wait(60)
    expect(firstFoe("director") == 66, "the director's lead is 66")
end)
