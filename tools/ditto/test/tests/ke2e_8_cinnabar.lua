-- Part 8 of the end-to-end playthrough: out of Saffron's gym, Surf to Cinnabar Island, the Pokemon
-- Mansion (statue switches, the SECRET KEY), Cinnabar Gym's quiz doors and Blaine.
-- Loads state 7, saves state 8.
test(function()
    ke2eLoad(7)
    repel(); ke2eHeal()
    expect(flag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE), "the blockade is lifted")
    -- back out of the gym by the pads the other way
    for _, p in ipairs({{18, 15, 0, 7}, {0, 4, 20, 7}, {28, 4, 20, 20}, {28, 23, 18, 20}}) do
        if not ke2ePad(p[1], p[2], p[3], p[4]) then log("pad (" .. p[1] .. "," .. p[2] .. "): " .. where()) end
    end
    expect(ke2eTo("SaffronCity"), "out of Saffron Gym (" .. where() .. ")")
    expect(ke2eTo("CinnabarIsland"), "to Cinnabar Island (" .. where() .. ")")
    ke2eShot("8_01_cinnabar")
    ke2eOnStuck = ke2ePressStatue
    expect(ke2eTo("PokemonMansion_1F"), "into the Pokemon Mansion (" .. where() .. ")")
    ke2eShot("8_02_mansion_1f")
    expect(ke2eTo("PokemonMansion_2F"), "up to 2F (" .. where() .. ")")
    ke2eShot("8_02b_mansion_2f")
    expect(ke2eTo("PokemonMansion_3F"), "up to 3F (" .. where() .. ")")
    ke2eShot("8_02c_mansion_3f")
    -- the holes on 3F drop the player into 1F's middle room, where the stairs to B1F are
    ke2eUseWarp(19, 18)
    expect(at(C.MAP_POKEMON_MANSION_1F), "dropped through a hole to 1F (" .. where() .. ")")
    expect(ke2eTo("PokemonMansion_B1F"), "down to B1F (" .. where() .. ")")
    ke2eShot("8_03_mansion_b1f")
    ke2eOnStuck = nil -- the switch is already on (3F's statue): B1F's barrier at (12,8..12) is open
    -- B1F: the key room is behind a barrier that only the "on" state opens, but "on" shuts the east passage
    -- north. So: switch to "off" here (the south statue), walk north, switch to "on" at the north statue.
    if flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE) then
        expect(ke2eTalk(24, 29), "reached the south statue (" .. where() .. ")")
        ke2eAdvance(400)
    end
    expect(not flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "the switch is off")
    expect(ke2eTalk(27, 5), "reached the north statue (" .. where() .. ")")
    ke2eAdvance(400)
    ke2eShot("8_03b_statue")
    expect(flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "the switch is on")
    expect(ke2eTalk(5, 7), "reached the SECRET KEY (" .. where() .. ")")
    ke2eAdvance()
    expect(flag(C.FLAG_KANTO_ITEM_POKEMON_MANSION_B1F_SECRET_KEY), "got the SECRET KEY")
    ke2eShot("8_04_secret_key")
    ke2eOnStuck = nil
    -- Back out: B1F's way to the stairs needs the switch off, 1F's way to the exit needs it on.
    expect(flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "the switch is still on")
    expect(ke2eTalk(27, 5), "north statue (" .. where() .. ")")
    ke2eAdvance(400)
    expect(not flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "the switch is off")
    expect(ke2eTalk(24, 29), "south statue (" .. where() .. ")")
    ke2eAdvance(400)
    expect(flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE), "the switch is on again")
    expect(ke2eTo("PokemonMansion_1F"), "up to 1F (" .. where() .. ")")
    for _, p in ipairs({{25, 28}, {30, 28}, {30, 30}, {33, 30}, {34, 32}}) do
        expect(ke2eGo(p[1], p[2]), "walked to " .. p[1] .. "," .. p[2] .. " (" .. where() .. ")")
    end
    ke2eUseWarp(34, 33)
    expect(ke2eHere() == "CinnabarIsland", "out of the mansion (" .. where() .. ")")
    ke2eOnStuck = nil
    ke2eShot("8_05_cinnabar_again")
    -- the gym door is locked without the SECRET KEY, and open with it
    expect(ke2eTo("CinnabarIsland_Gym"), "into Cinnabar Gym (" .. where() .. ")")
    ke2eShot("8_06_gym")
    ke2eOnStuck = ke2ePressQuiz
    -- open every door first (the quizzes), then fight Blaine at full health
    ke2eOnStuck = ke2ePressQuiz
    expect(ke2eGo(5, 5), "walked up to Blaine (" .. where() .. ")")
    ke2eOnStuck = nil
    -- Blaine's HOUNDOOM is immune to the lead's Psychic and its Dark moves hit MEWTWO hard, so lead with
    -- a Water-type whose first move is Surf for this fight (a test-side party reorder).
    givemon(C.SPECIES_KINGDRA, 100, C.MOVE_SURF, C.MOVE_HYDRO_PUMP, C.MOVE_ICE_BEAM, C.MOVE_WATERFALL)
    local party, n = sym("gPlayerParty"), emu:read8(sym("gPlayerPartyCount"))
    local a, b = party, party + (n - 1) * 100
    for i = 0, 99 do
        local x, y = emu:read8(a + i), emu:read8(b + i)
        emu:write8(a + i, y); emu:write8(b + i, x)
    end
    ke2eHeal()
    ke2eShot("8_06b_before_blaine")
    expect(ke2eTalk(5, 4), "reached Blaine (" .. where() .. ")")
    expect(ke2eFight(), "won against Blaine")
    ke2eAdvance(2000)
    ke2eShot("8_07_blaine_done")
    expect(flag(C.FLAG_BADGE_KANTO_7_GET), "the VOLCANOBADGE")
    expect(ka4Count(C.ITEM_TM38) == 1, "TM38")
    ke2eSave(8)
end)
