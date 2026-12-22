-- Hoenn end to end, part 5: walking back into Hoenn by the sea link, digging through Route 118, the
-- Weather Institute, the rival, Fortree and Winona, Mt. Pyre and the Magma Hideout.
-- Test aids: Kanto's and Johto's story flags (he2eKantoJohtoDone), the lead at level 100 with Dragon
-- Claw, a level 100 Kyogre leading and a Dugtrio with Dig added to the party, and warps between scenes.
test(function()
    he2eLate(4)
    he2eKantoJohtoDone()
    cmd(16, 0, 100)
    he2eSetMove(0, 0, C.MOVE_DRAGON_CLAW)
    givemon(C.SPECIES_KYOGRE, 100, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE, C.MOVE_STRENGTH)
    givemon(C.SPECIES_DUGTRIO, 90, C.MOVE_DIG)
    he2eSwap(0, 1) -- Kyogre leads; Blaziken second

    -- back the way we came: from the Tidal Isle into Tidal Hollow and out to Route 135
    ke2eGo(9, 13, {noclear = true}); he2eRun()
    local function exit(dir, map_, what)
        local m = map(); if dir == KEY.UP then step(dir) else hold(dir, 20) end
        leftmap(m); he2eRun()
        he2eCheck(what, map() == map_)
    end
    exit(KEY.UP, C.MAP_TIDAL_HOLLOW_WEST, "into Tidal Hollow West")
    ke2eGo(10, 15, {noclear = true}); surfon(KEY.RIGHT); ke2eGo(20, 15, {noclear = true}); ke2eGo(23, 16, {noclear = true})
    exit(KEY.DOWN, C.MAP_TIDAL_HOLLOW_HALL, "the Hall")
    ke2eGo(6, 7, {noclear = true}); surfon(KEY.RIGHT); ke2eGo(9, 18, {noclear = true}); ke2eGo(11, 22, {noclear = true})
    exit(KEY.DOWN, C.MAP_TIDAL_HOLLOW_EAST, "Tidal Hollow East")
    ke2eGo(4, 5, {noclear = true}); surfon(KEY.RIGHT); ke2eGo(16, 18, {noclear = true}); ke2eGo(16, 20, {noclear = true})
    exit(KEY.DOWN, C.MAP_ROUTE135, "out on Route 135")
    he2eCheck("back in Hoenn: the last leg and the railway open", flag(C.FLAG_DITTO_RETURNED_TO_HOENN) and flag(C.FLAG_DITTO_RAILWAY_OPEN))
    he2eShot("5_01_back")

    -- Route 118: Dig under the storm debris
    warp(C.MAP_ROUTE118, 58, 3); face(KEY.UP)
    he2ePartyMove(2, 0)
    for _ = 1, 400 do if at(C.MAP_ROUTE119) then break end wait(1) end
    wait(120); he2eRun()
    he2eCheck("Dig comes up on Route 119, eastern Hoenn open", map() == C.MAP_ROUTE119 and flag(C.FLAG_DITTO_EAST_HOENN_OPEN))
    he2eShot("5_02_route119")

    warp(C.MAP_ROUTE119_WEATHER_INSTITUTE_2F, 17, 2)
    he2eCheck("Shelly beaten", khrTalk(4, 6, function() return var(C.VAR_WEATHER_INSTITUTE_STATE) == 1 end))
    he2eShot("5_03_institute")
    he2eCheck("Castform joined", emu:read8(SYM.gPlayerPartyCount) == 4)

    warp(C.MAP_ROUTE119, 25, 33)
    step(KEY.UP); step(KEY.UP); wait(200)
    he2eShot("5_04_rival")
    local b = khrRun(3000)
    he2eCheck("the rival on Route 119", b == 1 and var(C.VAR_ROUTE119_STATE) == 1 and flag(C.FLAG_RECEIVED_HM_FLY))

    warp(C.MAP_FORTREE_CITY_POKEMON_CENTER_1F, 7, 7); he2eRun()
    local r = he2eRespawn()
    he2eCheck("a Hoenn Center takes the respawn point back", r == C.MAP_FORTREE_CITY)

    warp(C.MAP_ROUTE120, 14, 15); face(KEY.LEFT); interact(); khrRun(900, true)
    he2eCheck("Steven gave the Devon Scope", flag(C.FLAG_RECEIVED_DEVON_SCOPE))
    warp(C.MAP_FORTREE_CITY, 24, 8); face(KEY.RIGHT); interact(); khrRun(900, true)
    he2eCheck("the Kecleon fled", flag(C.FLAG_KECLEON_FLED_FORTREE))
    ke2eHeal(); warp(C.MAP_FORTREE_CITY_GYM, 15, 3); face(KEY.UP); interact(); khrRun(2500)
    he2eCheck("FEATHER BADGE", flag(C.FLAG_BADGE06_GET))
    he2eShot("5_05_winona")

    -- the Aqua grunts leaving Route 121, then Mt. Pyre
    warp(C.MAP_ROUTE121, 26, 6); khrStepInto(KEY.LEFT, 2)
    he2eCheck("Route 121's grunts move out", var(C.VAR_ROUTE121_STATE) == 1)
    warp(C.MAP_MT_PYRE_SUMMIT, 23, 8); step(KEY.UP); khrRun(2500)
    he2eCheck("Aqua take the orb on Mt. Pyre", var(C.VAR_MT_PYRE_STATE) == 1)
    he2eShot("5_06_pyre")
    warp(C.MAP_JAGGED_PASS, 16, 21)
    he2eCheck("the emblem readies the hideout", var(C.VAR_JAGGED_PASS_STATE) == 1)
    warp(C.MAP_JAGGED_PASS, 14, 16); step(KEY.UP); khrRun()
    he2eCheck("hideout entrance opened", var(C.VAR_JAGGED_PASS_STATE) == 2)
    warp(C.MAP_MAGMA_HIDEOUT_4F, 15, 21); face(KEY.RIGHT); interact(); khrRun(2500)
    he2eCheck("Maxie beaten, Groudon wakes", var(C.VAR_SLATEPORT_CITY_STATE) == 1 and flag(C.FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT))
    he2eShot("5_07_hideout")
    he2eState("end of part 5")
    he2eSave(5)
end)
