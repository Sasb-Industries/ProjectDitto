-- Saffron City: Rockets stand in the streets and a Rocket guard blocks SILPH CO.'s door until
-- MR. FUJI is rescued (then he sleeps beside it); after GIOVANNI is beaten the Rockets are
-- gone and the townspeople are back.
test(function()
    newgame()
    repel()
    keBeatKantoTrainers()
    local rocket, youngster = keGfx("KANTO_ROCKET_M"), keGfx("KANTO_YOUNGSTER")
    local function count(gid)
        local n = 0
        for _, o in ipairs(keObjects()) do if o.gid == gid and o.localId ~= 0xFF then n = n + 1 end end
        return n
    end

    -- before: Rockets in town, no townspeople; the guard blocks the door
    clearflag(C.FLAG_KANTO_STORY_SILPH_CLEARED)
    clearflag(C.FLAG_KANTO_HIDE_SAFFRON_ROCKETS)
    setflag(C.FLAG_KANTO_HIDE_SAFFRON_CIVILIANS)
    clearflag(C.FLAG_KANTO_RESCUED_MR_FUJI)
    warp(C.MAP_SAFFRON_CITY, 33, 34)
    wait(30)
    expect(count(rocket) >= 2 and count(youngster) == 0, "Saffron: Rockets in view and no townspeople (" .. count(rocket) .. "/" .. count(youngster) .. ")")
    expect(keObjectAt(33, 31) ~= nil, "the guard stands in front of the door")
    shot("ka6_saffron_before")
    expect(go(33, 32), "walked to the guard (" .. where() .. ")")
    face(KEY.UP)
    interact()
    shot("ka6_saffron_guard")
    dismiss()
    expect(not step(KEY.UP), "the guard blocks the door (" .. where() .. ")")
    expect(at(C.MAP_SAFFRON_CITY), "still in Saffron")

    -- Mr. Fuji rescued: the guard has moved aside and is asleep
    setflag(C.FLAG_KANTO_RESCUED_MR_FUJI)
    warp(C.MAP_SAFFRON_CITY, 33, 34)
    wait(30)
    expect(keObjectAt(33, 31) == nil and keObjectAt(34, 31) ~= nil, "the guard has moved aside")
    expect(go(34, 32), "walked to the sleeping guard")
    face(KEY.UP)
    interact()
    shot("ka6_saffron_guard_asleep")
    dismiss()
    expect(go(33, 31) and pushwarp(KEY.UP), "walked into SILPH CO. (" .. where() .. ")")
    expect(at(C.MAP_SILPH_CO_1F), "on Silph Co. 1F")

    -- after SILPH is cleared
    setflag(C.FLAG_KANTO_HIDE_SAFFRON_ROCKETS)
    clearflag(C.FLAG_KANTO_HIDE_SAFFRON_CIVILIANS)
    warp(C.MAP_SAFFRON_CITY, 33, 34)
    wait(30)
    expect(count(rocket) == 0 and count(youngster) == 1, "Saffron: no Rockets, the townspeople are back (" .. count(rocket) .. "/" .. count(youngster) .. ")")
    shot("ka6_saffron_after")
end)
