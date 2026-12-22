-- Each of Kurt's balls (Level, Lure, Moon, Friend, Fast, Heavy, Love) is thrown in a real wild
-- battle, catches the Pokemon, is used up, and the caught Pokemon keeps that ball: its summary
-- screen and its send-out show it. The Friend Ball sets friendship to 200.
-- Screenshots: kitm_ball_<name>_*.png.
test(function()
    newgame()
    for i, b in ipairs(KITM_BALLS) do
        local name, ball = b[1], b[2]
        cmd(7)
        for _, p in ipairs({"balls", "items", "key"}) do end
        givemon(C.SPECIES_PIKACHU, 30)
        -- Empty the ball pocket: only this ball is in the bag.
        local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
        for j = 0, 18 do emu:write32(sb1 + 0x6AC + j * 4, 0) end
        giveitem(ball)
        expect(kitmCount("balls", ball) == 1, name .. ": one in the bag")
        local before = emu:read8(SYM.gPlayerPartyCount)
        kitmThrowBall("kitm_ball_" .. name:lower(), C.SPECIES_RATTATA, 5, name == "LURE_BALL")
        dismiss(120)
        wait(60)
        expect(emu:read8(SYM.gPlayerPartyCount) == before + 1, name .. ": the wild Pokemon was caught (" .. before .. " -> " .. emu:read8(SYM.gPlayerPartyCount) .. ")")
        expect(kitmCount("balls", ball) == 0, name .. ": the ball was used up")
        local mon = kitmMon(1)
        expect(mon.species == C.SPECIES_RATTATA, name .. ": the caught Pokemon is a Rattata (" .. mon.species .. ")")
        expect(mon.ball == ball, name .. ": it keeps its ball (" .. mon.ball .. ")")
        if name == "FRIEND_BALL" then
            expect(mon.friendship == 200, name .. ": friendship is 200 (" .. mon.friendship .. ")")
        else
            expect(mon.friendship ~= 200, name .. ": friendship is not 200 (" .. mon.friendship .. ")")
        end
        kmenSummary(2, "kitm_ball_" .. name:lower() .. "_summary")
        kmenSendOut("kitm_ball_" .. name:lower() .. "_sendout")
    end
end)
