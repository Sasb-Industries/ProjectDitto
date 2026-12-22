-- Helpers for the ride and save tests (tests/krid_*.lua). Names start with "krid".

-- A real START-menu save, a reset and CONTINUE, then re-pin what a reset drops.
function kridSaveContinue(tag, weekday, hour)
    local m, x, y = map(), pos()
    ktowSaveContinue()
    ktrSetBattleStyle()
    kclkSet(weekday or 1, hour or 12)
    repel()
    wait(60)
    if tag then shot(tag) end
    local nx, ny = pos()
    expect(map() == m and nx == x and ny == y and hascontrol(), "continued where saved (" .. where() .. ")")
end

-- Loses a real wild battle with a hopeless lead and mashes A until the field is back.
function kridLoseWild(tag)
    local from = map()
    SYM_BCF = sym("gBattlerControllerFuncs")
    keSetHp(1, 1)
    cmd(14, C.SPECIES_MEWTWO, 100, 0)
    expect(ka2ToBattle(300), "a wild battle began (" .. where() .. ")")
    for _ = 1, 500 do
        if not ktrInBattle() and hascontrol() then break end
        hold(KEY.A, 4); wait(20)
    end
    wait(150)
    for _ = 1, 30 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(30)
    end
    if tag then shot(tag) end
    log("woke at " .. where() .. " from map " .. from)
    expect(hascontrol() and keHp(1) > 1, "woke, healed, with control (" .. where() .. ")")
end

function kridWeakLead()
    clearparty()
    givemon(C.SPECIES_MAGIKARP, 2, C.MOVE_SPLASH)
end
