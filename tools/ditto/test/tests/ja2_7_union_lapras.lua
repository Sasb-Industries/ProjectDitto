-- Union Cave B2F: the Lapras shows up on Fridays only, once a day, at Lv 57 (top of the bugsy stage's
-- wild band); clearing the daily flag brings it back.
test(function()
    ja2Start()
    ja2BeatMost()
    kclkSet(2, 12)    -- Tuesday
    warp(C.MAP_UNION_CAVE_B2F, 11, 33)
    expect(keObjectAt(11, 31) == nil, "no Lapras on a Tuesday")
    kclkSet(5, 12)    -- Friday
    warp(C.MAP_UNION_CAVE_B2F, 11, 33)
    wait(20)
    expect(keObjectAt(11, 31) ~= nil, "Lapras is on the water on a Friday")
    shot("ja2_7_lapras_friday")
    face(KEY.UP); step(KEY.UP)
    face(KEY.UP); interact()
    local began = false
    for _ = 1, 120 do
        if ktrInBattle() then began = true; break end
        hold(KEY.A, 4); wait(25)
    end
    expect(began, "a wild battle began")
    local sp, lvl = ktrEnemy(1)
    expect(sp == C.SPECIES_LAPRAS and lvl == 57, "Lapras Lv 57 (" .. tostring(sp) .. " Lv" .. tostring(lvl) .. ")")
    expect(ktrWinBattle(600), "won the battle")
    wait(60); dismiss()
    expect(flag(C.FLAG_DAILY_JOHTO_A2_UNION_CAVE_LAPRAS), "today's flag is set")
    expect(keObjectAt(11, 31) == nil or keObjectAt(11, 31).invisible, "Lapras is gone")
    warp(C.MAP_UNION_CAVE_B2F, 11, 33)
    expect(keObjectAt(11, 31) == nil, "not back the same Friday")
    clearflag(C.FLAG_DAILY_JOHTO_A2_UNION_CAVE_LAPRAS)    -- (the daily flag is cleared at midnight by the engine, tested in the clock tests)
    warp(C.MAP_UNION_CAVE_B2F, 11, 33)
    expect(keObjectAt(11, 31) ~= nil, "back on the next Friday")
end)
