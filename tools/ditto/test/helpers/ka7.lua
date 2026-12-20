-- Helpers for area 7 (tests/ka7_*.lua: the southern sea, Seafoam, Cinnabar, Power Plant).
-- Every helper file is loaded into every test, so every name here starts with "ka7".

-- A new game: level 100 lead that wins every battle with its first move and knows Surf, Cut
-- and Strength, the Pokedex, five Hoenn badges, Kanto badges 1-`kbadges`.
function ka7Start(kbadges)
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH)
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_POKEDEX_GET)
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    for i = 1, (kbadges or 0) do setflag(C["FLAG_BADGE_KANTO_" .. i .. "_GET"]) end
    ktrSetBattleStyle()
    repel()
end

-- How many of an item the player has, over every bag pocket (quantities are XORed with the
-- save's encryption key).
function ka7Count(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for _, p in ipairs({{0x560, 30}, {0x5D8, 30}, {0x650, 16}, {0x690, 64}, {0x790, 46}}) do
        for i = 0, p[2] - 1 do
            local a = sb1 + p[1] + i * 4
            if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
        end
    end
    return n
end
