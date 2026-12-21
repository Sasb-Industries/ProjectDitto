-- The Azalea / Slowpoke Well spine: Kurt's house (he runs off to the Well, the guard at its door
-- leaves), the Well (the head grunt is a real battle), Kurt's thanks, the wake-up in his house with
-- a healed party, and what the rescue sets (Crystal's EVENT_CLEARED_SLOWPOKE_WELL and friends).
test(function()
    ja2Start()
    ja2BeatMost("TRAINER_JOHTO_GRUNTM_1")
    expect(not flag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED), "the Well is not cleared yet")
    expect(not flag(C.FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET), "the guard stands at the Well's door")

    -- Kurt's house: he asks the player to wait, then runs off to the Well
    warp(C.MAP_KURTS_HOUSE, 3, 5)
    wait(30)
    local obj = keObjectAt(3, 2)
    expect(obj ~= nil, "Kurt stands at (3,2)")
    expect(go(3, 3), "walked up to Kurt (" .. where() .. ")")
    face(KEY.UP); interact()
    local text = ja2Read("ja2_1_kurt_wait")
    expect(ja2Has(text, "TEAM") or ja2Has(text, "wait") or ja2Has(text, "BALLS"), "Kurt's first speech (got '" .. text:gsub("\\n", " / ") .. "')")
    wait(120)
    shot("ja2_1_kurt_leaves")
    expect(flag(C.FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET), "the guard at the Well's door is gone")
    expect(flag(C.FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1), "Kurt left the house")
    expect(keObjectAt(3, 2) == nil, "Kurt is no longer at (3,2)")

    -- the Well
    warp(C.MAP_SLOWPOKE_WELL_B1F, 5, 4)
    wait(30)
    expect(keObjectAt(5, 2) ~= nil, "the head grunt stands at (5,2)")
    face(KEY.UP)
    step(KEY.UP)
    expect(kjtToBattle(900), "the head grunt spotted the player and the battle started (" .. where() .. ")")
    if not ktrInBattle() then return end
    wait(150); shot("ja2_1_grunt_intro")
    kjtCheckParty("TRAINER_JOHTO_GRUNTM_1", 48, 58)
    for _ = 1, 400 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(16)
    end
    expect(not ktrInBattle(), "battle over (" .. where() .. ")")
    -- the scene: the Rockets leave, Kurt thanks the player, then the player wakes in Kurt's house
    for i = 1, 60 do
        if at(C.MAP_KURTS_HOUSE) and hascontrol() then break end
        if i == 1 or i == 3 or i == 5 then shot("ja2_1_scene" .. i) end
        hold(KEY.A, 4); wait(60)
    end
    expect(at(C.MAP_KURTS_HOUSE) and hascontrol(), "woke up in Kurt's house with control (" .. where() .. ")")
    shot("ja2_1_kurts_house")
    expect(flag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED), "the Well is cleared")
    expect(var(C.VAR_JOHTO_A2_AZALEA_SCENE) == 1, "SILVER is waiting in Azalea")
    expect(flag(C.FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS), "the Rockets are gone from the Well")
    expect(not flag(C.FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1), "Kurt is back in his house")
    expect(not flag(C.FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKES), "the Slowpoke are back in Azalea")
    expect(not flag(C.FLAG_JOHTO_HIDE_ILEX_FOREST_APPRENTICE), "the charcoal apprentice is in Ilex Forest")
    expect(flag(C.FLAG_JOHTO_HIDE_CHARCOAL_KILN_APPRENTICE), "the apprentice left the Kiln")
end)
