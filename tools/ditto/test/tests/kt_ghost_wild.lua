-- Pokemon Tower 3F: without the SILPH SCOPE a wild Pokemon is an unidentified GHOST. It is
-- drawn as the ghost picture, cannot be hurt or caught, and the player can only run. With
-- the scope it is an ordinary wild Pokemon.
test(function()
    newgame()
    givemon(C.SPECIES_CHARIZARD, 100, C.MOVE_FLAMETHROWER)
    ktrSetBattleStyle()
    giveitem(C.ITEM_POKE_BALL, 5)

    for _, t in ipairs({"CHANNELER_PATRICIA", "CHANNELER_CARLY", "CHANNELER_HOPE"}) do
        setflag(ka4Flag("TRAINER_KANTO_" .. t))
    end

    warp(C.MAP_POKEMON_TOWER_3F, 14, 14)
    expect(ktgPace(12, 19, 300), "3F: a wild battle started (" .. where() .. ")")
    wait(60)
    shot("kt_ghost_wild_intro")
    expect(ktgToMenu(), "3F: the intro ends at the action menu")
    shot("kt_ghost_wild_menu")
    local hp, maxhp = ktgEnemyHp()
    expect(hp == maxhp and hp > 0, "3F: the ghost is at full HP (" .. hp .. "/" .. maxhp .. ")")

    -- FIGHT: the player's Pokemon is too scared to move
    expect(ktgFightFirstMove("kt_ghost_wild_scared", "kt_ghost_wild_getout"), "3F: back at the menu after the attack")
    hp = ktgEnemyHp()
    expect(hp == maxhp, "3F: the attack did nothing (" .. hp .. "/" .. maxhp .. ")")

    -- BAG: the ghost dodges the ball
    expect(ktgThrowBall("kt_ghost_wild_bag", "kt_ghost_wild_ball"), "3F: back at the menu after the ball (not caught)")
    hp = ktgEnemyHp()
    expect(hp == maxhp, "3F: the ball did nothing")

    -- RUN always works
    expect(fleebattle(), "3F: ran away from the ghost (" .. where() .. ")")
    expect(at(C.MAP_POKEMON_TOWER_3F), "3F: back on the floor (" .. where() .. ")")

    -- with the scope the encounter is an ordinary one
    giveitem(C.ITEM_SILPH_SCOPE)
    expect(ktgPace(12, 19, 300), "3F with the scope: a wild battle started (" .. where() .. ")")
    local sp2 = kwildEnemy()
    local fits = kwildFits(kwildTable("gKanto_PokemonTower_3F", "land_mons"), sp2, select(2, kwildEnemy()))
    expect(fits, "3F with the scope: the wild Pokemon is from the floor's table")
    wait(60)
    shot("kt_ghost_wild_scope_intro")
    expect(ktgToMenu(), "3F with the scope: the intro ends at the action menu")
    shot("kt_ghost_wild_scope")
    hold(KEY.A, 4); wait(40); hold(KEY.A, 4) -- FIGHT, first move
    expect(ktrWinBattle(400), "3F with the scope: the Pokemon was fought normally (" .. where() .. ")")
end)
