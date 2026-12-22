-- Hail and sandstorm as in Emerald Legacy: Ice types take less physical damage in hail and
-- Blizzard cannot miss; Rock types take less special damage in a sandstorm.
MAX_FRAMES = 60 * 60 * 30

local HAIL, SAND = 0x80, 0x10

test(function()
    newgame()

    -- Damage of the first hit with a fixed seed, under `weather` (nil: none).
    local function hit(defender, move, weather, seed)
        kbaiStart({{species = defender, level = 100, moves = {C.MOVE_SPLASH}}},
            {{species = C.SPECIES_MEW, level = 100, moves = {move}}}, seed)
        kbaiMenu()
        if weather then kbaiSetWeather(weather) end
        local before = kbaiMon(1, "hp")
        kbaiTurn(1, seed)
        kbaiMenu()
        log(string.format("hit seed %d weather %s: %d", seed, tostring(weather), before - kbaiMon(1, "hp")))
        -- the sandstorm and hail chip damage does not touch Rock or Ice types
        local dealt = before - kbaiMon(1, "hp")
        kbaiEnd()
        return dealt
    end

    local function check(tag, defender, move, weather, lo, hi)
        local clear, rough = 0, 0
        for seed = 31, 33 do
            clear = clear + hit(defender, move, nil, seed)
            rough = rough + hit(defender, move, weather, seed)
        end
        local pct = math.floor(100 * rough / math.max(1, clear))
        expect(clear > 0 and pct >= lo and pct <= hi,
            string.format("%s: %d%% of the clear-weather damage (%d vs %d)", tag, pct, rough, clear))
    end

    check("physical hit on an Ice type in hail", C.SPECIES_GLALIE, C.MOVE_STRENGTH, HAIL, 55, 80)
    check("special hit on an Ice type in hail", C.SPECIES_GLALIE, C.MOVE_PSYCHIC, HAIL, 85, 115)
    check("special hit on a Rock type in a sandstorm", C.SPECIES_GOLEM, C.MOVE_PSYCHIC, SAND, 55, 80)
    check("physical hit on a Rock type in a sandstorm", C.SPECIES_GOLEM, C.MOVE_STRENGTH, SAND, 85, 115)

    local missed = 0
    for seed = 35, 36 do
        kbaiStart({{species = C.SPECIES_WAILORD, level = 100, moves = {C.MOVE_SPLASH}}},
            {{species = C.SPECIES_ARTICUNO, level = 30, moves = {C.MOVE_BLIZZARD}}}, seed)
        for t = 1, 5 do
            kbaiMenu()
            kbaiSetWeather(HAIL)
            local before = kbaiMon(1, "hp")
            kbaiTurn(1)
            kbaiMenu()
            if kbaiMon(1, "hp") >= before then missed = missed + 1 end
        end
        shot("kbai_hail")
        kbaiEnd()
    end
    expect(missed == 0, "Blizzard never misses in hail (" .. missed .. " misses in 10)")
end)
