-- Area 7, Power Plant: Zapdos (legendary, Lv 55 = top of the area's band + 5) and the two Electrode (Lv 50)
-- are real battles; each is gone for good once beaten.
local function fight(x, y, side)
    expect(talkto(x, y), "reached the static at (" .. x .. "," .. y .. ") " .. where())
    local began = false
    for _ = 1, 120 do
        if ktrInBattle() then began = true; break end
        hold(KEY.A, 4); wait(25)
    end
    expect(began, "its battle started")
    local sp, lvl = ktrEnemy(1)
    return sp, lvl
end

test(function()
    ka7Start(7)
    ka5FastText()
    warp(C.MAP_POWER_PLANT, 5, 14)
    expect(objat(5, 11) ~= nil, "Zapdos is standing at (5,11)")
    shot("ka7_pp_1_zapdos")
    local sp, lvl = fight(5, 11)
    expect(sp == C.SPECIES_ZAPDOS and lvl == 55, "Zapdos, Lv 55 (species " .. tostring(sp) .. ", Lv " .. tostring(lvl) .. ")")
    shot("ka7_pp_2_battle")
    expect(ktrWinBattle(1200), "beat Zapdos")
    wait(60); dismiss(40)
    expect(flag(C.FLAG_KANTO_HIDE_ZAPDOS), "Zapdos is hidden for good")
    expect(objat(5, 11) == nil, "and its sprite is gone")
    shot("ka7_pp_3_gone")

    warp(C.MAP_POWER_PLANT, 24, 38)
    sp, lvl = fight(30, 38)
    expect(sp == C.SPECIES_ELECTRODE and lvl == 50, "Electrode, Lv 50 (species " .. tostring(sp) .. ", Lv " .. tostring(lvl) .. ")")
    expect(ktrWinBattle(800), "beat the Electrode")
    wait(60); dismiss(40)
    expect(flag(C.FLAG_KANTO_HIDE_POWER_PLANT_ELECTRODE_1) and objat(30, 38) == nil, "Electrode 1 is gone")
    expect(not flag(C.FLAG_KANTO_HIDE_POWER_PLANT_ELECTRODE_2), "Electrode 2 is still waiting")
end)
