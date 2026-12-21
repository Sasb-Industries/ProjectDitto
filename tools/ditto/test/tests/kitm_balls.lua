-- Each of Kurt's balls (Level, Lure, Moon, Friend, Fast, Heavy, Love) is thrown in a real wild
-- battle, catches the Pokemon, is used up, and the caught Pokemon is stored in a plain Poke
-- Ball (the 4-bit ball field has no room); the Friend Ball sets friendship to 200.
-- Screenshots: kitm_ball_<name>_*.png, and the caught Pokemon's summary screen.
test(function()
    newgame()
    for i, b in ipairs(KITM_BALLS) do
        local name, ball = b[1], b[2]
        cmd(7)
        for _, p in ipairs({"balls", "items", "key"}) do end
        givemon(C.SPECIES_PIKACHU, 30)
        -- Empty the ball pocket: only this ball is in the bag.
        local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
        for j = 0, 18 do emu:write32(sb1 + 0x69C + j * 4, 0) end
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
        expect(mon.ball == C.ITEM_POKE_BALL, name .. ": it is stored in a plain Poke Ball (" .. mon.ball .. ")")
        if name == "FRIEND_BALL" then
            expect(mon.friendship == 200, name .. ": friendship is 200 (" .. mon.friendship .. ")")
            -- The caught Rattata's summary screen shows the stored ball (a Poke Ball).
            setflag(C.FLAG_SYS_POKEMON_GET)
            hold(KEY.START, 4); wait(40)
            hold(KEY.A, 4); wait(120)          -- POKEMON: the party
            press(KEY.DOWN, 1, 12)
            hold(KEY.A, 4); wait(30)           -- the Rattata's menu
            hold(KEY.A, 4); wait(120)          -- SUMMARY
            shot("kitm_ball_friend_summary")
            press(KEY.RIGHT, 1, 30)
            shot("kitm_ball_friend_summary_2")
            for _ = 1, 9 do hold(KEY.B, 4); wait(50) end
            clearflag(C.FLAG_SYS_POKEMON_GET)
        else
            expect(mon.friendship ~= 200, name .. ": friendship is not 200 (" .. mon.friendship .. ")")
        end
    end
end)
