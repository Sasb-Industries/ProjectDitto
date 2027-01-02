-- ROCK CLIMB, DIG and WHIRLPOOL are offered in the party menu to a Pokemon that only could
-- learn them, when the HM and badge are owned; without them they are not.
local function menu(tag)
    hold(KEY.START, 4); wait(40); hold(KEY.A, 4); wait(100); hold(KEY.A, 4); wait(60)
    shot(tag)
    leavemenus()
end

test(function()
    newgame()
    kjtBeatAll() -- no trainer should spot the player on Route 27
    repel()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_RHYDON, 50, C.MOVE_TACKLE) -- can learn Rock Climb and Dig
    giveitem(C.ITEM_HM01); setflag(C.FLAG_BADGE01_GET)

    -- Rock Climb: nothing without HM10, then offered and used.
    setvar(C.VAR_KANTO_ROUTE23, 8)
    warp(C.MAP_ROUTE23, 13, 66); walk(KEY.UP, 1)
    partymove(0, 0)
    wait(100); shot("kqol_menu_climb_none")
    expect(at(C.MAP_ROUTE23, 13, 65), "without HM10 nothing climbs (" .. where() .. ")")
    leavemenus()
    giveitem(C.ITEM_HM10); setflag(C.FLAG_BADGE_JOHTO_8_GET)
    menu("kqol_menu_climb")
    partymove(0, 0)
    for _ = 1, 20 do if at(C.MAP_ROUTE23, 13, 61) and control() then break end wait(30) end
    expect(at(C.MAP_ROUTE23, 13, 61), "a learner climbs from the menu (" .. where() .. ")")

    -- Dig between soft-ground spots.
    giveitem(C.ITEM_HM11); setflag(C.FLAG_BADGE_KANTO_8_GET)
    warp(C.MAP_ROUTE118, 58, 3); face(KEY.UP)
    menu("kqol_menu_dig")
    partymove(0, 0)
    wait(200)
    for _ = 1, 4 do hold(KEY.A, 4); wait(50) end
    wait(200); dismiss()
    shot("kqol_menu_dig_done")
    expect(at(C.MAP_ROUTE119), "a learner digs through from the menu (" .. where() .. ")")

    -- Whirlpool: facing one while surfing.
    clearparty(); givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF, C.MOVE_WATERFALL) -- high, so Repel holds
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM07); giveitem(C.ITEM_HM09)
    setflag(C.FLAG_BADGE05_GET); setflag(C.FLAG_BADGE_JOHTO_7_GET)
    repel()
    warp(C.MAP_ROUTE_27, 61, 12)
    expect(startsurf(KEY.RIGHT), "surfing on Route 27")
    expect(go(66, 15), "up to the whirlpool")
    face(KEY.UP)
    menu("kqol_menu_whirlpool")
    partymove(0, 2) -- after SURF and WATERFALL
    wait(200); dismiss()
    shot("kqol_menu_whirlpool_done")
    expect(metatile(66, 14) == 0x12B, "Whirlpool from the menu clears it")

    -- A Pokemon that knows four field moves: the list stays within the window.
    clearparty(); givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE, C.MOVE_STRENGTH)
    givemon(C.SPECIES_RHYDON, 50)
    giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM02)
    setflag(C.FLAG_BADGE_KANTO_3_GET); setflag(C.FLAG_BADGE_KANTO_5_GET)
    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    menu("kqol_menu_full")
end)
