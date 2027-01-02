-- HM09 Whirlpool: Lance hands it over in the Team Rocket base, once; a whirlpool only hints without the
-- GLACIERBADGE, clears with it, lets the player surf through, and is back after reloading.
test(function()
    newgame()
    repel()

    -- Lance gives HM09 in the Rocket base (B2F), when the third Electrode falls. Set the scene up
    -- as ja6_base_b2f leaves it: the first two Electrodes gone, the third one to fight.
    ja6Army()
    setvar(C.VAR_JOHTO_A6_B2F_SCENE, 2)
    setflag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_1)
    setflag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_2)
    setflag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_LANCE)
    setflag(C.FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN)
    warp(C.MAP_TEAM_ROCKET_BASE_B2F, 8, 9) -- the Electrodes are only reached from their east side
    face(KEY.LEFT)
    hold(KEY.A, 4); wait(60)
    ja6Mash(260)
    shot("johto_whirlpool_giver")
    expect(flag(C.FLAG_DITTO_RECEIVED_HM09) and hmcount(C.ITEM_HM09) == 1, "Lance gives HM09 in the Rocket base")
    expect(hmcount(C.ITEM_HM09) == 1, "exactly one copy")

    -- Then a Gyarados that surfs (it can learn Whirlpool without knowing it), and the badge.
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL)
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM07) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE05_GET)
    repel()

    -- Route 27's whirlpool at (66,14), between rocks. Surf from (61,12).
    warp(C.MAP_ROUTE_27, 61, 12)
    expect(startsurf(KEY.RIGHT), "surfing on Route 27 (" .. where() .. ")")
    expect(go(66, 15), "surfed up to the whirlpool from the south (" .. where() .. ")")
    face(KEY.UP)
    local POOL, SEA = metatile(66, 14), 0x12B  -- the whirlpool's own number changes with the retiling tool
    expect(POOL >= 640, "the whirlpool is at (66,14) (metatile " .. metatile(66, 14) .. ")")
    expect(not step(KEY.UP), "it blocks the way north")

    -- No badge: only the hint.
    interact()
    shot("johto_whirlpool_hint")
    expect(dismiss() > 0, "without the GLACIERBADGE the whirlpool shows a hint")
    expect(metatile(66, 14) == POOL, "and stays")

    -- Badge and HM09 (the Gyarados can learn Whirlpool without knowing it).
    setflag(C.FLAG_BADGE_JOHTO_7_GET)
    interact()
    shot("johto_whirlpool_prompt")
    for _ = 1, 10 do
        if metatile(66, 14) ~= POOL then break end
        hold(KEY.A, 4); wait(50)
    end
    wait(60); dismiss()
    shot("johto_whirlpool_cleared")
    expect(metatile(66, 14) == SEA, "Whirlpool clears it to plain water (metatile " .. metatile(66, 14) .. ")")
    expect(step(KEY.UP) and at(C.MAP_ROUTE_27, 66, 14), "and the player surfs onto it (" .. where() .. ")")
    expect(step(KEY.UP) and at(C.MAP_ROUTE_27, 66, 13), "and through it (" .. where() .. ")")

    -- Leave and come back: the whirlpool is back, as in Crystal.
    warp(C.MAP_NEW_BARK_TOWN, 10, 9)
    warp(C.MAP_ROUTE_27, 61, 12)
    expect(metatile(66, 14) == POOL, "after reloading the map the whirlpool is back (metatile " .. metatile(66, 14) .. ")")
end)
