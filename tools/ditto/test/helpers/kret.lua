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
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04) -- a field move needs its HM in the bag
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
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr) -- battle scene off and fast text, to keep tests short
    emu:write8(sb2 + 0x15, emu:read8(sb2 + 0x15) | 4)
    emu:write8(sb2 + 0x14, (emu:read8(sb2 + 0x14) & 0xF8) | 2)
    repel()
end

-- Presses A through text until a battle starts, then wins it with the lead's first move and
-- clears everything after it. Returns true if a battle happened.
function kretFight(name, stop)
    local began = false
    for _ = 1, 400 do
        if ktrInBattle() then began = true; break end
        hold(KEY.A, 4); wait(16)
    end
    if began then
        wait(300)
        if name then shot(name) end
        kretWin(stop)
    end
    return began
end

-- Wins the battle with the lead's first move, keeping its PP and HP up (the lead is a test aid:
-- a level 100 MEWTWO would otherwise run out of PSYCHIC against a long team). Its defences are
-- raised and confusion cleared, and if it faints all the same the next party member is sent in.
function kretWin(stop)
    local mon = sym("gBattleMons") -- struct BattlePokemon: pp 0x24, hp 0x28, maxHP 0x2C, status2 0x50
    local fainted = 0
    for _ = 1, 2500 do
        if stop and stop() then return true end
        if not ktrInBattle() and hascontrol() then return true end
        if ktrInBattle() then
            emu:write8(mon + 0x24, 10)
            if emu:read16(mon + 0x28) > 0 then
                fainted = 0
                emu:write16(mon + 0x28, emu:read16(mon + 0x2C))
                emu:write16(mon + 0x04, 999)
                emu:write16(mon + 0x0A, 999)
                emu:write32(mon + 0x50, emu:read32(mon + 0x50) & ~7)
            else
                fainted = fainted + 1
                if fainted % 15 == 0 then hold(KEY.DOWN, 4); wait(16) end -- "Choose a POKeMON."
            end
        end
        -- A in battle; outside it B, which advances text but never talks to the beaten trainer again
        hold(ktrInBattle() and KEY.A or KEY.B, 4); wait(16)
        if not stop and not ktrInBattle() then
            for _ = 1, 3 do hold(KEY.B, 4); wait(16) end
            if hascontrol() then return true end
        end
    end
    return false
end

-- One Elite Four room: entered (the way back shut, the far door shut), the member fought from the
-- tile (tx, ty), and out through the door at (doorx, doory) to nextMap.
function kretLeagueFight(mapName, mapConst, tx, ty, doorx, doory, nextMap, name)
    expect(at(mapConst), name .. ": in the room (" .. where() .. ")")
    kretAdvance(100)
    shot("kret_league_" .. name .. "_entered")
    walk(KEY.DOWN, 6)
    local _, y = pos()
    expect(at(mapConst) and y <= 10, name .. ": no way back, the entry is shut (" .. where() .. ")")
    expect(not (go(doorx, doory, {replans = 2}) and at(nextMap)), name .. ": the far door is shut before the win")
    expect(go(tx, ty), name .. ": walked up (" .. where() .. ")")
    face(KEY.UP)
    hold(KEY.A, 4); wait(100)
    shot("kret_league_" .. name .. "_intro")
    expect(kretFight("kret_league_" .. name .. "_battle"), name .. " battles")
    kretAdvance(200)
    shot("kret_league_" .. name .. "_after")
    go(doorx, doory + 1)
    expect(pushwarp(KEY.UP, 200) and at(nextMap), name .. ": door opened, through (" .. where() .. ")")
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

-- Runs from a wild battle: the action menu's RUN is down-right. True once back on the field.
function kretRun()
    for _ = 1, 200 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(16)
    end
    if not ktrInBattle() then return false end
    wait(600)
    for _ = 1, 30 do
        if not ktrInBattle() then break end
        hold(KEY.B, 4); wait(20); hold(KEY.DOWN, 4); wait(10); hold(KEY.RIGHT, 4); wait(10); hold(KEY.A, 4); wait(90)
    end
    return kretAdvance(100)
end
