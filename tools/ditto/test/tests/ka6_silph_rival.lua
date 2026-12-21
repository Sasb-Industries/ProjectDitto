-- Silph Co. 7F: the rival waits near the stairs, battles with the team that beats the
-- player's Kanto starter (VAR_KANTO_STARTER), leaves, and does not return.
local CASES = {
    {1, "TRAINER_KANTO_RIVAL_SILPH_CHARMANDER"},
    {2, "TRAINER_KANTO_RIVAL_SILPH_BULBASAUR"},
    {3, "TRAINER_KANTO_RIVAL_SILPH_SQUIRTLE"},
}

test(function()
    newgame()
    repel()
    for _, c in ipairs(CASES) do
        local starter, trainer = c[1], c[2]
        clearparty()
        ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
        local tag = "starter " .. starter .. ": "
        setvar(C.VAR_KANTO_STARTER, starter)
        setvar(C.VAR_KANTO_STORY_SILPH_7F_RIVAL, 0)
        clearflag(C.FLAG_KANTO_HIDE_SILPH_RIVAL)
        warp(C.MAP_SILPH_CO_7F, 4, 5)
        expect(go(3, 5), tag .. "walked next to the trigger (" .. where() .. ")")
        step(KEY.LEFT)
        wait(60)
        expect(not hascontrol(), tag .. "the rival stops the player")
        if starter == 1 then shot("ka6_rival_intro") end
        for _ = 1, 60 do
            if ktrInBattle() then break end
            hold(KEY.A, 4); wait(12)
        end
        expect(ktrInBattle(), tag .. "the battle started")
        local party = ktrData(trainer).party
        local species = ktrEnemy(#party)
        expect(species == ktrSpeciesId(party[#party].species),
               tag .. "the rival uses " .. trainer .. " (last mon " .. tostring(species) .. ")")
        expect(ktrWinBattle(400), tag .. "won the battle (" .. where() .. ")")
        for _ = 1, 40 do
            if hascontrol() then break end
            hold(KEY.B, 4); wait(12)
        end
        wait(120)
        if starter == 1 then shot("ka6_rival_after") end
        expect(flag(ka4Flag(trainer)), tag .. "the rival counts as beaten")
        expect(flag(C.FLAG_KANTO_HIDE_SILPH_RIVAL), tag .. "the rival is gone")
        expect(var(C.VAR_KANTO_STORY_SILPH_7F_RIVAL) == 1, tag .. "the scene var is set")
        warp(C.MAP_SILPH_CO_7F, 4, 5)
        expect(go(3, 5) and step(KEY.LEFT), tag .. "walked onto the trigger again (" .. where() .. ")")
        wait(60)
        expect(hascontrol() and not ktrInBattle(), tag .. "no second rival scene")
    end
end)
