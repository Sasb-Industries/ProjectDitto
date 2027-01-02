-- Ruins of Alph: the scientist spoken to from the east and from below still leads the player to the lab
-- without either of them walking through the other or a wall.
test(function()
    ja2Start()
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_A2_MADE_UNOWN_APPEAR)
    for _, c in ipairs({{12, 15, KEY.LEFT, "east"}, {11, 16, KEY.UP, "below"}}) do
        clearflag(C.FLAG_JOHTO_A2_GOT_UNOWN_DEX)
        clearflag(C.FLAG_JOHTO_HIDE_RUINS_OF_ALPH_OUTSIDE_SCIENTIST)
        setflag(C.FLAG_JOHTO_HIDE_RUINS_OF_ALPH_RESEARCH_CENTER_SCIENTIST) -- he is away until the lab scene
        warp(C.MAP_RUINS_OF_ALPH_OUTSIDE, c[1], c[2])
        wait(30)
        expect(keObjectAt(11, 15) ~= nil, c[4] .. ": the scientist waits")
        face(c[3]); interact()
        local bad = emu:read16(SYM.gDittoBadStepCount)
        local n = 0
        for i = 1, 400 do
            if map() == C.MAP_RUINS_OF_ALPH_RESEARCH_CENTER then break end
            if i % 12 == 0 and n < 3 then n = n + 1; shot("jp2_5_" .. c[4] .. n) end
            hold(KEY.A, 4); wait(10)
        end
        expect(map() == C.MAP_RUINS_OF_ALPH_RESEARCH_CENTER, c[4] .. ": at the lab (" .. where() .. ")")
        expect(emu:read16(SYM.gDittoBadStepCount) == bad, c[4] .. ": no bad step")
        wait(120)
        ja2ReadAll(24)
        expect(hascontrol() and flag(C.FLAG_JOHTO_A2_GOT_UNOWN_DEX), c[4] .. ": the lab scene finished")
        expect(emu:read16(SYM.gDittoBadStepCount) == bad, c[4] .. ": no bad step in the lab either (" .. jp2Bad(bad) .. ")")
    end
end)
