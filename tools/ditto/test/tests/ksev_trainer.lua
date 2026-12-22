-- A Sevii trainer spots the player on Kindle Road, battles with the team in the data and
-- is remembered as beaten.
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    local id = ktrId("TRAINER_KANTO_SWIMMER_MALE_GARRETT")
    local data = ktrData("TRAINER_KANTO_SWIMMER_MALE_GARRETT")
    warp(C.MAP_ONE_ISLAND_KINDLE_ROAD, 19, 82)
    expect(not flag(ktrFlag(id)), "not beaten yet")
    step(KEY.UP); step(KEY.UP)
    local started = false
    for _ = 1, 40 do
        if ktrInBattle() then started = true break end
        press(KEY.A, 1, 20)
    end
    expect(started, "Garrett's battle started (" .. where() .. ")")
    wait(200)
    local species, level = ktrEnemy(1)
    expect(species == ktrSpeciesId(data.party[1].species) and level == data.party[1].lvl,
        string.format("first enemy is %s Lv %d (got species %s level %s)", data.party[1].species,
            data.party[1].lvl, tostring(species), tostring(level)))
    expect(level >= 49 and level <= 54, "level is the islands 1-3 stage's (" .. tostring(level) .. ")")
    shot("ksev_trainer")
    expect(ktrWinBattle(300), "won (" .. where() .. ")")
    expect(flag(ktrFlag(id)), "Garrett's beat flag is set")
end)
