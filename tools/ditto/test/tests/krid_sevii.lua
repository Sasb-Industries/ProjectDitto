-- The first crossing to One Island as a player makes it (BILL in Cinnabar's Center, the ferry, the
-- walk to CELIO), a save the moment control returns, CONTINUE, and a blackout; then the ferry home
-- and to another island with a save on each arrival.
MAX_FRAMES = 60 * 60 * 30
test(function()
    ksstStart(7)
    kclkSet(1, 12)
    warp(C.MAP_CINNABAR_ISLAND_POKEMON_CENTER_1F, 7, 6)
    wait(60)
    expect(var(C.VAR_KANTO_SEVII) == 1, "BILL waits")
    expect(talkto(11, 5), "talked to BILL (" .. where() .. ")")
    local calm = 0
    for i = 1, 200 do
        calm = (at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F) and hascontrol()) and calm + 1 or 0
        if calm >= 4 then break end
        if i % 10 == 0 then shot("krid_sevii_walk_" .. i) end
        hold(at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F) and KEY.B or KEY.A, 4); wait(30)
    end
    shot("krid_sevii_after_celio")
    wait(120)
    expect(var(C.VAR_KANTO_SEVII) == 4 and hascontrol(), "met CELIO (" .. where() .. ")")
    shot("krid_sevii_arrived")
    kridSaveContinue("krid_sevii_continued")
    kridWeakLead()
    kridLoseWild("krid_sevii_blackout")
    expect(map() == C.MAP_ONE_ISLAND or map() == C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, "woke on One Island (" .. where() .. ")")
    clearparty(); givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    ksstSail(0)
    expect(at(C.MAP_VERMILION_CITY, 23, 32), "home (" .. where() .. ")")
    kridSaveContinue("krid_sevii_vermilion")
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    ksstSail(2)
    expect(at(C.MAP_THREE_ISLAND_HARBOR) or at(C.MAP_TWO_ISLAND_HARBOR), "sailed (" .. where() .. ")")
    kridSaveContinue("krid_sevii_island")
    kclkRelease()
end)
