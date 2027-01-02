-- End-to-end playthrough, part 9: Blaine's badge to the quest's end. Bill's news, HM07 and invitation on the way out of
-- Cinnabar's gym, Celio, Two and Three Island (bikers, Lostelle, Hypno), the delivery, the sail home
-- and the flight back to Pallet. Loads state 8, saves state 9. All walking is real.
test(function()
    ke2eLoad(8)
    repel(); ke2eHeal()
    -- MEWTWO leads again (part 8 put KINGDRA first for Blaine)
    local mewtwo = ke2e2SlotWith(C.MOVE_PSYCHIC)
    if mewtwo ~= 0 then ke2e2Swap(0, mewtwo) end
    expect(ke2e2SlotWith(C.MOVE_PSYCHIC) == 0, "MEWTWO leads")
    expect(at(C.MAP_CINNABAR_ISLAND_GYM), "part 8 ended in Cinnabar Gym (" .. where() .. ")")
    expect(ksstSevii() == 0 and hmcount(C.ITEM_HM07) == 0, "no Sevii yet, no Waterfall")

    -- Bill runs up on the way out and takes the player to One Island
    ke2eGo(25, 22)
    ke2eUseWarp(25, 23)
    ke2eAdvance(2000)
    ke2eShot("9_01_one_center")
    expect(at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F), "Bill took us to One Island's Center (" .. where() .. ")")
    expect(ksstSevii() == 4, "Celio met (" .. ksstSevii() .. ")")
    expect(ksstKey(C.ITEM_METEORITE) == 1 and ksstKey(C.ITEM_TRI_PASS) == 1, "Meteorite and Tri-Pass")
    expect(hmcount(C.ITEM_HM07) == 1, "BILL gave HM07 outside the gym")

    -- One Island -> Two Island -> the Game Corner
    ke2e2Sail("OneIsland_Harbor", 1, "TwoIsland_Harbor", "9_one_menu")
    expect(ke2eTo("TwoIsland_JoyfulGameCorner"), "into the Game Corner (" .. where() .. ")")
    ke2eAdvance(400)
    ke2eShot("9_02_corner")
    expect(ksstSevii() == 5 and ksstBikers() == 2, "asked to find Lostelle (" .. ksstSevii() .. ", " .. ksstBikers() .. ")")
    expect(ksstKey(C.ITEM_METEORITE) == 1, "not delivered yet")

    -- Two Island -> Three Island; the bikers
    ke2e2Sail("TwoIsland_Harbor", 2, "ThreeIsland_Harbor", "9_two_menu")
    expect(ke2eTo("ThreeIsland"), "up to Three Island (" .. where() .. ")")
    ke2eShot("9_03_three")
    expect(ke2eGo(9, 29), "up the road to the gang (" .. where() .. ")")
    step(KEY.UP); step(KEY.UP) -- the boss arrives
    ke2eAdvance(600)
    expect(ksstBikers() == 3, "the boss arrived (" .. ksstBikers() .. ")")
    step(KEY.UP) -- the gang turns on us: five battles
    ke2eAdvance(4000)
    ke2eShot("9_04_bikers_done")
    expect(ksstBikers() == 4, "the gang is beaten (" .. ksstBikers() .. ")")
    expect(objat(9, 24) == nil and objat(9, 23) == nil, "the bikers have gone")
    expect(ke2eTalk(7, 24), "the islander (" .. where() .. ")")
    ke2eAdvance()
    expect(keBagCount(C.ITEM_FULL_RESTORE) >= 1, "Full Restore")

    -- Berry Forest
    expect(ke2eTo("ThreeIsland_BerryForest"), "through Bond Bridge to Berry Forest (" .. where() .. ")")
    ke2eShot("9_05_forest")
    repel()
    expect(ke2eTalk(4, 8), "reached Lostelle (" .. where() .. ")")
    ke2eAdvance(2000)
    ke2eShot("9_06_after_hypno")
    expect(at(C.MAP_TWO_ISLAND_JOYFUL_GAME_CORNER), "warped to her daddy (" .. where() .. ")")
    expect(ksstSevii() == 7, "thanked (" .. ksstSevii() .. ")")
    expect(keBagCount(C.ITEM_IAPAPA_BERRY) == 1, "Iapapa Berry")

    -- the delivery
    expect(ke2eTalk(5, 5), "the daddy (" .. where() .. ")")
    ke2eAdvance()
    expect(ksstSevii() == 8 and ksstKey(C.ITEM_METEORITE) == 0, "Meteorite delivered (" .. ksstSevii() .. ")")
    expect(keBagCount(C.ITEM_MOON_STONE) >= 1, "Moon Stone")

    -- back to One Island and out to Cinnabar
    repel()
    ke2e2Sail("TwoIsland_Harbor", 1, "OneIsland_Harbor", "9_two_home_menu")
    expect(ke2eTo("OneIsland_PokemonCenter_1F", 11, 7), "back in the Center (" .. where() .. ")")
    step(KEY.RIGHT)
    ke2eAdvance(2000)
    ke2eShot("9_07_home")
    expect(at(C.MAP_CINNABAR_ISLAND), "sailed home (" .. where() .. ")")
    expect(ksstSevii() == 10 and flag(C.FLAG_KANTO_STORY_SEVII_QUEST_DONE), "quest done (" .. ksstSevii() .. ")")
    expect(hmcount(C.ITEM_HM07) == 1 and keBagCount(C.ITEM_CHOICE_BAND) >= 1, "no second HM07; CELIO's CHOICE BAND")
    expect(flag(C.FLAG_BADGE_KANTO_7_GET) and not flag(C.FLAG_BADGE_KANTO_8_GET), "seven Kanto badges")
    expect(objat(20, 7) == nil and objat(21, 8) == nil, "Bill is gone")

    -- home to Pallet by Fly, and Mom still stands in
    expect(ke2e2Fly(KE2E2_FLY.pallet, C.MAP_PALLET_TOWN), "flew to Pallet (" .. where() .. ")")
    ke2eShot("9_08_pallet")
    expect(ke2eTo("PalletTown_PlayersHouse_1F"), "into the house (" .. where() .. ")")
    emu:write16(sym("gPlayerParty") + 0x56, 1)
    expect(ke2eTalk(8, 4), "talked to Mom (" .. where() .. ")")
    ke2eAdvance()
    expect(emu:read16(sym("gPlayerParty") + 0x56) == emu:read16(sym("gPlayerParty") + 0x58), "she heals the party")
    expect(ke2eTo("PalletTown"), "out again (" .. where() .. ")")
    ke2eSave(9)
end)
