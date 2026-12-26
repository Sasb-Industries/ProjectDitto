-- KIYO makes three stats perfect, one after the other: right foes, nothing else about the party changes.
test(function()
    newgame()
    kmstReady(70, C.MOVE_AERIAL_ACE)
    local before, xp = kmstIVs(0)
    local money = ktrMoney()
    for n, stat in ipairs({1, 2, 3}) do
        kmstTalk()
        if n == 1 then
            expect(kmstUntil("thought about our battle"), "the offer comes first"); wait(200); shot("kmst_offer_a")
            expect(kmstUntil("no other after it"), "he says it is the only one"); wait(200); shot("kmst_first_a")
        end
        expect(kmstPick(stat), "asked for the stat"); 
        if not kmstWinStat(stat) then shot("kmst_stuck_a"); return end
        expect(kmstUntil("nothing left to show"), "he says so"); wait(200); shot("kmst_won_a"); dismiss()
        before[stat] = 31
        local now, xpNow = kmstIVs(0)
        expect(table.concat(now, " ") == table.concat(before, " "), "IVs " .. table.concat(now, " "))
        expect(xpNow == xp, "no experience")
    end
    expect(ktrMoney() == money, "no money")
    expect(kmstParty() == 2 and keHp(2) == 3, "the rest of the party is as it was")
    expect(flag(C.FLAG_DITTO_MASTER_HAS_PUPIL), "he has his pupil")
    kmstTalk(); kmstPick(1)
    expect(kmstUntil("add nothing to that"), "a perfect stat is refused"); wait(200); shot("kmst_perfect_a")
end)
