-- Story thread: row19, row20, played as tests/khr_sootopolis.lua plays it, with the new pages watched.
-- Hoenn return: the Seafloor Cavern, the legendaries at Sootopolis, Steven, Wallace in the Cave of
-- Origin, Sky Pillar, Rayquaza, Wallace's gift, Juan.
-- Set up: Dive and the earlier steps' flags; every later step's flags come from the scenes themselves.
test(function()
    kthrWatch({row19 = "machine won't stop", row20 = "We were used"})
    khrStart()
    setflag(C.FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE)
    setflag(C.FLAG_DEFEATED_MAGMA_SPACE_CENTER)
    setflag(C.FLAG_BADGE06_GET); setflag(C.FLAG_BADGE07_GET)
    warp(C.MAP_SEAFLOOR_CAVERN_ROOM9, 17, 44)
    khrStepInto(KEY.UP, 3)
    expect(var(C.VAR_SOOTOPOLIS_CITY_STATE) == 1, "Kyogre woke (" .. where() .. ")")
    khrShot("seafloor")

    warp(C.MAP_SOOTOPOLIS_CITY, 43, 32)
    khrRun(2000)
    expect(var(C.VAR_SOOTOPOLIS_CITY_STATE) == 2, "Sootopolis legendaries scene (" .. var(C.VAR_SOOTOPOLIS_CITY_STATE) .. ")")
    khrShot("legends")
    for _ = 1, 3 do
        if flag(C.FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN) then break end
        warp(C.MAP_SOOTOPOLIS_CITY, 20, 37); face(KEY.UP); interact(); khrRun(1500)
    end
    expect(flag(C.FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN), "Steven leads to the Cave of Origin (" .. where() .. ")")

    warp(C.MAP_CAVE_OF_ORIGIN_B1F, 9, 14)
    face(KEY.UP); interact()
    -- the multichoice "where is Rayquaza?": the third answer, Sky Pillar. Down, down, A each
    -- round: ignored in a message except for the A, and picks the third line in the menu.
    for _ = 1, 80 do
        hold(KEY.DOWN, 4); wait(12); hold(KEY.DOWN, 4); wait(12); hold(KEY.A, 4); wait(40)
        if hascontrol() then break end
    end
    khrRun(1500)
    expect(var(C.VAR_SOOTOPOLIS_CITY_STATE) == 3, "Wallace sends the player to Sky Pillar (" .. var(C.VAR_SOOTOPOLIS_CITY_STATE) .. ")")

    warp(C.MAP_SKY_PILLAR_OUTSIDE, 14, 9)
    khrRun(2000)
    expect(var(C.VAR_SOOTOPOLIS_CITY_STATE) == 4, "Wallace opens Sky Pillar (" .. var(C.VAR_SOOTOPOLIS_CITY_STATE) .. ")")
    khrShot("skypillar")

    warp(C.MAP_SKY_PILLAR_TOP, 14, 11)
    khrStepInto(KEY.UP, 3)
    expect(var(C.VAR_SKY_PILLAR_STATE) == 1 and var(C.VAR_SOOTOPOLIS_CITY_STATE) == 5, "Rayquaza woke and left")
    khrShot("rayquaza")

    warp(C.MAP_SOOTOPOLIS_CITY, 43, 32)
    khrRun(3000)
    expect(var(C.VAR_SKY_PILLAR_STATE) == 3, "Rayquaza ends the fight (" .. var(C.VAR_SKY_PILLAR_STATE) .. ")")
    khrShot("calm")
    log("archie/maxie left: " .. tostring(flag(C.FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE)))
    for _, x in ipairs({33, 34}) do -- both leaders (now by the gym) have to be spoken to
        warp(C.MAP_SOOTOPOLIS_CITY, x, 36); face(KEY.UP); interact(); khrRun(1500)
    end
    expect(flag(C.FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE), "Maxie and Archie leave")
    khrShot("leaders_gone")
    face(KEY.UP); interact(); khrRun(1500)
    expect(flag(C.FLAG_RECEIVED_HM_WATERFALL), "Wallace's gift")
    expect(keBagCount(C.ITEM_LEFTOVERS) >= 1, "Leftovers in the bag")
    khrShot("wallace")

    warp(C.MAP_SOOTOPOLIS_CITY_GYM_1F, 8, 3)
    face(KEY.UP)
    talkto(8, 2)
    khrRun(8000)
    expect(flag(C.FLAG_BADGE08_GET), "Juan beaten: Rain Badge")
    expect(var(C.VAR_SOOTOPOLIS_CITY_STATE) == 6, "Sootopolis back to normal")
    khrShot("juan")
    expect(kthrSaw("row19") > 0, "row19: the line was shown (" .. kthrSaw("row19") .. " pages)")
    expect(kthrSaw("row20") > 0, "row20: the line was shown (" .. kthrSaw("row20") .. " pages)")
end)
