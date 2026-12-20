-- Pokemon Tower 2F: the rival stops the player and battles with the team that beats the
-- player's Kanto starter (VAR_KANTO_STARTER), then leaves for good.
local CASES = {
    {1, "TRAINER_KANTO_RIVAL_POKEMON_TOWER_CHARMANDER"},
    {2, "TRAINER_KANTO_RIVAL_POKEMON_TOWER_BULBASAUR"},
    {3, "TRAINER_KANTO_RIVAL_POKEMON_TOWER_SQUIRTLE"},
}

test(function()
    newgame()
    repel()
    for _, c in ipairs(CASES) do
        local starter, trainer = c[1], c[2]
        clearparty()
        ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC) -- a fresh lead each time: Psychic has 10 PP
        local tag = "starter " .. starter .. ": "
        setvar(C.VAR_KANTO_STARTER, starter)
        clearflag(C.FLAG_KANTO_HIDE_TOWER_RIVAL)
        warp(C.MAP_POKEMON_TOWER_2F, 18, 8)
        expect(go(16, 7), tag .. "walked to below the rival (" .. where() .. ")")
        step(KEY.UP)
        wait(60)
        expect(not hascontrol(), tag .. "the rival stops the player")
        if starter == 1 then shot("ka4_tower_rival_intro") end
        for _ = 1, 40 do
            if ktrInBattle() then break end
            hold(KEY.A, 4); wait(12)
        end
        expect(ktrInBattle(), tag .. "the battle started")
        local party = ktrData(trainer).party
        local species = ktrEnemy(#party)
        expect(species == ktrSpeciesId(party[#party].species),
               tag .. "the rival uses " .. trainer .. " (last mon " .. tostring(species) .. ")")
        expect(ktrWinBattle(400), tag .. "won the battle (" .. where() .. ")")
        wait(120)
        if starter == 1 then shot("ka4_tower_rival_gone") end
        expect(flag(ka4Flag(trainer)), tag .. "the rival counts as beaten")
        expect(flag(C.FLAG_KANTO_HIDE_TOWER_RIVAL), tag .. "the rival is gone for good")
        -- not repeatable: walking over the trigger again does nothing
        warp(C.MAP_POKEMON_TOWER_2F, 18, 8)
        expect(go(16, 7) and step(KEY.UP), tag .. "walked onto the trigger again (" .. where() .. ")")
        wait(60)
        expect(hascontrol() and not ktrInBattle(), tag .. "no second rival scene")
    end
end)
