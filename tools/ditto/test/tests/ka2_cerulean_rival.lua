-- Cerulean's north exit: the rival's trigger. He walks in, the battle is the CERULEAN team
-- for the starter strong against the player's, he walks off, and it cannot repeat.
local TEAMS = {[1] = "CHARMANDER", [2] = "BULBASAUR", [3] = "SQUIRTLE"}

test(function()
    ka2Ready()
    for starter = 1, 3 do
        setvar(C.VAR_KANTO_STARTER, starter)
        setvar(C.VAR_KANTO_SCENE_CERULEAN_RIVAL, 0)
        warp(C.MAP_CERULEAN_CITY, 23, 9)
        if starter == 1 then
            expect(keObjectAt(22, 0) == nil, "the rival is not there before the trigger")
            shot("ka2_rival_before")
        end
        walk(KEY.UP, 3)
        wait(30)
        shot("ka2_rival_" .. starter .. "_walkin")
        expect(not hascontrol(), "starter " .. starter .. ": the trigger took control (" .. where() .. ")")
        local inbattle = false
        for _ = 1, 40 do
            if ktrInBattle() then inbattle = true; break end
            hold(KEY.A, 4); wait(30)
        end
        expect(inbattle, "starter " .. starter .. ": the battle started")
        if inbattle then
            local want = ktrData("TRAINER_KANTO_RIVAL_CERULEAN_" .. TEAMS[starter])
            local sp, lv = ktrEnemy(#want.party)
            expect(sp == ktrSpeciesId(want.party[#want.party].species),
                   "his last mon is the team's " .. want.party[#want.party].species .. " (species " .. tostring(sp) .. " lv " .. tostring(lv) .. ")")
            expect(ktrEnemy(#want.party + 1) == nil and #want.party == 4, "four Pokemon")
            shot("ka2_rival_" .. starter .. "_battle")
            local won = ktrWinBattle(600)
            if not won then shot("ka2_rival_" .. starter .. "_stuck") end
            expect(won, "won the battle")
        end
        -- walk-off and the rest of his lines
        for _ = 1, 3 do wait(200); if starter == 1 then shot("ka2_rival_post") end end
        local n = advance(80)
        shot("ka2_rival_" .. starter .. "_after")
        expect(hascontrol() and var(C.VAR_KANTO_SCENE_CERULEAN_RIVAL) == 1,
               "starter " .. starter .. ": control back, scene var 1 (" .. where() .. ")")
        expect(keObjectAt(22, 0) == nil and keObjectAt(22, 5) == nil and keObjectAt(23, 5) == nil, "the rival is gone")
    end
    -- Cannot repeat
    local x, y = pos()
    walk(KEY.RIGHT, 1); walk(KEY.LEFT, 1); walk(KEY.UP, 1); walk(KEY.DOWN, 1)
    expect(hascontrol() and not ktrInBattle(), "walking over the trigger tiles again does nothing")
end)
