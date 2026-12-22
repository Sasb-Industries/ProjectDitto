-- Helpers for the mythical-route tests (tests/kmyt_*.lua: the second Lati and Deoxys).
-- Names start with "kmyt". They lean on hoenn.lua (sym, repel), kitm.lua, ja9.lua and
-- kanto_events.lua.

function kmytRoamer()
    -- offsetof(SaveBlock1, roamer), read from ClearRoamerData's literal pool
    local p = emu:read32(SYM.gSaveBlock1Ptr) + emu:read32((sym("ClearRoamerData") & ~1) + 0x24)
    return { species = emu:read16(p + 8), hp = emu:read16(p + 10), level = emu:read8(p + 12),
             status = emu:read8(p + 13), active = emu:read8(p + 19) ~= 0 }
end

-- Starts the Lati roaming as the TV scene does (0: LATIAS, 1: LATIOS).
function kmytInitRoamer(colour)
    setvar(0x8004, colour)
    setvar(C.VAR_ROAMER_POKEMON, colour)
    local id = sym("SPECIAL_InitRoamer")
    krvRunScript({0x69, 0x25, id & 0xFF, id >> 8, 0x6B, 0x02})
    wait(30)
    setflag(C.FLAG_LATIOS_OR_LATIAS_ROAMING)
end

-- Puts the roamer on the player's current map (map group 0), as if it had wandered there.
function kmytSummonRoamer()
    emu:write8(sym("sRoamerLocation"), 0)
    emu:write8(sym("sRoamerLocation") + 1, map() & 0xFF)
end

-- Paces between two grass tiles of Route 101 until the roamer is met; runs from anything else.
function kmytPace()
    for i = 1, 300 do
        kmytSummonRoamer()
        step(i % 2 == 1 and KEY.RIGHT or KEY.LEFT)
        wait(10)
        if ktrInBattle() then
            SYM_BCF = sym("gBattlerControllerFuncs")
            if not kitmWaitBattleMenu() then return false end
            if emu:read16(sym("gBattleMons") + 0x58) == kmytRoamer().species then return true end
            if not (ja9Run() and kmytToField()) then return false end
        end
    end
    return false
end

-- Species, level of the wild opponent (gEnemyParty[0], through the battle mon copy).
function kmytFoe()
    local m = sym("gBattleMons") + 0x58
    return emu:read16(m), emu:read8(m + 0x2A), emu:read16(m + 0x28)
end

function kmytFoeHp(n) emu:write16(sym("gBattleMons") + 0x58 + 0x28, n) end

-- From the action menu: FIGHT, first move, then page the text until the battle is over.
function kmytFight()
    emu:write8(sym("gActionSelectionCursor"), 0)
    hold(KEY.A, 4); wait(60)
    hold(KEY.A, 4)
    for _ = 1, 100 do
        wait(30)
        if not ktrInBattle() then return true end
        hold(KEY.B, 4)
    end
    return false
end

function kmytToField()
    for _ = 1, 80 do
        if not ktrInBattle() and hascontrol() then return true end
        hold(KEY.B, 4); wait(30)
    end
    return false
end

function kmytPartyHas(species)
    local n = emu:read8(SYM.gPlayerPartyCount)
    for i = 0, n - 1 do
        if kitmMon(i).species == species then return true, i end
    end
    return false
end

-- Saves from the START menu (party only, no Pokedex: SAVE is the fourth entry), resets the
-- console and continues the saved game.
function kmytSaveAndReload()
    press(KEY.START, 1, 40)
    press(KEY.DOWN, 3, 12)
    press(KEY.A, 1, 90)
    press(KEY.A, 1, 90)      -- YES
    press(KEY.A, 1, 90)      -- overwrite, if asked
    for _ = 1, 30 do wait(40); if hascontrol() then break end; hold(KEY.B, 4) end
    wait(200)
    emu:reset()
    wait(300)
    for _ = 1, 60 do
        hold(KEY.A, 4); wait(60)
        local sb = emu:read32(SYM.gSaveBlock1Ptr)
        if sb ~= 0 and hascontrol() then break end
    end
    wait(120)
end

-- Sets the game up after the Hoenn league, with a lead that wins any fight.
function kmytReady(lead, move)
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_GAME_CLEAR)
    givemon(lead or C.SPECIES_RAYQUAZA, 100, move or C.MOVE_EXTREME_SPEED)
    ktrSetBattleStyle()
