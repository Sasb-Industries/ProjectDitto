-- Hoenn end to end, part 6: Stern's interview and the submarine, the Aqua Hideout, the rival at
-- Lilycove, Tate and Liza, the Space Center beside Steven, Dive and the Seafloor Cavern.
-- From part 5's save; warps between scenes and the Latios are test aids.
test(function()
    he2eLate(5)
    -- test aid: a level 100 Latios second, so the double battles end without a switch
    givemon(C.SPECIES_LATIOS, 100, C.MOVE_DRAGON_CLAW, C.MOVE_PSYCHIC, C.MOVE_SURF)
    he2eSwap(1, 4)
    ke2eHeal()
    warp(C.MAP_SLATEPORT_CITY, 28, 15)
    he2eCheck("Stern's interview", khrTalk(28, 13, function() return var(C.VAR_SLATEPORT_CITY_STATE) == 2 end))
    he2eCheck("in the harbor", map() == C.MAP_SLATEPORT_CITY_HARBOR)
    khrStepInto(KEY.LEFT, 6)
    he2eCheck("Aqua took the submarine", var(C.VAR_SLATEPORT_HARBOR_STATE) == 2 and flag(C.FLAG_MET_TEAM_AQUA_HARBOR))
    he2eShot("6_01_harbor")

    warp(C.MAP_AQUA_HIDEOUT_B2F, 27, 16)
    khrTalk(23, 19, function() return flag(C.FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE) end)
    he2eCheck("Matt beaten, the submarine leaves", flag(C.FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE))

    warp(C.MAP_LILYCOVE_CITY, 27, 9); face(KEY.UP)
    local b = 0
    if talkto(27, 7) then b = khrRun(3000, true) end
    he2eCheck("the rival at Lilycove", b == 1)
    he2eShot("6_02_lilycove")

    ke2eHeal()
    warp(C.MAP_MOSSDEEP_CITY_GYM, 23, 9); face(KEY.UP); talkto(23, 7); he2eDouble()
    he2eCheck("MIND BADGE", flag(C.FLAG_BADGE07_GET) and var(C.VAR_MOSSDEEP_CITY_STATE) == 1)
    warp(C.MAP_MOSSDEEP_CITY, 43, 21); khrStepInto(KEY.LEFT, 2)
    he2eCheck("Magma walk into the Space Center", var(C.VAR_MOSSDEEP_CITY_STATE) == 2)
    ke2eHeal()
    warp(C.MAP_MOSSDEEP_CITY_SPACE_CENTER_2F, 13, 8); khrRun(3000, true)
    he2eCheck("three grunts beaten", var(C.VAR_MOSSDEEP_SPACE_CENTER_STATE) == 2)
    ke2eHeal()
    for _ = 1, 3 do talkto(1, 8); if not hascontrol() then break end end
    for _ = 1, 60 do
        hold(KEY.A, 4); wait(30)
        if (emu:read32(SYM.gMain + 4) & ~1) ~= (sym("CB2_Overworld") & ~1) then break end
    end
    wait(120)
    for i = 1, 3 do
        hold(KEY.A, 4); wait(30); hold(KEY.A, 4); wait(40)
        if i < 3 then hold(KEY.DOWN, 4); wait(20) end
    end
    hold(KEY.A, 4); wait(60)
    for _ = 1, 100 do if ktrInBattle() then break end; hold(KEY.A, 4); wait(20) end
    he2eCheck("the multi battle started", ktrInBattle())
    he2eShot("6_03_multi")
    he2eDouble(5000)
    he2eCheck("Maxie beaten at the Space Center", flag(C.FLAG_DEFEATED_MAGMA_SPACE_CENTER) and var(C.VAR_STEVENS_HOUSE_STATE) == 1)
    he2eCheck("party whole after the multi battle", emu:read8(SYM.gPlayerPartyCount) == 5)
    warp(C.MAP_MOSSDEEP_CITY_STEVENS_HOUSE, 4, 8); khrRun()
    he2eCheck("Steven gave Dive", flag(C.FLAG_RECEIVED_HM_DIVE) and hmcount(C.ITEM_HM08) == 1)
    he2eShot("6_04_dive")

    ke2eHeal()
    warp(C.MAP_SEAFLOOR_CAVERN_ROOM9, 17, 44); khrStepInto(KEY.UP, 3)
    he2eCheck("Kyogre woke", var(C.VAR_SOOTOPOLIS_CITY_STATE) == 1)
    he2eShot("6_05_seafloor")
    he2eState("end of part 6")
    he2eSave(6)
end)
