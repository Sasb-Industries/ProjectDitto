-- Pokemon Tower 5F to 7F: the purified zone heals; the MAROWAK ghost is an unidentified
-- GHOST without the SILPH SCOPE (the player can only run, and is pushed back) and is
-- fought with it (kt_ghost_marowak.lua checks the ghost battle in detail); the Rockets on
-- 7F battle; MR. FUJI takes the player home and gives the POKe FLUTE once.
test(function()
    newgame()
    ka4Lead(C.SPECIES_CHARIZARD, C.MOVE_FLAMETHROWER)
    repel()
    for _, t in ipairs({"CHANNELER_RUTH", "CHANNELER_TAMMY", "CHANNELER_KARINA", "CHANNELER_JANAE",
                        "CHANNELER_ANGELICA", "CHANNELER_JENNIFER", "CHANNELER_EMILIA"}) do
        setflag(ka4Flag("TRAINER_KANTO_" .. t))
    end

    -- 5F purified zone
    warp(C.MAP_POKEMON_TOWER_5F, 18, 11)
    keSetHp(1, 10)
    expect(go(12, 10), "5F: walked into the purified zone (" .. where() .. ")")
    wait(300) -- the screen fades from white after the heal; look once it has settled
    shot("ka4_tower_purified_zone")
    dismiss()
    expect(keHp(1) > 10, "5F: the purified zone heals the party (hp " .. keHp(1) .. ")")

    -- 6F ghost without the scope
    warp(C.MAP_POKEMON_TOWER_6F, 18, 11)
    expect(go(12, 14), "6F: walked to near the stairs (" .. where() .. ")")
    step(KEY.DOWN)
    step(KEY.LEFT)
    wait(40)
    for _ = 1, 30 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktrInBattle(), "6F: the ghost starts a battle (" .. where() .. ")")
    expect(ktgToMenu(), "6F: the unidentified ghost's battle reaches the menu")
    shot("ka4_tower_ghost_no_scope")
    expect(fleebattle(), "6F: ran from the ghost (" .. where() .. ")")
    wait(60)
    dismiss()
    wait(30)
    expect(not ktrInBattle() and at(C.MAP_POKEMON_TOWER_6F, 11, 14), "6F: pushed back after running (" .. where() .. ")")
    expect(not flag(C.FLAG_KANTO_STORY_MAROWAK_CALMED), "6F: the ghost is still there")

    -- with the scope
    giveitem(C.ITEM_SILPH_SCOPE)
    step(KEY.DOWN)
    wait(30)
    expect(ka4Fight(), "6F: the SILPH SCOPE reveals MAROWAK, and it is beaten (" .. where() .. ")")
    shot("ka4_tower_ghost_calmed")
    expect(flag(C.FLAG_KANTO_STORY_MAROWAK_CALMED), "6F: MAROWAK is laid to rest")
    expect(go(11, 16), "6F: walked to the stairs (" .. where() .. ")")
    pushwarp(KEY.LEFT)
    expect(at(C.MAP_POKEMON_TOWER_7F), "reached 7F (" .. where() .. ")")

    -- 7F: three grunts stop the player on the way to MR. FUJI
    local ok, fights = ka4WalkFighting(11, 5, 10)
    expect(ok, "7F: reached MR. FUJI (" .. where() .. ")")
    expect(fights == 3, "7F: three Rocket battles (" .. fights .. ")")
    for i = 19, 21 do
        expect(flag(ka4Flag("TRAINER_KANTO_TEAM_ROCKET_GRUNT_" .. i)), "7F: grunt " .. i .. " beaten")
    end
    face(KEY.UP)
    interact()
    shot("ka4_tower_fuji")
    dismiss()
    waitmapchange(C.MAP_POKEMON_TOWER_7F, 300)
    wait(60)
    expect(at(C.MAP_LAVENDER_TOWN_VOLUNTEER_POKEMON_HOUSE), "MR. FUJI takes the player home (" .. where() .. ")")
    expect(flag(C.FLAG_KANTO_RESCUED_MR_FUJI), "MR. FUJI is rescued")

    expect(talkto(3, 3), "walked to MR. FUJI at home (" .. where() .. ")")
    shot("ka4_tower_poke_flute")
    advance()
    expect(ka4Count(C.ITEM_POKE_FLUTE) == 1, "got the POKe FLUTE")
    talkto(3, 3)
    dismiss()
    expect(ka4Count(C.ITEM_POKE_FLUTE) == 1, "no second POKe FLUTE")
end)
