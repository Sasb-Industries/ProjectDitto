-- The S.S. Anne: the rival's ambush on the 2F corridor (his team follows the player's starter),
-- the seasick captain's gift, and the ship sailing once the player steps off the pier.
test(function()
    ka3Start()
    setvar(C.VAR_KANTO_STARTER, 2) -- Squirtle: the rival has Bulbasaur

    -- rival
    warp(C.MAP_SSANNE_2F_CORRIDOR, 31, 9)
    walk(KEY.UP, 3)
    wait(80)
    shot("ka3_ssanne_rival_1")
    expect(ktrInBattle() or hascontrol() == false, "the rival stopped the player")
    expect(ka3Fight(), "the rival's battle was won")
    shot("ka3_ssanne_rival_2")
    ka3Advance("ka3_ssanne_rival_3", 3)
    expect(var(C.VAR_KANTO_STORY_SSANNE_RIVAL) == 1, "the rival is marked beaten")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_SS_ANNE_BULBASAUR"))), "the Bulbasaur team's flag is set")
    -- the corridor is free now
    walk(KEY.DOWN, 2); walk(KEY.UP, 2)
    expect(hascontrol() and var(C.VAR_KANTO_STORY_SSANNE_RIVAL) == 1, "walking the corridor again triggers nothing")

    -- captain: a gift, then the scene var says the ship will sail
    expect(var(C.VAR_KANTO_STORY_VERMILION_SCENE) == 0, "the ship has not been told to sail")
    warp(C.MAP_SSANNE_CAPTAINS_OFFICE, 4, 6)
    expect(talkto(5, 4), "reached the captain (" .. where() .. ")")
    ka3Advance("ka3_ssanne_captain", 6)
    expect(flag(C.FLAG_KANTO_GOT_HM01) and var(C.VAR_KANTO_STORY_VERMILION_SCENE) == 1, "the captain's gift sets the sail scene")
    expect(hmcount(C.ITEM_HM01) == 1, "without CUT, the captain gives HM01")
    interact(); ka3Advance()
    expect(var(C.VAR_KANTO_STORY_VERMILION_SCENE) == 1, "a second talk changes nothing")

    -- step back onto the pier's deck: the ship sails, the player lands in Vermilion
    warp(C.MAP_SSANNE_EXTERIOR, 32, 5)
    wait(200); shot("ka3_ssanne_sailing_1")
    wait(200); shot("ka3_ssanne_sailing_2")
    for _ = 1, 20 do
        if at(C.MAP_VERMILION_CITY) then break end
        wait(60)
    end
    shot("ka3_ssanne_sailing_3")
    expect(at(C.MAP_VERMILION_CITY), "back in Vermilion after the ship sailed (" .. where() .. ")")
    wait(120)
    expect(var(C.VAR_KANTO_STORY_VERMILION_SCENE) == 3, "the scene var says it has sailed (" .. var(C.VAR_KANTO_STORY_VERMILION_SCENE) .. ")")
    expect(hascontrol(), "the player has control (" .. where() .. ")")
    shot("ka3_ssanne_sailing_4")

    -- with HM01 already owned the captain gives a SEA INCENSE instead
    clearflag(C.FLAG_KANTO_GOT_HM01)
    setvar(C.VAR_KANTO_STORY_VERMILION_SCENE, 0)
    warp(C.MAP_SSANNE_CAPTAINS_OFFICE, 4, 6)
    expect(talkto(5, 4), "reached the captain again")
    ka3Advance("ka3_ssanne_captain_incense", 8)
    expect(keBagCount(C.ITEM_SEA_INCENSE) == 1 and hmcount(C.ITEM_HM01) == 1, "with HM01 owned he gives a SEA INCENSE, not a second HM")
    expect(var(C.VAR_KANTO_STORY_VERMILION_SCENE) == 1, "and the ship is told to sail")
end)
