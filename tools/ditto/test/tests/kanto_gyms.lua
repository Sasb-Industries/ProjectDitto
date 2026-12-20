-- The placeholder Kanto gym leaders: walk in from the door, talk, get the badge; a
-- second talk says the badge is already owned. Saffron's leader is reached over the
-- teleport pads (kanto_saffron_gym.lua); Viridian's is in kanto_viridian_gym.lua.
-- FireRed's gym trainers are marked beaten so they do not stop the walk. Celadon's leader
-- is behind a cut tree, as in FireRed, so the party knows Cut.
local GYMS = {
    -- name, city, door x, door y, gym map, leader x, leader y, badge flag
    {"pewter", C.MAP_PEWTER_CITY, 15, 16, C.MAP_PEWTER_CITY_GYM, 6, 5, C.FLAG_BADGE_KANTO_1_GET},
    {"cerulean", C.MAP_CERULEAN_CITY, 31, 21, C.MAP_CERULEAN_CITY_GYM, 8, 6, C.FLAG_BADGE_KANTO_2_GET},
    {"vermilion", C.MAP_VERMILION_CITY, 14, 25, C.MAP_VERMILION_CITY_GYM, 5, 8, C.FLAG_BADGE_KANTO_3_GET},
    {"celadon", C.MAP_CELADON_CITY, 11, 30, C.MAP_CELADON_CITY_GYM, 6, 4, C.FLAG_BADGE_KANTO_4_GET},
    {"fuchsia", C.MAP_FUCHSIA_CITY, 9, 32, C.MAP_FUCHSIA_CITY_GYM, 7, 13, C.FLAG_BADGE_KANTO_5_GET},
    {"cinnabar", C.MAP_CINNABAR_ISLAND, 20, 4, C.MAP_CINNABAR_ISLAND_GYM, 24, 10, C.FLAG_BADGE_KANTO_7_GET},
}

test(function()
    newgame()
    keBeatKantoTrainers()
    givemon(C.SPECIES_FARFETCHD, 50, C.MOVE_CUT)
    setflag(C.FLAG_BADGE01_GET)
    for i, g in ipairs(GYMS) do
        local name, city, dx, dy, gym, lx, ly, badge = table.unpack(g)
        expect(enterdoor(city, dx, dy, gym), name .. ": entered the gym (" .. where() .. ")")
        if name == "celadon" then
            expect(go(6, 9), "celadon: walked to the cut tree (" .. where() .. ")")
            face(KEY.UP)
            expect(keCut(), "celadon: cut the tree in front of the leader (" .. where() .. ")")
        end
        local reached = go(lx, ly + 1)
        expect(reached, name .. ": walked from the door to below the leader (" .. where() .. ")")
        if reached then
            face(KEY.UP)
            expect(not flag(badge), name .. ": no badge yet")
            interact()
            if i == 1 then shot("kanto_gym_pewter_leader") end
            local n = dismiss()
            expect(n > 0 and flag(badge), name .. ": the leader gives the badge")
            interact()
            shot("kanto_gym_" .. name .. "_second_talk")
            expect(dismiss() > 0 and hascontrol(), name .. ": the leader speaks again (already have it)")
        end
    end
end)
