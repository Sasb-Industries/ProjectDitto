-- End-to-end playthrough, part 6: back to Lavender, Pokemon Tower (the rival on 2F, the
-- Marowak ghost unmasked by the SILPH SCOPE, the Rockets on 7F, Mr. Fuji and the POKe FLUTE),
-- Snorlax on Route 12, then Route 13 to 18 to Fuchsia and Koga.
-- Starts from part 5's end state; ends with ke2eSave(6).
local SAFFRON_GATES = {
    SaffronCity = true, Route5_SouthEntrance = true, Route6_NorthEntrance = true,
    Route7_EastEntrance = true, Route8_WestEntrance = true, DiglettsCave_NorthEntrance = true,
    DiglettsCave_SouthEntrance = true, DiglettsCave_B1F = true,
}
test(function()
    ke2eLoad(5)
    expect(flag(C.FLAG_BADGE_KANTO_4_GET), "part 5 ended with the RAINBOWBADGE (" .. where() .. ")")
    repel(); ke2eHeal()
    ke2eAvoid = SAFFRON_GATES

    -- Beat: Celadon to Lavender by Route 7, the Underground Path and Route 8
    expect(ke2eTo("LavenderTown"), "to Lavender Town (" .. where() .. ")")
    ke2eShot("6_01_lavender")
    -- Beat: Pokemon Tower, floor by floor
    expect(ke2eTo("PokemonTower_1F"), "into the tower (" .. where() .. ")")
    ke2eShot("6_02_tower_1f")
    -- the rival stops the player on 2F (the router plays that scene out on the way)
    expect(ke2eTo("PokemonTower_3F"), "up to 3F (" .. where() .. ")")
    expect(flag(C.FLAG_KANTO_HIDE_TOWER_RIVAL), "the rival was met on 2F and is gone")
    expect(ke2eTo("PokemonTower_6F"), "up to 6F (" .. where() .. ")")
    ke2eShot("6_03_tower_6f")
    -- 6F: the Marowak ghost on the way, unmasked by the SILPH SCOPE
    expect(ke2eTo("PokemonTower_7F"), "up to 7F (" .. where() .. ")")
    expect(flag(C.FLAG_KANTO_STORY_MAROWAK_CALMED), "the Marowak ghost was laid to rest")
    ke2eShot("6_04_tower_7f")
    -- 7F: three Rockets stand between the player and Mr. Fuji
    expect(ke2eTalk(11, 4), "reached Mr. Fuji past the Rockets (" .. where() .. ")")
    ke2eAdvance(600)
    for i = 19, 21 do expect(flag(ka4Flag("TRAINER_KANTO_TEAM_ROCKET_GRUNT_" .. i)), "7F: grunt " .. i .. " beaten") end
    ke2eShot("6_05_fuji_home")
    expect(flag(C.FLAG_KANTO_RESCUED_MR_FUJI), "Mr. Fuji is rescued")
    expect(ke2eTalk(3, 3), "talked to Mr. Fuji at home (" .. where() .. ")")
    ke2eAdvance()
    ke2eShot("6_06_flute")
    expect(ka4Count(C.ITEM_POKE_FLUTE) == 1, "got the POKe FLUTE")

    -- Beat: Snorlax asleep on Route 12 wakes to the flute
    expect(ke2eTo("Route12", 14, 69), "walked down Route 12 to Snorlax (" .. where() .. ")")
    ke2eShot("6_07_snorlax_road")
    expect(ke2eGo(14, 69), "stood north of Snorlax (" .. where() .. ")")
    face(KEY.DOWN); interact()
    ke2eAdvance(800)
    ke2eShot("6_08_snorlax_done")
    expect(flag(C.FLAG_KANTO_HIDE_ROUTE_12_SNORLAX), "Snorlax is gone from Route 12")

    -- Beat: Fuchsia City and Koga
    expect(ke2eTo("FuchsiaCity"), "to Fuchsia City (" .. where() .. ")")
    ke2eShot("6_09_fuchsia")
    ke2eAvoid = nil
    expect(ke2eTo("FuchsiaCity_Gym"), "into Fuchsia Gym (" .. where() .. ")")
    ke2eShot("6_10_koga_door")
    expect(ke2eGo(7, 14), "walked through the invisible walls to below Koga (" .. where() .. ")")
    expect(ke2eTalk(7, 13), "talked to Koga")
    ke2eAdvance(900)
    ke2eShot("6_11_koga_done")
    expect(flag(C.FLAG_BADGE_KANTO_5_GET), "the SOULBADGE")
    expect(ka4Count(C.ITEM_TM06) == 1, "TM06")
    ke2eSave(6)
end)
