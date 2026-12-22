-- Route 5's Day-Care: leave one, walk, save and reload, too little money, a full party, collect.
test(function()
    kansReady()
    local M = C.MAP_ROUTE5_POKEMON_DAY_CARE
    warp(M, 4, 6)
    local m = kansMan()
    shot("kans_daycare_offer")
    expect(m:find("DAY") or m:find("raise"), "the man: " .. m)
    expect(kansPlay(), "only one POKéMON: he refuses")
    expect(ka1PartyCount() == 1, "still one")

    givemon(C.SPECIES_PIDGEY, 10, C.MOVE_TACKLE)
    kansMan(); kansLeave(2)
    shot("kans_daycare_left")
    expect(kansPlay(), "he takes it")
    expect(ka1PartyCount() == 1, "PIDGEY is with him (" .. ka1PartyCount() .. ")")
    local s0 = kansDaycareSteps()
    for _ = 1, 3 do walk(KEY.LEFT, 2); walk(KEY.RIGHT, 2) end
    local s1 = kansDaycareSteps()
    expect(s1 >= s0 + 10, "walking counts (" .. s0 .. " to " .. s1 .. ")")
    m = kansMan(); shot("kans_daycare_early"); 
    for _ = 1, 30 do if hascontrol() then break end; hold(KEY.B, 4); wait(80) end
    expect(hascontrol(), "declined the early return")

    kansSetDaycareSteps(6000) -- the rest of the walk
    ja9bSaveContinue()
    expect(kansDaycareSteps() >= 6000, "saved and reloaded (" .. kansDaycareSteps() .. ")")

    ja6SetMoney(50)
    kansMan(); shot("kans_daycare_grown")
    expect(kansUntil("money"), "told: " .. keMessage())
    shot("kans_daycare_poor")
    expect(kansPlay(), "closes")
    expect(ka1PartyCount() == 1 and ktrMoney() == 50, "no money, no POKéMON")

    ja6SetMoney(20000)
    for _ = 1, 5 do givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE) end
    kansMan()
    expect(kansUntil("no room"), "full: " .. keMessage()); shot("kans_daycare_full")
    expect(kansPlay(), "closes")
    expect(ka1PartyCount() == 6 and ktrMoney() == 20000, "full party: not returned")

    clearparty(); givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    kansMan()
    expect(kansUntil("PIDGEY back"), "returned: " .. keMessage()); shot("kans_daycare_thanks")
    expect(kansPlay(), "closes")
    local sp, lvl = ka1PartySpecies(2)
    expect(ka1PartyCount() == 2 and sp == C.SPECIES_PIDGEY, "PIDGEY is back")
    expect(lvl and lvl > 10, "it grew (Lv " .. tostring(lvl) .. ")")
    expect(ktrMoney() == 20000 - 100 - 100 * (lvl - 10), "fee for " .. (lvl - 10) .. " levels (" .. ktrMoney() .. ")")
    expect(kitmHasMove(1, C.MOVE_QUICK_ATTACK), "learned QUICK ATTACK on the way")
    m = kansMan()
    expect(m:find("DAY"), "empty again: " .. m)
end)
