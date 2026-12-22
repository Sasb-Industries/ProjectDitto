-- Where Crystal hands out the four TMs: CURSE from the story teller on Celadon Mansion's roof (after
-- dark), ZAP CANNON as a ball in the Power Plant, DETECT as a ball on the Lake of Rage.
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 80)
    repel()
    kclkSet(1, 12)
    warp(C.MAP_CELADON_CITY_CONDOMINIUMS_ROOF_ROOM, 4, 7); wait(30)
    expect(go(2, 4), "walked up to the story teller (" .. where() .. ")")
    face(KEY.UP); interact(); ktm2Shot("curse_day"); dismiss()
    expect(kitmCount("tmhm", C.ITEM_TM58) == 0, "nothing by day")
    kclkSet(1, 21)
    interact(); ktm2Shot("curse_night")
    for i = 1, 60 do
        if kitmCount("tmhm", C.ITEM_TM58) == 1 then break end
        hold(KEY.A, 4); wait(90)
    end
    ktm2Shot("curse_given")
    dismiss()
    expect(kitmCount("tmhm", C.ITEM_TM58) == 1, "got CURSE")
    expect(flag(C.FLAG_JOHTO_TM_GOT_CURSE), "flag set")
    interact(); ktm2Shot("curse_after"); dismiss()
    expect(kitmCount("tmhm", C.ITEM_TM58) == 1, "only once")
    kclkRelease()

    warp(C.MAP_POWER_PLANT, 5, 35); wait(30); repel()
    expect(go(16, 5, {replans = 60}), "walked to the ball from the entrance (" .. where() .. ")")
    face(KEY.UP); ktm2Shot("zap_ball"); interact(); wait(120); ktm2Shot("zap_found"); dismiss()
    expect(kitmCount("tmhm", C.ITEM_TM59) == 1, "found ZAP CANNON")
    expect(flag(C.FLAG_JOHTO_TM_POWER_PLANT_ZAP_CANNON), "ball gone")

    kjtBeatAll()
    warp(C.MAP_LAKE_OF_RAGE, 35, 3); wait(30); repel()
    face(KEY.UP); ktm2Shot("detect_ball"); interact(); wait(120); ktm2Shot("detect_found"); dismiss()
    expect(kitmCount("tmhm", C.ITEM_TM61) == 1, "found DETECT")
    expect(flag(C.FLAG_JOHTO_ITEM_LAKE_OF_RAGE_TM_DETECT), "ball gone")
end)
