-- Helpers for the Kanto return (tests/kret_*.lua): Viridian Gym, Route 22/23, Victory Road,
-- the Indigo League, Articuno and Cerulean Cave. Names start with "kret".

-- A new game on the return visit: a level 100 MEWTWO (Psychic first), a level 100 RAYQUAZA and
-- a level 100 SALAMENCE behind it, Hoenn badges 1-5, Kanto badges 1-`kbadges` (default 7), all
-- eight Johto badges, HM04 Strength and HM10 Rock Climb, battle style SET.
function kretStart(kbadges, noJohto8)
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_SURF, C.MOVE_ROCK_CLIMB, C.MOVE_STRENGTH)
    givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_EARTHQUAKE, C.MOVE_DRAGON_CLAW)
    givemon(C.SPECIES_SALAMENCE, 100, C.MOVE_DRAGON_CLAW, C.MOVE_FLAMETHROWER)
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_POKEDEX_GET)
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET,
            C.FLAG_BADGE_JOHTO_1_GET, C.FLAG_BADGE_JOHTO_2_GET, C.FLAG_BADGE_JOHTO_3_GET, C.FLAG_BADGE_JOHTO_4_GET,
            C.FLAG_BADGE_JOHTO_5_GET, C.FLAG_BADGE_JOHTO_6_GET, C.FLAG_BADGE_JOHTO_7_GET}) do setflag(f) end
    if not noJohto8 then setflag(C.FLAG_BADGE_JOHTO_8_GET) end
    kantobadges(kbadges or 7)
    giveitem(C.ITEM_HM04)
    giveitem(C.ITEM_HM10)
    setvar(C.VAR_KANTO_STARTER, C.KANTO_STARTER_BULBASAUR)
    ktrSetBattleStyle()
    repel()
end

-- Presses A through text until a battle starts, then wins it with the lead's first move and
-- clears everything after it. Returns true if a battle happened.
function kretFight(name)
    local began = false
    for _ = 1, 400 do
        if ktrInBattle() then began = true; break end
        hold(KEY.A, 4); wait(16)
    end
    if began then
        wait(300)
        if name then shot(name) end
        kretWin()
    end
    return began
end

-- Wins the battle with the lead's first move, keeping its PP and HP up (the lead is a test aid:
-- a level 100 MEWTWO would otherwise run out of PSYCHIC against a long team).
function kretWin()
    local mon = sym("gBattleMons") -- struct BattlePokemon: pp 0x24, hp 0x28, maxHP 0x2C
    for _ = 1, 2500 do
        if not ktrInBattle() and hascontrol() then return true end
        if ktrInBattle() then
            emu:write8(mon + 0x24, 10)
            if emu:read16(mon + 0x28) > 0 then emu:write16(mon + 0x28, emu:read16(mon + 0x2C)) end
        end
        hold(KEY.A, 4); wait(16)
        if not ktrInBattle() then
            for _ = 1, 3 do hold(KEY.A, 4); wait(16) end
            if hascontrol() then return true end
        end
    end
    return false
end

-- Presses A until control returns.
function kretAdvance(limit)
    for _ = 1, (limit or 400) do
        if hascontrol() then return true end
        hold(KEY.A, 4); wait(16)
    end
    return false
end

local KRET_KEYS = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}

-- Plays a sokoban key string with Strength on: each key either walks one tile or pushes the
-- boulder ahead one tile (the player stays put). The key is held until something moves.
function kretPush(keys)
    for i = 1, #keys do
        local dir = KRET_KEYS[keys:sub(i, i)]
        local x0, y0 = pos()
        local dx, dy = 0, 0
        if dir == KEY.UP then dy = -1 elseif dir == KEY.DOWN then dy = 1 elseif dir == KEY.LEFT then dx = -1 else dx = 1 end
        local ahead = objat(x0 + dx, y0 + dy) ~= nil
        if ahead then
            emu:setKeys(dir)
            for _ = 1, 40 do wait(1); if objat(x0 + dx, y0 + dy) == nil then break end end
            emu:setKeys(0); wait(50)
            if objat(x0 + dx, y0 + dy) ~= nil then log("push failed at key " .. i .. " " .. where()); return false end
        else
            if not step(dir) then log("step failed at key " .. i .. " " .. where()); return false end
        end
    end
    return true
end

-- The boulder graphics id at a tile.
function kretBoulder(x, y) return objat(x, y) == kseaBoulderGfx() end
