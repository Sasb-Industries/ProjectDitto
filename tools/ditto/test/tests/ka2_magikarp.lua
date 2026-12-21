-- Route 4's Magikarp salesman: pays 500, gives a Magikarp at level 32 (this stage's wild
-- level), once only; refuses without the money; does not take the money on NO.
test(function()
    ka2Ready()
    warp(C.MAP_ROUTE4_POKEMON_CENTER_1F, 6, 7)
    local n0 = ka2PartyCount()

    -- Too poor
    ka2SetMoney(300)
    expect(talkto(1, 3), "walked up to the salesman (" .. where() .. ")")
    ka2ToQuestion()
    shot("ka2_magikarp_ask")
    press(KEY.A, 1, 120) -- YES
    shot("ka2_magikarp_poor")
    dismiss()
    expect(ka2PartyCount() == n0 and ka2Money() == 300 and not flag(C.FLAG_KANTO_BOUGHT_MAGIKARP),
           "with 300 he sells nothing and takes nothing")

    -- Says no
    ka2SetMoney(2000)
    expect(talkto(1, 3), "talked again")
    ka2ToQuestion()
    press(KEY.DOWN, 1, 10); press(KEY.A, 1, 60) -- NO
    dismiss()
    expect(ka2PartyCount() == n0 and ka2Money() == 2000 and not flag(C.FLAG_KANTO_BOUGHT_MAGIKARP),
           "saying NO costs nothing")

    -- Buys
    expect(talkto(1, 3), "talked a third time")
    ka2ToQuestion()
    press(KEY.A, 1, 160) -- YES: pays, fanfare and "paid an outrageous"
    shot("ka2_magikarp_paid")
    for _ = 1, 12 do
        if ka2PartyCount() > n0 then break end
        wait(30)
    end
    advance()
    local sp, lv = ka2Mon(ka2PartyCount())
    expect(ka2PartyCount() == n0 + 1 and sp == C.SPECIES_MAGIKARP and lv == 32,
           "a level 32 Magikarp joined the party (" .. tostring(sp) .. " lv " .. tostring(lv) .. ")")
    expect(ka2Money() == 1500, "the money went from 2000 to 1500 (" .. ka2Money() .. ")")
    expect(flag(C.FLAG_KANTO_BOUGHT_MAGIKARP), "the bought flag is set")

    -- Once only
    expect(talkto(1, 3), "talked a fourth time")
    wait(60)
    shot("ka2_magikarp_refund")
    dismiss()
    expect(ka2PartyCount() == n0 + 1 and ka2Money() == 1500, "no second Magikarp, no refund")
end)
