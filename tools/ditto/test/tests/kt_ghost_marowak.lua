-- Pokemon Tower 6F: the MAROWAK ghost on the stairs, as in FireRed. Without the SILPH SCOPE
-- it is an unidentified GHOST: it cannot be hurt or caught, the player can only run, and
-- running pushes the player back from the stairs. With the scope it is unmasked as MAROWAK
-- (Lv 41). It still cannot be caught; beating it calms the spirit and sets the area's flag.
test(function()
    newgame()
    ka4Lead(C.SPECIES_CHARIZARD, C.MOVE_FLAMETHROWER)
    giveitem(C.ITEM_POKE_BALL, 5)
    repel()
    for _, t in ipairs({"CHANNELER_ANGELICA", "CHANNELER_JENNIFER", "CHANNELER_EMILIA"}) do
        setflag(ka4Flag("TRAINER_KANTO_" .. t))
    end

    warp(C.MAP_POKEMON_TOWER_6F, 18, 11)
    expect(go(12, 14), "6F: walked to near the stairs (" .. where() .. ")")
    step(KEY.DOWN)
    step(KEY.LEFT)
    wait(40)
    for _ = 1, 30 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktrInBattle(), "6F without the scope: the ghost battle started (" .. where() .. ")")
    wait(60)
    shot("kt_ghost_marowak_noscope_intro")
    expect(ktgToMenu(), "6F without the scope: the intro ends at the action menu")
    shot("kt_ghost_marowak_noscope_menu")
    local species, level = ktrEnemy(1)
    expect(species == C.SPECIES_MAROWAK and level == 41, "6F: the ghost is MAROWAK Lv 41 (" .. tostring(species) .. " Lv " .. tostring(level) .. ")")
    local hp, maxhp = ktgEnemyHp()

    expect(ktgFightFirstMove("kt_ghost_marowak_scared", nil), "6F without the scope: back at the menu after the attack")
    hp = ktgEnemyHp()
    expect(hp == maxhp, "6F without the scope: the attack did nothing (" .. hp .. "/" .. maxhp .. ")")
    expect(ktgThrowBall(nil, "kt_ghost_marowak_noscope_ball"), "6F without the scope: back at the menu after the ball")

    expect(fleebattle(), "6F without the scope: ran away (" .. where() .. ")")
    wait(60)
    dismiss()
    wait(30)
    expect(at(C.MAP_POKEMON_TOWER_6F, 11, 14), "6F: pushed back from the stairs (" .. where() .. ")")
    expect(not flag(C.FLAG_KANTO_STORY_MAROWAK_CALMED), "6F: the spirit is not calmed yet")

    -- with the scope
    giveitem(C.ITEM_SILPH_SCOPE)
    step(KEY.DOWN)
    wait(40)
    for _ = 1, 30 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktrInBattle(), "6F with the scope: the ghost battle started (" .. where() .. ")")
    -- the scope unmasks it while the intro runs: look at the unmasked battle
    for i = 1, 40 do
        if ktgAtMenu() then break end
        if i == 4 then shot("kt_ghost_marowak_scope_ghost") end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktgAtMenu(), "6F with the scope: the intro ends at the action menu")
    shot("kt_ghost_marowak_scope_menu")
    species, level = ktrEnemy(1)
    expect(species == C.SPECIES_MAROWAK and level == 41, "6F with the scope: MAROWAK Lv 41 (" .. tostring(species) .. " Lv " .. tostring(level) .. ")")
    expect(ktgThrowBall(nil, "kt_ghost_marowak_scope_ball"), "6F with the scope: MAROWAK dodged the ball and the battle goes on")
    hp, maxhp = ktgEnemyHp()
    expect(hp == maxhp and ktrInBattle(), "6F with the scope: not caught, HP untouched (" .. hp .. "/" .. maxhp .. ")")

    -- beat it (the lead's first move)
    ktgCursorToFight()
    hold(KEY.A, 4); wait(40); hold(KEY.A, 4)
    local shotCalmed = false
    for i = 1, 60 do
        if hascontrol() then break end
        if not ktrInBattle() and not shotCalmed then wait(120); shot("kt_ghost_marowak_calmed"); shotCalmed = true end
        hold(KEY.A, 4); wait(40)
    end
    expect(not ktrInBattle() and hascontrol(), "6F with the scope: the battle is over and the player has control (" .. where() .. ")")
    expect(flag(C.FLAG_KANTO_STORY_MAROWAK_CALMED), "6F: beating MAROWAK calms the spirit")
    expect(hascontrol(), "6F: control is back (" .. where() .. ")")
    expect(go(11, 16), "6F: walked to the stairs (" .. where() .. ")")
end)
