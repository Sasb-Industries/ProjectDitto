-- The level-curve tool (tools/ditto/check_level_curve.py) predicts the experience of a win
-- exactly: a level 50 Mewtwo, alone and holding nothing, beats Route 30's Bug Catcher Don.
local function exp1()
    local p = sym("gPlayerParty")
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    local pos = {0,0,0,0,0,0,1,1,2,3,2,3,1,1,2,3,2,3,1,1,2,3,2,3} -- where the growth block is
    return emu:read32(p + 0x20 + pos[personality % 24 + 1] * 12 + 4) ~ personality ~ otId
end

test(function()
    local f = io.popen("python3 " .. OUT .. "/../../tools/ditto/check_level_curve.py --exp TRAINER_JOHTO_BUG_CATCHER_DON")
    local predicted = tonumber(f:read("a"))
    f:close()
    newgame()
    givemon(C.SPECIES_MEWTWO, 50, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    repel()
    local before = exp1()
    expect(before == 156250, "a level 50 Mewtwo starts with 156250 experience (got " .. before .. ")")
    warp(C.MAP_ROUTE_30, 3, 12)
    go(1, 11)
    step(KEY.UP)
    expect(kjtToBattle(900), "Don's battle started (" .. where() .. ")")
    expect(ktrWinBattle(500), "won (" .. where() .. ")")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_BUG_CATCHER_DON"))), "Don is beaten")
    local gained = exp1() - before
    log("predicted " .. tostring(predicted) .. ", gained " .. gained)
    expect(gained == predicted, "the tool predicts the experience exactly: " .. tostring(predicted) .. ", gained " .. gained)
    shot("kcurve_after")
end)
