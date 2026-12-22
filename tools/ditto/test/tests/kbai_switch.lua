-- AI switching: leaving when it can do nothing or will certainly fall, not shuffling, and
-- the choice of replacement. TRAINER_SAWYER_1 has the full ordinary AI.
MAX_FRAMES = 60 * 60 * 30

test(function()
    newgame()

    -- Nothing it has can touch a Ghost.
    kbaiStart({{species = C.SPECIES_SNORLAX, level = 50, moves = {C.MOVE_TACKLE, C.MOVE_TACKLE, C.MOVE_TACKLE, C.MOVE_TACKLE}},
               {species = C.SPECIES_UMBREON, level = 50, moves = {C.MOVE_BITE}}},
        {{species = C.SPECIES_GENGAR, level = 50, moves = {C.MOVE_SPLASH}}}, 21)
    kbaiMenu()
    local r = kbaiTurn(1)
    expect(r.action == 2, "leaves when every move is useless (action " .. r.action .. ")")
    expect(kbaiMenu() and kbaiMon(1, "species") == C.SPECIES_UMBREON, "Umbreon comes in")
    shot("kbai_useless")
    r = kbaiTurn(1)
    expect(r.action == 0, "and stays to fight (action " .. r.action .. ")")
    kbaiEnd()

    -- Venusaur has seen Flamethrower and will not survive the next one; Vaporeon can take
    -- it. Vaporeon has no super effective move, so Emerald's own switching ignores it.
    local team = {{species = C.SPECIES_VENUSAUR, level = 55, moves = {C.MOVE_TACKLE, C.MOVE_TACKLE, C.MOVE_TACKLE, C.MOVE_TACKLE}},
                  {species = C.SPECIES_VAPOREON, level = 55, moves = {C.MOVE_BITE, C.MOVE_BITE, C.MOVE_BITE, C.MOVE_BITE}}}
    kbaiStart(team, {{species = C.SPECIES_CHARIZARD, level = 46, moves = {C.MOVE_FLAMETHROWER}}}, 22)
    kbaiMenu()
    local max = kbaiMon(1, "maxHP")
    emu:write16(sym("gBattleMons") + 6, 999) -- Charizard strikes first whatever the IVs came out as
    r = kbaiTurn(1)
    expect(r.action == 0, "no switch before the threat has been seen")
    -- How much the first hit takes depends on the roll. Set the HP it leaves, before the AI chooses
    -- again, low enough that any next hit knocks out.
    local hpAt = sym("gBattleMons") + 0x58 + 0x28
    for _ = 1, 600 do
        if emu:read16(hpAt) ~= max then emu:write16(hpAt, math.floor(max * 3 / 10)); break end
        wait(1)
    end
    expect(kbaiMenu(), "Venusaur survives the first Flamethrower")
    local hp = kbaiMon(1, "hp")
    log("Venusaur " .. hp .. "/" .. max)
    expect(hp > max / 4 and hp < max / 2, "and is now in knock-out range")
    r = kbaiTurn(1)
    expect(r.action == 2, "switches out of a certain knock-out (action " .. r.action .. ")")
    expect(kbaiMenu() and kbaiMon(1, "species") == C.SPECIES_VAPOREON, "Vaporeon comes in")
    shot("kbai_knockout")
    local switches = 0
    for t = 1, 5 do
        if not kbaiMenu() then break end
        if kbaiTurn(1).action == 2 then switches = switches + 1 end
    end
    expect(switches == 0, "no shuffling afterwards (" .. switches .. " more switches)")
    kbaiEnd()

    -- No clearly better Pokemon: it stays.
    kbaiStart({team[1], {species = C.SPECIES_SCEPTILE, level = 55, moves = {C.MOVE_TACKLE}}},
        {{species = C.SPECIES_CHARIZARD, level = 46, moves = {C.MOVE_FLAMETHROWER}}}, 22)
    kbaiMenu()
    kbaiTurn(1)
    kbaiMenu()
    r = kbaiTurn(1)
    expect(r.action == 0, "stays in when nothing on the bench is better (action " .. r.action .. ")")
    kbaiEnd()

    -- After a faint: Golduck resists Fire and hits back; Parasect is four times weak to it.
    kbaiStart({{species = C.SPECIES_PIDGEY, level = 5, moves = {C.MOVE_TACKLE}, hp = 1},
               {species = C.SPECIES_PARASECT, level = 50, moves = {C.MOVE_ROCK_TOMB}},
               {species = C.SPECIES_GOLDUCK, level = 50, moves = {C.MOVE_SURF}}},
        {{species = C.SPECIES_CHARIZARD, level = 60, moves = {C.MOVE_FLAMETHROWER}}}, 23)
    kbaiMenu()
    kbaiTurn(1)
    expect(kbaiMenu() and kbaiMon(1, "species") == C.SPECIES_GOLDUCK,
        "sends the Pokemon that resists and hits back (species " .. kbaiMon(1, "species") .. ")")
    shot("kbai_replacement")
    kbaiEnd()
end)
