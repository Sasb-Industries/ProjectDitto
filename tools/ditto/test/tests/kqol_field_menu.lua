-- No HM slaves from the party menu: an HM move the Pokemon could learn is listed where it
-- would work, and Pokemon can forget HM moves.
test(function()
    newgame()
    repel()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_PIDGEOT, 50, C.MOVE_TACKLE)
    givemon(C.SPECIES_PIKACHU, 50, C.MOVE_TACKLE)
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE, C.MOVE_STRENGTH)

    -- CUT from the menu (the only field move listed for Scyther here).
    givemon(C.SPECIES_SCYTHER, 50, C.MOVE_QUICK_ATTACK)
    giveitem(C.ITEM_HM01); setflag(C.FLAG_BADGE01_GET)
    expect(kqolFaceObject(C.MAP_ROUTE104, 35, 22), "stand facing the tree")
    partymove(3, 0)
    wait(200); dismiss()
    expect(objat(35, 22) == nil, "Cut chosen from the menu cuts the tree")

    -- FLY: listed for Pidgeot outdoors; opens the fly map.
    giveitem(C.ITEM_HM02); setflag(C.FLAG_BADGE_KANTO_3_GET)
    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    hold(KEY.START, 4); wait(40); hold(KEY.A, 4); wait(100)
    hold(KEY.A, 4); wait(50)
    shot("kqol_menu_fly")
    hold(KEY.DOWN, 4); wait(16); hold(KEY.A, 4); wait(150)
    shot("kqol_menu_fly_map")
    expect(not overworld(), "Fly from the menu opens the fly map")
    leavemenus()

    -- FLASH in a dark cave for Pikachu.
    giveitem(C.ITEM_HM05); setflag(C.FLAG_BADGE_KANTO_1_GET)
    warp(C.MAP_ROCK_TUNNEL_1F, 10, 10)
    partymove(1, 0)
    wait(100); dismiss()
    expect(flag(C.FLAG_SYS_USE_FLASH), "Pikachu lights the cave with Flash")
    shot("kqol_menu_flash")

    -- The HM is needed too: a Pokemon that knows Surf cannot use it from the menu without HM03.
    setflag(C.FLAG_BADGE05_GET)
    warp(C.MAP_DEWFORD_TOWN, 13, 9); face(KEY.RIGHT)
    partymove(2, 0)
    shot("kqol_menu_surf_no_hm")
    expect(not surfing(), "no HM03: Surf is refused")
    leavemenus()
    giveitem(C.ITEM_HM03)
    partymove(2, 0)
    wait(200); dismiss()
    expect(surfing(), "with HM03 Gyarados surfs from the menu (" .. where() .. ")")

    -- HM moves can be forgotten: a TM over Surf.
    giveitem(C.ITEM_TM13); clearflag(C.FLAG_SYS_POKEMON_GET) -- BAG is then the first START entry
    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    clearparty(); givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE, C.MOVE_STRENGTH)
    kitmUseTM(C.ITEM_TM13, 1, "kqol_forget")
    for _ = 1, 3 do hold(KEY.A, 4); wait(150) end
    shot("kqol_forget_list")
    hold(KEY.A, 4); wait(150)          -- the first move in the list: Surf
    shot("kqol_forget_chosen")
    for _ = 1, 8 do hold(KEY.A, 4); wait(120) end
    shot("kqol_forget_done")
    leavemenus()
    local m = kqolMoves(0)
    expect(m[1] == C.MOVE_ICE_BEAM, "Surf was replaced by Ice Beam (" .. m[1] .. ")")
end)
