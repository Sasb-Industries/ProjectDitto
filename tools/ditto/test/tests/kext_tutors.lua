-- Every Kanto mainland tutor teaches its move to a Mew; three lessons are tested in ktm2_tutors.
-- The first (Counter) is also refused with NO first. The Copycat needs a POKe DOLL and takes it.
test(function()
    kextStart()
    setflag(C.FLAG_BADGE05_GET)
    giveitem(C.ITEM_POKE_DOLL)
    local t = {
        {"Counter", C.MAP_CELADON_CITY_DEPARTMENT_STORE_3F, 1, 10, 9, C.MOVE_COUNTER, C.FLAG_KANTO_TUTOR_COUNTER},
        {"Softboiled", C.MAP_CELADON_CITY, 7, 26, 19, C.MOVE_SOFT_BOILED, C.FLAG_KANTO_TUTOR_SOFT_BOILED},
        {"Substitute", C.MAP_FUCHSIA_CITY, 15, 15, 11, C.MOVE_SUBSTITUTE, C.FLAG_MOVE_TUTOR_TAUGHT_SUBSTITUTE},
        {"Metronome", C.MAP_CINNABAR_ISLAND_POKEMON_LAB_RESEARCH_ROOM, 1, 5, 4, C.MOVE_METRONOME, C.FLAG_MOVE_TUTOR_TAUGHT_METRONOME},
        {"SeismicToss", C.MAP_PEWTER_CITY_MUSEUM_1F, 6, 26, 7, C.MOVE_SEISMIC_TOSS, C.FLAG_KANTO_TUTOR_SEISMIC_TOSS},
        {"RockSlide", C.MAP_ROCK_TUNNEL_B1F, 9, 2, 29, C.MOVE_ROCK_SLIDE, C.FLAG_KANTO_TUTOR_ROCK_SLIDE},
        {"ThunderWave", C.MAP_SILPH_CO_2F, 5, 10, 4, C.MOVE_THUNDER_WAVE, C.FLAG_KANTO_TUTOR_THUNDER_WAVE},
        {"MegaPunch", C.MAP_ROUTE4, 5, 47, 3, C.MOVE_MEGA_PUNCH, C.FLAG_KANTO_TUTOR_MEGA_PUNCH},
        {"MegaKick", C.MAP_ROUTE4, 6, 50, 3, C.MOVE_MEGA_KICK, C.FLAG_KANTO_TUTOR_MEGA_KICK},
        {"Mimic", C.MAP_SAFFRON_CITY_COPYCATS_HOUSE_2F, 4, 9, 6, C.MOVE_MIMIC, C.FLAG_MOVE_TUTOR_TAUGHT_MIMIC},
        {"DoubleEdge", C.MAP_VICTORY_ROAD_2F, 13, 40, 9, C.MOVE_DOUBLE_EDGE, C.FLAG_MOVE_TUTOR_TAUGHT_DOUBLE_EDGE},
        {"DreamEater", C.MAP_VIRIDIAN_CITY, 1, 8, 26, C.MOVE_DREAM_EATER, C.FLAG_KANTO_TUTOR_DREAM_EATER},
    }
    for i, e in ipairs(t) do
        local name, m, id, x, y, move, fl = table.unpack(e)
        cmd(7)
        givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
        givemon(C.SPECIES_MEW, 5, C.MOVE_SPLASH) -- low level: no tutor move from level-up
        warp(m, x, y + 1); wait(20)
        local open = kextTalk(m, id, x, y, x, y + 1)
        if not expect(open, name .. ": talking") then log(where()) goto continue end
        wait(60)
        if i == 1 then
            shot("kext_tutor_1_offer")
            dismiss()
            expect(not flag(fl) and not kitmHasMove(1, move), "NO/B refuses")
            expect(kextTalk(m, id, x, y), "talk again")
        end
        expect(ja1UntilPartyMenu(), name .. ": party menu " .. kextText())
        hold(KEY.DOWN, 4); wait(20)
        if i == 1 then shot("kext_tutor_2_party") end
        hold(KEY.A, 4); wait(150)
        if i == 1 then shot("kext_tutor_3_learned") end
        ja1Mash(nil, 40)
        expect(kitmHasMove(1, move), name .. ": Mew learned it")
        expect(flag(fl), name .. ": flag set")
        if name == "Mimic" then expect(ja1Count(C.ITEM_POKE_DOLL) == 0, "POKe DOLL taken") end
        if name ~= "Mimic" then
            expect(kextTalk(m, id, x, y), name .. ": talk after")
            wait(90)
            shot("kext_tutor_4_" .. name)
            dismiss()
        end
        ::continue::
    end
end)
