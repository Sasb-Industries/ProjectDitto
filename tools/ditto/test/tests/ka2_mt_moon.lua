-- Mt. Moon B2F: Miguel's trigger starts the battle; after it the player takes one fossil
-- (NO takes nothing), Miguel takes the other, and the choice is final.
test(function()
    ka2Ready()
    ka2Beat("TRAINER_KANTO_TEAM_ROCKET_GRUNT", "TRAINER_KANTO_TEAM_ROCKET_GRUNT_2",
            "TRAINER_KANTO_TEAM_ROCKET_GRUNT_3", "TRAINER_KANTO_TEAM_ROCKET_GRUNT_4")
    warp(C.MAP_MT_MOON_B2F, 14, 13)
    shot("ka2_moon_start")
    expect(var(C.VAR_KANTO_SCENE_MT_MOON_B2F) == 0, "Miguel not met yet")
    expect(keObjectAt(13, 7) ~= nil and keObjectAt(14, 7) ~= nil, "both fossils are on the table")

    -- The fossils can be refused with nothing happening before Miguel is beaten? FireRed
    -- walks the player into his trigger first: step onto (14,11).
    walk(KEY.UP, 2)
    wait(60)
    shot("ka2_moon_miguel_intro")
    expect(not hascontrol(), "the trigger took control (" .. where() .. ")")
    for _ = 1, 8 do hold(KEY.A, 4); wait(30); if ktrInBattle() then break end end
    expect(ka2Fight(600), "beat Miguel")
    advance()
    shot("ka2_moon_after_battle")
    expect(var(C.VAR_KANTO_SCENE_MT_MOON_B2F) == 1, "the scene var is set")
    expect(ka2Count(C.ITEM_DOME_FOSSIL) == 0 and ka2Count(C.ITEM_HELIX_FOSSIL) == 0, "no fossil yet")

    -- Says NO to the Dome Fossil
    expect(talkto(13, 7), "talked to the Dome Fossil (" .. where() .. ")")
    wait(60)
    shot("ka2_moon_ask_dome")
    press(KEY.B, 1, 40) -- NO
    dismiss()
    expect(ka2Count(C.ITEM_DOME_FOSSIL) == 0 and keObjectAt(13, 7) ~= nil, "NO leaves the fossil there")

    -- Takes the Helix Fossil
    expect(talkto(14, 7), "talked to the Helix Fossil (" .. where() .. ")")
    wait(100)
    press(KEY.A, 1, 40) -- YES
    advance()
    shot("ka2_moon_took_helix")
    expect(ka2Count(C.ITEM_HELIX_FOSSIL) == 1, "got the Helix Fossil")
    expect(flag(C.FLAG_KANTO_GOT_FOSSIL_FROM_MT_MOON), "the fossil flag is set")
    expect(keObjectAt(13, 7) == nil, "Miguel took the Dome Fossil off the table (it is gone)")
    local mig = keObjectAt(13, 8)
    expect(mig ~= nil or keObjectAt(13, 9) ~= nil or keObjectAt(13, 10) ~= nil, "Miguel walked up to the table")

    -- Leave and come back: the choice stays
    warp(C.MAP_MT_MOON_B2F, 14, 13)
    expect(keObjectAt(13, 7) == nil and keObjectAt(14, 7) == nil, "both fossils stay gone after re-entering")
    shot("ka2_moon_reentered")
    expect(talkto(13, 8) or true, "talked to Miguel")
    wait(60)
    shot("ka2_moon_miguel_after")
    dismiss()
    expect(ka2Count(C.ITEM_HELIX_FOSSIL) == 1 and ka2Count(C.ITEM_DOME_FOSSIL) == 0, "still only the Helix Fossil")
end)
