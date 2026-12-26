-- After the Indigo league: all six stats at Lv 100, and then he has nothing left to teach.
test(function()
    newgame()
    kmstReady(100, C.MOVE_AERIAL_ACE)
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    for stat = 1, 6 do
        kmstTalk()
        expect(kmstPick(stat), "asked for " .. KMST_STATS[stat])
        if not kmstWinStat(stat, true) then shot("kmst_stuck_done"); return end
        expect(kmstUntil("nothing left to show"), "won")
        if stat == 6 then expect(kmstUntil("asking it for lessons"), "all six done"); wait(200); shot("kmst_done") end
        dismiss()
    end
    expect(table.concat(kmstIVs(0), " ") == "31 31 31 31 31 31", "six perfect IVs")
    kmstTalk(); expect(kmstUntil("asking it for lessons"), "and nothing more to do")
end)
