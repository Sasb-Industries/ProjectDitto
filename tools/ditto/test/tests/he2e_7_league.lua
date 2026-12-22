-- Hoenn end to end, part 7: Sootopolis, Sky Pillar, Juan, Wally on Victory Road, the League, the
-- credits and home. From part 6's save; warps between scenes are test aids.
test(function()
    he2eLate(6)
    MAX_FRAMES = 60 * 60 * 300
    ke2eHeal()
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
    he2eShot("7_01_juan")

    ke2eHeal()
    warp(C.MAP_VICTORY_ROAD_1F, 2, 24); khrStepInto(KEY.UP, 2)
    he2eCheck("Wally stops the player on Victory Road", var(C.VAR_VICTORY_ROAD_1F_STATE) == 1)
    he2eShot("7_02_wally")

    ke2eHeal()
    local function guard()
        warp(C.MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM, 6, 12); khrRun(4000) -- leave, so the lobby reloads
        warp(C.MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F, 9, 3); face(KEY.UP); wait(20)
        hold(KEY.A, 4)
        for _ = 1, 8 do wait(90); if not hascontrol() then hold(KEY.A, 4) end end
        khrRun(1500)
    end
    guard()
    expect(flag(C.FLAG_ENTERED_ELITE_FOUR), "with badges 6-8 the door guards let the player in")
    khrShot("guards")
    local rooms = {
        {C.MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM, C.FLAG_DEFEATED_ELITE_4_SIDNEY, "sidney"},
        {C.MAP_EVER_GRANDE_CITY_PHOEBES_ROOM, C.FLAG_DEFEATED_ELITE_4_PHOEBE, "phoebe"},
        {C.MAP_EVER_GRANDE_CITY_GLACIAS_ROOM, C.FLAG_DEFEATED_ELITE_4_GLACIA, "glacia"},
        {C.MAP_EVER_GRANDE_CITY_DRAKES_ROOM, C.FLAG_DEFEATED_ELITE_4_DRAKE, "drake"},
    }
    for _, r in ipairs(rooms) do
        warp(r[1], 6, 12)
        khrRun(4000)
        talkto(6, 5); khrRun(4000)
        expect(flag(r[2]), r[3] .. " beaten")
        khrShot(r[3])
    end
    ke2eHeal()
    he2eSwap(0, 1) -- the Latios leads: Dragon Claw is never resisted by Wallace's team
    pcall(warp, C.MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM, 6, 12) -- the room script takes over at once
    local shots = 0
    local hof = false
    for i = 1, 12000 do
        if map() == C.MAP_EVER_GRANDE_CITY_HALL_OF_FAME then
            if not hof then wait(300); shot("khr_hof"); hof = true end
        elseif hof and at(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F) and hascontrol() then
            break -- after the credits, back home
        end
        if ktrInBattle() then
            if shots == 0 then wait(400); shot("khr_champion"); shots = 1 end
            emu:write8(sym("gBattleMons") + 0x24, 30)
            emu:write16(sym("gBattleMons") + 0x28, emu:read16(sym("gBattleMons") + 0x2C))
        end
        hold(KEY.A, 4); wait(24)
    end
    expect(hof, "Wallace beaten: the Hall of Fame")
    expect(flag(C.FLAG_SYS_GAME_CLEAR), "after the credits the game is cleared (" .. where() .. ")")
    shot("khr_after")
    he2eCheck("home in Brendan's room after the credits", at(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F))
    he2eState("home after the credits")
    he2eShot("7_03_home")
    for i = 0, 7 do
        he2eCheck("all three regions' badges kept " .. (i + 1), flag(C.FLAG_BADGE01_GET + i) and flag(C.FLAG_BADGE_KANTO_1_GET + i) and flag(C.FLAG_BADGE_JOHTO_1_GET + i))
    end
    -- the Emerald scenes waiting at home, then a walk for phone calls, then Birch
    repel()
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 8, 4); khrRun(3000, true) -- A: the TV asks a question
    he2eShot("7_04_downstairs")
    warp(C.MAP_LITTLEROOT_TOWN, 10, 10); khrRun(1500)
    for _ = 1, 40 do step(KEY.LEFT); khrRun(1500); step(KEY.RIGHT); khrRun(1500) end
    he2eShot("7_05_littleroot")
    he2eCheck("Birch's National Dex scene played on the way out", var(C.VAR_DEX_UPGRADE_JOHTO_STARTER_STATE) >= 2)
    warp(C.MAP_ROUTE101, 10, 12); khrRun(1500)
    for _ = 1, 150 do step(KEY.LEFT); khrRun(1500); step(KEY.RIGHT); khrRun(1500) end -- time for phone calls
    he2eCheck("control after walking about (calls)", map() == C.MAP_ROUTE101 and hascontrol())
    warp(C.MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5); face(KEY.UP); interact(); khrRun(2000)
    he2eShot("7_06_birch")
    he2eState("end of part 7")
    he2eSave(7)
end)
