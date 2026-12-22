-- End-to-end playthrough, part 5: Lavender to Celadon by the east-west Underground Path (the
-- Saffron gates are shut), the tea lady, the Game Corner's poster, the Rocket Hideout down to
-- Giovanni and the SILPH SCOPE, then Erika.
-- Starts from part 4's end state; ends with ke2eSave(5).
local SAFFRON_GATES = {
    SaffronCity = true, Route5_SouthEntrance = true, Route6_NorthEntrance = true,
    Route7_EastEntrance = true, Route8_WestEntrance = true, DiglettsCave_NorthEntrance = true,
    DiglettsCave_SouthEntrance = true, DiglettsCave_B1F = true,
}
test(function()
    ke2eLoad(4)
    expect(at(C.MAP_LAVENDER_TOWN), "part 4 ended in Lavender (" .. where() .. ")")
    repel(); ke2eHeal()
    ke2eAvoid = SAFFRON_GATES

    -- Beat: Route 8, the Underground Path, Route 7, Celadon
    expect(ke2eTo("Route8"), "to Route 8 (" .. where() .. ")")
    expect(ke2eTo("Route7"), "through the Underground Path to Route 7 (" .. where() .. ")")
    expect(ke2eTo("CeladonCity"), "to Celadon City (" .. where() .. ")")
    ke2eShot("5_01_celadon")

    -- Beat: the tea lady in the condominium
    expect(ke2eTo("CeladonCity_Condominiums_1F"), "into the condominium (" .. where() .. ")")
    expect(ke2eTalk(2, 9), "reached the tea lady")
    ke2eAdvance()
    ke2eShot("5_02_tea")
    expect(ka4Count(C.ITEM_TEA) == 1 and flag(C.FLAG_KANTO_GOT_TEA), "the tea lady gives TEA")

    -- Beat: the Game Corner: the Rocket by the poster, then the poster's switch
    local guard = 0
    expect(ke2eTo("CeladonCity_GameCorner"), "into the Game Corner (" .. where() .. ")")
    ke2eShot("5_03_game_corner")
    expect(ke2eTalk(11, 2), "reached the Rocket by the poster")
    ke2eAdvance(800)
    expect(flag(C.FLAG_KANTO_HIDE_GAME_CORNER_ROCKET), "the Rocket left for good")
    expect(ke2eTalk(11, 1), "reached the poster")
    ke2eAdvance()
    ke2eShot("5_04_poster")
    expect(flag(C.FLAG_KANTO_OPENED_ROCKET_HIDEOUT), "the poster's switch opens the hideout")

    -- Beat: the Rocket Hideout (B1F's lift side is cut off by a barrier; the stairs lead down through the spinner floors)
    -- Beat: down the stairs; B1F's barrier grunt
    expect(ke2eTo("RocketHideout_B1F"), "down to the hideout (" .. where() .. ")")
    ke2eShot("5_05_b1f")
    expect(ke2eTo("RocketHideout_B2F"), "to B2F (" .. where() .. ")")
    ke2eShot("5_06_b2f")
    expect(ke2eSpin("DDDDLLLULLULLULU", "D:28,3 D:28,4 D:28,5 D:28,6 L:27,6 L:26,6 L:25,6 U:25,5 L:24,5 L:23,5 U:23,4 L:22,4 L:21,4 U:21,3 L:20,3 U:20,2"), "B2F: spun to the stairs (" .. where() .. ")")
    pushwarp(KEY.RIGHT)
    expect(at(C.MAP_ROCKET_HIDEOUT_B3F), "down to B3F (" .. where() .. ")")
    ke2eShot("5_07_b3f")
    expect(ke2eSpin("DDLLLLLLDDDLLLLLLDLDLDDLLDDDLLLDDRRLLDDDDDRRRRRUUUUURRRRRURU", "D:18,3 D:18,4 L:17,4 L:16,4 L:15,4 L:14,4 L:13,4 L:12,4 D:12,5 D:12,6 D:12,7 L:11,7 L:10,7 L:9,7 L:8,7 L:7,7 L:6,7 D:6,8 L:5,8 D:5,9 L:2,9 D:2,10 D:6,11 L:5,11 L:4,11 D:4,12 D:4,13 D:4,14 L:3,14 L:2,14 L:1,14 D:1,15 D:1,16 R:2,16 R:7,20 L:6,20 L:5,20 D:5,21 D:5,22 D:5,23 D:5,24 D:5,25 R:6,25 R:7,25 R:8,25 R:9,25 R:10,25 U:10,24 U:10,23 U:10,22 U:10,21 U:10,20 R:11,20 R:12,20 R:13,20 R:14,20 R:15,20 U:15,19 R:16,19 U:16,18"), "B3F: spun to the stairs (" .. where() .. ")")
    pushwarp(KEY.LEFT)
    expect(at(C.MAP_ROCKET_HIDEOUT_B4F), "down to B4F (" .. where() .. ")")
    ke2eShot("5_08_b4f")
    -- the grunt in the north-west corner carries the LIFT KEY
    expect(ke2eTalk(4, 2), "reached the grunt with the key (" .. where() .. ")")
    ke2eAdvance(800)
    expect(ke2eTalk(3, 2), "reached the LIFT KEY (" .. where() .. ")")
    ke2eAdvance()
    expect(ka4Count(C.ITEM_LIFT_KEY) == 1 and flag(C.FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT), "got the LIFT KEY")
    ke2eShot("5_09_lift_key")
    -- the rest of B4F (the door grunts and Giovanni) is cut off from the stairs: back up and take the lift
    expect(ke2eTo("RocketHideout_B3F"), "back up to B3F (" .. where() .. ")")
    walk(KEY.RIGHT, 1); wait(20)
    expect(ke2eSpin("DDLLLLUUUULLUULUULRRRRUUUUUURRRRRR", "D:16,19 D:16,20 L:15,20 L:14,20 L:13,20 L:12,20 U:12,19 U:12,18 U:12,17 U:12,16 L:11,16 L:10,16 U:10,15 U:10,13 L:9,13 U:9,12 U:9,11 L:8,9 R:9,9 R:10,9 R:11,9 R:12,9 U:12,8 U:12,7 U:12,6 U:12,5 U:12,4 U:12,3 R:13,3 R:14,3 R:15,3 R:16,3 R:17,3 R:18,3"), "B3F: spun back to the stairs (" .. where() .. ")")
    ke2eUseWarp(18, 2)
    expect(at(C.MAP_ROCKET_HIDEOUT_B2F), "up to B2F (" .. where() .. ")")
    expect(ke2eTalk(20, 6), "reached the B2F grunt (" .. where() .. ")")
    ke2eAdvance(800)
    expect(ke2eGo(20, 2), "back to the stairs landing (" .. where() .. ")")
    expect(ke2eSpin("DDDLDLLLR", "D:20,3 D:20,4 D:20,5 L:19,5 D:19,6 L:18,6 L:17,6 L:1,4 R:2,4"), "B2F: spun to the Moon Stone (" .. where() .. ")")
    -- the MOON STONE lies in the way of the slide: pick it up
    face(KEY.DOWN); interact(); ke2eAdvance()
    ke2eShot("5_09b_moon_stone")
    expect(ke2eSpin("DDDDRDRRRLLRRRDDLRDRRUUURRRRRRRRRRRRR", "D:2,5 D:2,6 D:2,7 D:2,8 R:3,8 D:3,9 R:8,11 R:9,11 R:14,13 L:13,13 L:10,15 R:11,15 R:12,15 R:13,15 D:13,16 D:13,17 L:8,19 R:9,19 D:13,20 R:14,20 R:15,20 U:15,19 U:15,18 U:15,17 R:16,17 R:17,17 R:18,17 R:19,17 R:20,17 R:21,17 R:22,17 R:23,17 R:24,17 R:25,17 R:26,17 R:27,17 R:28,17"), "B2F: spun to the lift (" .. where() .. ")")
    ke2eUseWarp(28, 16)
    expect(at(C.MAP_ROCKET_HIDEOUT_ELEVATOR), "in the lift (" .. where() .. ")")
    ke2eShot("5_10_elevator")
    expect(ke2eGo(0, 3), "walked to the panel (" .. where() .. ")")
    face(KEY.UP); interact()
    expect(untilmenu(), "the floor menu opens")
    ke2eShot("5_11_lift_menu")
    press(KEY.DOWN, 1, 8) -- B2F -> B4F
    hold(KEY.A, 4)
    for _ = 1, 300 do if hascontrol() then break end wait(1) end
    ke2eShot("5_11b_lifted")
    expect(ke2eGo(2, 4), "walked to the lift doors (" .. where() .. ")")
    ke2eUseWarp(2, 5)
    expect(at(C.MAP_ROCKET_HIDEOUT_B4F), "out of the lift on B4F (" .. where() .. ")")
    expect(ke2eTalk(16, 14), "reached the first door grunt (" .. where() .. ")")
    ke2eAdvance(800)
    expect(ke2eTalk(19, 14), "reached the second door grunt (" .. where() .. ")")
    ke2eAdvance(800)
    ke2eShot("5_12_doors")
    expect(ke2eTalk(19, 4), "reached Giovanni (" .. where() .. ")")
    ke2eAdvance(800)
    ke2eShot("5_13_giovanni")
    expect(flag(C.FLAG_KANTO_STORY_HIDEOUT_CLEARED) and flag(C.FLAG_KANTO_HIDE_CELADON_ROCKETS), "the hideout is cleared")
    expect(ke2eTalk(20, 5), "reached the SILPH SCOPE (" .. where() .. ")")
    ke2eAdvance()
    expect(ka4Count(C.ITEM_SILPH_SCOPE) == 1, "got the SILPH SCOPE")
    ke2eShot("5_14_scope")
    -- the way out: the lift to B1F, where the grunt on its side of the barrier opens it
    expect(ke2eTo("RocketHideout_Elevator"), "back into the lift (" .. where() .. ")")
    expect(ke2eGo(0, 3), "walked to the panel (" .. where() .. ")")
    face(KEY.UP); interact()
    expect(untilmenu(), "the floor menu opens")
    press(KEY.UP, 2, 8) -- B4F -> B1F
    hold(KEY.A, 4)
    for _ = 1, 300 do if hascontrol() then break end wait(1) end
    expect(ke2eGo(2, 4), "walked to the lift doors (" .. where() .. ")")
    ke2eUseWarp(2, 5)
    expect(at(C.MAP_ROCKET_HIDEOUT_B1F), "out of the lift on B1F (" .. where() .. ")")
    ke2eShot("5_15_b1f_lift")
    -- The grunt may spot the player first (it depends on the frame the player arrives on), in
    -- which case the talk never happens but the battle does; either way counts as reaching him.
    local talked = ke2eTalk(21, 27)
    local reached = where()
    ke2eAdvance(800)
    expect(talked or flag(ka4Flag("TRAINER_KANTO_TEAM_ROCKET_GRUNT_12")), "reached the grunt behind the barrier (" .. reached .. ")")
    expect(flag(ka4Flag("TRAINER_KANTO_TEAM_ROCKET_GRUNT_12")), "beat the grunt")
    expect(ke2eTo("CeladonCity"), "walked out through the Game Corner (" .. where() .. ")")
    ke2eShot("5_16_celadon_after")

    -- Beat: Erika
    expect(ke2eTo("CeladonCity_Gym"), "into Celadon Gym (" .. where() .. ")")
    ke2eShot("5_17_erika_gym")
    expect(ke2eGo(6, 5), "cut through to below Erika (" .. where() .. ")")
    expect(ke2eTalk(6, 4), "reached Erika (" .. where() .. ")")
    ke2eAdvance(800)
    ke2eShot("5_18_erika_done")
    expect(flag(C.FLAG_BADGE_KANTO_4_GET), "the RAINBOWBADGE")
    expect(ka4Count(C.ITEM_TM19) == 1 and flag(C.FLAG_KANTO_GOT_TM19_FROM_ERIKA), "TM19")
    ke2eSave(5)
end)
