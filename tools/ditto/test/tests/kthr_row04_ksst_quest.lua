-- Story thread: row04, played as tests/ksst_quest.lua plays it, with the new pages watched.
-- The whole Sevii 1-3 quest in play, from Blaine's badge to its end, each step shut before its turn.
test(function()
    kthrWatch({row04 = "machine picked up"}) -- BILL passes CELIO's message on at CINNABAR
    ksstStart(6)
    warp(C.MAP_CINNABAR_ISLAND, 20, 5)
    wait(60)
    expect(hascontrol() and ksstSevii() == 0, "before Blaine nothing happens (" .. ksstSevii() .. ")")
    expect(objat(20, 7) == nil, "before Blaine no Bill")
    expect(enterdoor(C.MAP_CINNABAR_ISLAND, 14, 11, C.MAP_CINNABAR_ISLAND_POKEMON_CENTER_1F), "entered the Center")
    expect(objat(11, 5) == nil and ksstSevii() == 0, "before Blaine no Bill in the Center")

    kantobadges(7)
    warp(C.MAP_CINNABAR_ISLAND, 20, 5)
    wait(200)
    shot("ksst_cinnabar_bill")
    ksstRun("cinnabar", 2)
    expect(at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F), "Bill took us to One Island and into the Center (" .. where() .. ")")
    expect(ksstSevii() == 4, "Celio met (" .. ksstSevii() .. ")")
    expect(ksstKey(C.ITEM_METEORITE) == 1 and ksstKey(C.ITEM_TRI_PASS) == 1, "Meteorite and Tri-Pass")
    expect(hmcount(C.ITEM_HM07) == 1, "BILL gave HM07 outside CINNABAR's gym")
    shot("ksst_one_center")

    -- the leave trigger is not armed yet
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 11, 7)
    step(KEY.RIGHT); wait(30)
    expect(hascontrol() and ksstSevii() == 4, "no departure before the delivery")

    -- One Island harbor: the ferry offers Vermilion, Two and Three Island (not 4-7)
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    ksstSail(1, "one_menu") -- TWO ISLAND
    expect(at(C.MAP_TWO_ISLAND_HARBOR), "sailed to Two Island (" .. where() .. ")")
    shot("ksst_two_harbor")

    -- Three Island before the Game Corner: the bikers bar the road and nothing starts
    warp(C.MAP_THREE_ISLAND, 9, 29)
    shot("ksst_three_before")
    goany(9, 20, {replans = 12})
    wait(60)
    expect(hascontrol() and ksstBikers() == 0, "no biker scene yet (" .. ksstBikers() .. ")")
    local _, y = pos()
    expect(y > 22, "the gang blocks the road north (" .. where() .. ")")

    -- Lostelle before she is asked for: nothing
    warp(C.MAP_THREE_ISLAND_BERRY_FOREST, 4, 9)
    face(KEY.UP); interact()
    ksstRun("lostelle_early", 3)
    expect(ksstSevii() == 4 and at(C.MAP_THREE_ISLAND_BERRY_FOREST), "early talk to Lostelle does nothing")

    -- The Game Corner: her daddy asks
    expect(enterdoor(C.MAP_TWO_ISLAND, 39, 9, C.MAP_TWO_ISLAND_JOYFUL_GAME_CORNER) or at(C.MAP_TWO_ISLAND_JOYFUL_GAME_CORNER), "into the Game Corner")
    ksstRun("corner", 3)
    expect(ksstSevii() == 5 and ksstBikers() == 2, "asked to find Lostelle (" .. ksstSevii() .. ")")
    shot("ksst_corner_after")
    -- the daddy does not take the Meteorite yet
    expect(talkto(5, 5), "reached the daddy")
    ksstRun("daddy_early", 3)
    expect(ksstKey(C.ITEM_METEORITE) == 1 and ksstSevii() == 5, "no delivery before Lostelle is found (" .. ksstKey(C.ITEM_METEORITE) .. ", " .. ksstSevii() .. ", " .. where() .. ")")

    -- Three Island: the boss arrives, then the fight
    warp(C.MAP_THREE_ISLAND, 9, 29)
    shot("ksst_three_boss")
    step(KEY.UP); step(KEY.UP)
    ksstRun("boss", 3)
    expect(ksstBikers() == 3, "the boss arrived (" .. ksstBikers() .. ")")
    step(KEY.UP)
    ksstRun("bikers", 6, 400)
    expect(ksstBikers() == 4, "the gang is beaten (" .. ksstBikers() .. ")")
    expect(objat(9, 24) == nil and objat(9, 23) == nil, "the bikers have gone")
    shot("ksst_three_clear")
    expect(talkto(7, 24), "reached the islander")
    ksstRun("restore", 3)
    expect(keBagCount(C.ITEM_FULL_RESTORE) == 1, "Full Restore")

    -- Berry Forest: Hypno and Lostelle
    warp(C.MAP_THREE_ISLAND_BERRY_FOREST, 4, 9)
    face(KEY.UP); interact()
    ksstRun("hypno", 5, 300)
    expect(at(C.MAP_TWO_ISLAND_JOYFUL_GAME_CORNER), "warped to her daddy (" .. where() .. ")")
    expect(ksstSevii() == 7, "thanked (" .. ksstSevii() .. ")")
    expect(keBagCount(C.ITEM_IAPAPA_BERRY) == 1, "Iapapa Berry")
    shot("ksst_corner_found")

    -- Delivery
    expect(talkto(5, 5), "reached the daddy again")
    ksstRun("delivery", 3)
    expect(ksstSevii() == 8 and ksstKey(C.ITEM_METEORITE) == 0, "Meteorite delivered")
    expect(keBagCount(C.ITEM_MOON_STONE) == 1, "Moon Stone")
    expect(hmcount(C.ITEM_HM07) == 1, "still one HM07")

    -- Home: One Island Center, then Cinnabar
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 9, 9)
    go(11, 8)
    step(KEY.RIGHT)
    ksstRun("leave", 3)
    expect(at(C.MAP_CINNABAR_ISLAND), "sailed home (" .. where() .. ")")
    expect(ksstSevii() == 10, "quest done (" .. ksstSevii() .. ")")
    expect(flag(C.FLAG_KANTO_STORY_SEVII_QUEST_DONE), "the quest flag")
    expect(hmcount(C.ITEM_HM07) == 1 and keBagCount(C.ITEM_CHOICE_BAND) == 1, "no second HM07; CELIO's CHOICE BAND (" .. hmcount(C.ITEM_HM07) .. ")")
    shot("ksst_home")

    -- afterwards: no more scenes, Center Bill gone
    warp(C.MAP_CINNABAR_ISLAND, 20, 5)
    wait(60)
    expect(hascontrol() and objat(20, 7) == nil and objat(21, 8) == nil, "no Bill after the quest")
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 11, 7)
    step(KEY.RIGHT); wait(30)
    expect(hascontrol() and at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F), "no second departure")
    expect(kthrSaw("row04") > 0, "row04: the line was shown (" .. kthrSaw("row04") .. " pages)")
end)
