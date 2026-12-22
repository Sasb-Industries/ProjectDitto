-- The Hall of Fame in its new sectors (30 and 31): the real ceremony writes it, a later save
-- leaves it alone, and after a reset the PC shows it.
local function sectorSig(s) return kboxFooter(s).sig end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_PIKACHU, 50); givemon(C.SPECIES_SNORLAX, 50)
    kboxSlot(16, 29)
    warp(C.MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16)
    for i = 1, 60 do
        hold(KEY.A, 4); wait(150)
        if i % 4 == 0 then shot("kbox_hof_1_" .. string.format("%02d", i // 4)) end
        if i == 30 then break end   -- never look at the flash while the game writes it (the bank switch would misplace a write)
    end
    wait(600); shot("kbox_hof_2_after")
    expect(sectorSig(30) == 0x08012025 and sectorSig(31) == 0x08012025, "sectors 30 and 31 hold the Hall of Fame")
    local hof = kboxFlashRead(30, 0, 0xF80)
    expect(kboxCounter(0) or kboxCounter(1), "a save copy was written with it")
    kboxReload("kbox_hof_3_menu")
    expect(flag(C.FLAG_SYS_GAME_CLEAR), "the game-clear flag survived")
    shot("kbox_hof_4_continued")
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 10, 2)
    face(KEY.UP)
    local function tap(k, w) hold(k, 4); wait(w or 150) end
    kboxSave("kbox_hof_5_save")
    expect(kboxFlashRead(30, 0, 0xF80) == hof, "an ordinary save leaves the Hall of Fame alone")
    face(KEY.UP)
    tap(KEY.A); tap(KEY.A)
    press(KEY.DOWN, 2, 30)
    shot("kbox_hof_6_pcmenu")
    tap(KEY.A, 400)
    shot("kbox_hof_7_records")
    tap(KEY.A, 400); shot("kbox_hof_8_next")
end)