end

-- A caught roaming LATIOS: started, then marked no longer roaming.
function kmytCaughtRoamer()
    kmytInitRoamer(1)
    local p = emu:read32(SYM.gSaveBlock1Ptr) + emu:read32((sym("ClearRoamerData") & ~1) + 0x24)
    emu:write8(p + 19, 0)
end

-- Reads Route 115's lookout sign; with `yes`, accepts the flight if it is offered.
function kmytLookout(yes, tag)
    warp(C.MAP_ROUTE115, 8, 68)
    step(KEY.UP); face(KEY.UP); wait(10)
    interact(); wait(300)
    if tag then shot(tag) end
    local text = keMessage()
    if yes then
        hold(KEY.A, 4); wait(300)          -- the second page, then the YES/NO box
        if tag then shot(tag .. "_yes") end
        hold(KEY.A, 4)
        wait(400)
    else
        dismiss()
    end
    return text
end

-- On Southern Island: from the dock to the glade, then A on the stone until the battle is up.
function kmytToLati()
    expect(go(14, 6), "walked across the island (" .. where() .. ")")
    step(KEY.UP); wait(120)
    expect(map() == C.MAP_SOUTHERN_ISLAND_INTERIOR, "into the glade (" .. where() .. ")")
    expect(go(13, 12), "up to the stone (" .. where() .. ")")
    face(KEY.UP)
    hold(KEY.A, 4)
    for _ = 1, 80 do
        wait(20)
        if ktrInBattle() then break end
        hold(KEY.A, 4)
    end
    SYM_BCF = sym("gBattlerControllerFuncs")
    expect(ktrInBattle() and kitmWaitBattleMenu(), "a battle began")
end

-- Holds a direction until the player leaves the tile, then waits for any current to stop.
function kmytRide(key)
    local x0, y0 = pos(); local m0 = map()
    emu:setKeys(key)
    for _ = 1, 40 do
        wait(1)
        local x, y = pos()
        if x ~= x0 or y ~= y0 or map() ~= m0 then break end
    end
    emu:setKeys(0)
    local lx, ly, still = -999, -999, 0
    for _ = 1, 600 do
        wait(1)
        local x, y = pos()
        if x == lx and y == ly then still = still + 1 else lx, ly, still = x, y, 0 end
        if still > 24 then break end
    end
end

function kmytKeys(s)
    local k = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
    for c in s:gmatch(".") do step(k[c]) end
end

-- The shortest solution of the triangle puzzle from the dock's arrival tile: the walk before each
-- touch and the way to face for it (computed from the map and the puzzle's step limits).
KMYT_PUZZLE = {
    {"UUUUUUUUUU", "U"}, {"LLLL", "D"}, {"UUUURRRR", "U"}, {"DDDDRRRR", "D"}, {"UULLLLLL", "L"},
    {"RRRR", "R"}, {"DDLL", "D"}, {"DLLL", "L"}, {"RRRRRR", "R"}, {"LLL", "D"}, {"UUU", "U"},
}

-- Walks and touches the triangle `n` times (all 11 solve it).
function kmytPuzzle(n)
    local k = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
    for i = 1, n do
        local walkKeys, facing = KMYT_PUZZLE[i][1], KMYT_PUZZLE[i][2]
        kmytKeys(walkKeys)
        face(k[facing]); wait(10)
        hold(KEY.A, 4)
        if i < 11 then wait(60) end
    end
end

-- After the eleventh touch: waits out the rock's destruction and DEOXYS's approach.
function kmytToDeoxys()
    for _ = 1, 100 do
        wait(20)
        if ktrInBattle() then break end
    end
    SYM_BCF = sym("gBattlerControllerFuncs")
    expect(ktrInBattle() and kitmWaitBattleMenu(), "a battle began")
end

function kmytFateful(slot)
    krvRunScript({0x69, 0xCE, slot, 0, 0x6B, 0x02})
    wait(30)
    return emu:read16(sym("gSpecialVar_Result")) ~= 0
end

-- Stands on the dock's arrival tile of Birth Island, as the maze leaves the player.
function kmytBirth()
    warp(C.MAP_KANTO_BIRTH_ISLAND_EXTERIOR, 15, 23)
    wait(30)
end
