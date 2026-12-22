-- Hoenn story scripts the skeleton changed: gifts that used to be HMs now obtained in
-- Kanto, Norman's reminder, and Granite Cave's lower floors no longer needing Flash.
test(function()
    newgame()
    giveitem(C.ITEM_HM06)
    givemon(C.SPECIES_GEODUDE, 50, C.MOVE_ROCK_SMASH)

    -- Granite Cave 1F: the Hiker gives an Escape Rope instead of HM05 Flash.
    warp(C.MAP_GRANITE_CAVE_1F, 36, 10)
    face(KEY.UP)
    expect(not flag(C.FLAG_RECEIVED_HM_FLASH), "the Hiker's gift is not yet given")
    interact()
    local sawGift = false
    for _ = 1, 40 do
        if inscript("GraniteCave_1F_EventScript_Hiker") and not sawGift then
            hold(KEY.A, 4); wait(16)
        else break end
        if inscript("Std_ObtainItem") or inscript("EventScript_ObtainItemMessage") then sawGift = true end
    end
    shot("hoenn_gift_01_granite_hiker")
    advance()
    expect(flag(C.FLAG_RECEIVED_HM_FLASH), "the Hiker's gift flag is set")
    interact()
    shot("hoenn_gift_02_granite_hiker_again")
    expect(inscript("GraniteCave_1F_EventScript_ReceivedEscapeRope"), "talking again explains the Escape Rope")
    dismiss()

    -- Granite Cave B1F and B2F are lit.
    warp(C.MAP_GRANITE_CAVE_B1F, 25, 13)
    shot("hoenn_gift_03_granite_b1f")
    warp(C.MAP_GRANITE_CAVE_B2F, 29, 13)
    shot("hoenn_gift_04_granite_b2f")

    -- Rusturf Tunnel: smashing a rock between Wanda and her boyfriend gives TM31 Brick
    -- Break instead of HM04 Strength.
    setflag(C.FLAG_BADGE03_GET)
    clearflag(C.FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND)
    clearflag(C.FLAG_HIDE_RUSTURF_TUNNEL_WANDA)
    clearflag(C.FLAG_HIDE_RUSTURF_TUNNEL_ROCK_1)
    clearflag(C.FLAG_HIDE_RUSTURF_TUNNEL_ROCK_2)
    setvar(C.VAR_RUSTURF_TUNNEL_STATE, 3)
    warp(C.MAP_RUSTURF_TUNNEL, 22, 4)
    expect(step(KEY.RIGHT) and at(C.MAP_RUSTURF_TUNNEL, 23, 4), "walk up to the tunnel rocks (" .. where() .. ")")
    interact()
    expect(inscript("EventScript_RockSmash"), "the rock offers Rock Smash")
    hold(KEY.A, 4); wait(30) -- YES
    local gaveTM = false
    for _ = 1, 120 do
        if control() then break end
        if inscript("RusturfTunnel_EventScript_ClearTunnelScene") and not gaveTM then
            shot("hoenn_gift_05_rusturf_scene")
            gaveTM = true
        end
        hold(KEY.A, 4); wait(20)
    end
    shot("hoenn_gift_06_rusturf_after")
    expect(gaveTM, "the tunnel scene plays")
    expect(flag(C.FLAG_RECEIVED_HM_STRENGTH), "and sets its gift flag")
    expect(flag(C.FLAG_RUSTURF_TUNNEL_OPENED), "and opens the tunnel")
    expect(control(), "and the player has control afterwards (" .. where() .. ")")

    -- Petalburg Gym: after the Balance Badge, Norman repeats where to go until the
    -- player has reached Kanto by sea.
    setflag(C.FLAG_BADGE05_GET)
    setflag(C.FLAG_RECEIVED_TM_FACADE)
    setvar(C.VAR_PETALBURG_GYM_STATE, 7)
    clearflag(C.FLAG_HIDE_PETALBURG_GYM_NORMAN)
    warp(C.MAP_PETALBURG_CITY_GYM, 4, 3)
    face(KEY.UP); interact()
    shot("hoenn_gift_07_norman_remind")
    expect(inscript("PetalburgCity_Gym_EventScript_NormanRemindKanto"), "Norman reminds the player to cross to Kanto")
    dismiss()
    setflag(C.FLAG_DITTO_SEA_LINK_VISITED)
    interact()
    shot("hoenn_gift_08_norman_after_kanto")
    expect(inscript("PetalburgCity_Gym_EventScript_NormanPostBattle"), "after the sea link he says his usual line")
    dismiss()

    -- Sootopolis: Wallace gives Leftovers instead of HM07 Waterfall.
    clearflag(C.FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE)
    setflag(C.FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE)
    -- After Rayquaza's scene: Wallace waits outside the gym at (31,33).
    setvar(C.VAR_SOOTOPOLIS_CITY_STATE, 5)
    setvar(C.VAR_SKY_PILLAR_STATE, 3)
    setvar(C.VAR_SOOTOPOLIS_WALLACE_STATE, 0)
    warp(C.MAP_SOOTOPOLIS_CITY, 31, 34)
    face(KEY.UP); interact()
    expect(inscript("SootopolisCity_EventScript_GiveWaterfall"), "Wallace offers his gift")
    for _ = 1, 30 do
        if inscript("Std_ObtainItem") or not inscript("SootopolisCity_EventScript_GiveWaterfall") then break end
        hold(KEY.A, 4); wait(16)
    end
    wait(60)
    shot("hoenn_gift_09_wallace")
    advance()
    expect(flag(C.FLAG_RECEIVED_HM_WATERFALL), "Wallace's gift flag is set")
    expect(control(), "and the player has control afterwards (" .. where() .. ")")
end)
