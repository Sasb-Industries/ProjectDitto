-- One-time tutors teach three times in all, then refuse: one each in Hoenn, Kanto and Sevii (Johto has
-- no one-time tutor). Metronome's two tutors share one count.
test(function()
    kansReady()
    ktm2Three(C.MAP_MAUVILLE_CITY, 13, 7, C.SPECIES_GEODUDE, C.MOVE_ROLLOUT, "ktm2_rollout")
    ktm2Three(C.MAP_CELADON_CITY_DEPARTMENT_STORE_3F, 10, 9, C.SPECIES_MEW, C.MOVE_COUNTER, "ktm2_counter")
    ktm2Three(C.MAP_FOUR_ISLAND_HOUSE1, 8, 3, C.SPECIES_SNORLAX, C.MOVE_BODY_SLAM, "ktm2_bodyslam")

    cmd(7); givemon(C.SPECIES_MEW, 5, C.MOVE_SPLASH)
    expect(not kitmHasMove(0, C.MOVE_METRONOME), "Mew does not know METRONOME yet")
    local _, taught = ktm2Lesson(C.MAP_FALLARBOR_TOWN_MART, 7, 2, "ktm2_metro_hoenn")
    expect(taught and kitmHasMove(0, C.MOVE_METRONOME), "Fallarbor teaches METRONOME (lesson 1)")
    ktm2Three(C.MAP_CINNABAR_ISLAND_POKEMON_LAB_RESEARCH_ROOM, 5, 4, C.SPECIES_MEW, C.MOVE_METRONOME, "ktm2_metro", 2, 1)
    cmd(7); givemon(C.SPECIES_MEW, 5, C.MOVE_SPLASH)
    local confirm, again = ktm2Lesson(C.MAP_FALLARBOR_TOWN_MART, 7, 2, "ktm2_metro_back")
    expect(not confirm and not again, "Fallarbor has none left either")
end)
