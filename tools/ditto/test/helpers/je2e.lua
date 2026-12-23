-- Helpers for the end-to-end Johto playthrough (tests/je2e_*.lua). Names start with "je2e".
-- It works like the Kanto one (helpers/ke2e.lua, whose walking and scene helpers it uses):
-- each file ends with je2eSave(n) and the next starts with je2eLoad(n), so run the series in
-- order with `run.py je2e`. No story flag is set by hand after part 1's arrival state.

function je2eShot(name) shot("je2e_" .. name) end

function je2eSave(n)
    wait(30)
    expect(emu:saveStateFile(OUT .. "/je2e_" .. n .. ".ss", 31), "saved the end state of part " .. n)
end

function je2eLoad(n)
    ke2eActive = true
    local path = OUT .. "/je2e_" .. n .. ".ss"
    local f = io.open(path, "rb")
    if not f then error("no end state from part " .. n .. " (" .. path .. "); run the je2e files in order") end
    f:close()
    emu:loadStateFile(path, 31)
    wait(30)
    ktrSetBattleStyle()
    ke2eAdvance = je2eAdvance
end

-- A route trainer the walk is not about: every Johto trainer is marked beaten except the
-- story ones below (leaders, SILVER, Rockets, SAGE LI, the Kimono Girls, EUSINE).
je2eFought = {"TRAINER_JOHTO_FALKNER1", "TRAINER_JOHTO_WHITNEY1", "TRAINER_JOHTO_BUGSY1",
              "TRAINER_JOHTO_MORTY1", "TRAINER_JOHTO_PRYCE1", "TRAINER_JOHTO_JASMINE1",
              "TRAINER_JOHTO_CHUCK1", "TRAINER_JOHTO_CLAIR1", "TRAINER_JOHTO_RIVAL1_1_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_1_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_1_TOTODILE", "TRAINER_JOHTO_RIVAL1_2_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_2_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_2_TOTODILE", "TRAINER_JOHTO_RIVAL1_3_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_3_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_3_TOTODILE", "TRAINER_JOHTO_RIVAL1_4_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_4_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_4_TOTODILE", "TRAINER_JOHTO_GRUNTM_1",
              "TRAINER_JOHTO_GRUNTM_2", "TRAINER_JOHTO_GRUNTM_3", "TRAINER_JOHTO_GRUNTM_4",
              "TRAINER_JOHTO_GRUNTM_5", "TRAINER_JOHTO_GRUNTM_6", "TRAINER_JOHTO_GRUNTM_7",
              "TRAINER_JOHTO_GRUNTM_8", "TRAINER_JOHTO_GRUNTM_9", "TRAINER_JOHTO_GRUNTM_10",
              "TRAINER_JOHTO_GRUNTM_11", "TRAINER_JOHTO_GRUNTM_13", "TRAINER_JOHTO_GRUNTM_14",
              "TRAINER_JOHTO_GRUNTM_15", "TRAINER_JOHTO_GRUNTM_16", "TRAINER_JOHTO_GRUNTM_17",
              "TRAINER_JOHTO_GRUNTM_18", "TRAINER_JOHTO_GRUNTM_19", "TRAINER_JOHTO_GRUNTM_20",
              "TRAINER_JOHTO_GRUNTM_21", "TRAINER_JOHTO_GRUNTM_24", "TRAINER_JOHTO_GRUNTM_25",
              "TRAINER_JOHTO_GRUNTM_28", "TRAINER_JOHTO_GRUNTM_29", "TRAINER_JOHTO_EXECUTIVEM_1",
              "TRAINER_JOHTO_EXECUTIVEM_2", "TRAINER_JOHTO_EXECUTIVEM_3", "TRAINER_JOHTO_EXECUTIVEM_4",
              "TRAINER_JOHTO_EXECUTIVEF_1", "TRAINER_JOHTO_EXECUTIVEF_2", "TRAINER_JOHTO_SAGE_LI",
              "TRAINER_JOHTO_KIMONO_GIRL_NAOKO", "TRAINER_JOHTO_KIMONO_GIRL_SAYO", "TRAINER_JOHTO_KIMONO_GIRL_ZUKI",
              "TRAINER_JOHTO_KIMONO_GIRL_KUNI", "TRAINER_JOHTO_KIMONO_GIRL_MIKI", "TRAINER_JOHTO_GRUNTF_1",
              "TRAINER_JOHTO_GRUNTF_2", "TRAINER_JOHTO_GRUNTF_3", "TRAINER_JOHTO_GRUNTF_4",
              "TRAINER_JOHTO_GRUNTF_5", "TRAINER_JOHTO_MYSTICALMAN_EUSINE"}

-- The state a player brings through the League gate: as jbStart (Hoenn badges 1-5, Kanto
-- badges 1-7, the HMs, every Kanto trainer beaten), with the clock pinned to a Tuesday noon.
-- SHORTCUT: the strong party's move sets are chosen so every story battle can be won with the
-- lead's first move (ICE BEAM: nothing is immune to it).
function je2eArrive()
    ke2eActive = true
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_ICE_BEAM, C.MOVE_CUT, C.MOVE_FLASH, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_MEW, 100, C.MOVE_SURF, C.MOVE_STRENGTH, C.MOVE_WATERFALL, C.MOVE_ROCK_SMASH)
    ktrSetBattleStyle()
    repel()
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    kantobadges(7)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04)
    giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07)
    kjtBeatAll()
    keBeatKantoTrainers()
    for _, name in ipairs(je2eFought) do clearflag(ktrFlag(kjtId(name))) end
    kclkSet(2, 12)
end

-- Walks to a map (and tile) with the Kanto router, playing out whatever interrupts, and
-- fails the run at once if it cannot: everything after would only fail the same way.
function je2eTo(target, x, y, what)
    ke2eSurf = surfing() -- a walk that starts on the water has to route over water
    local ok = ke2eTo(target, x, y)
    -- a wandering walker can stand in the one way through; wait and try again
    for _ = 1, 2 do
        if ok and ke2eHere() == target then break end
        wait(120)
        ke2eSurf = surfing()
        ok = ke2eTo(target, x, y)
    end
    if not expect(ok and ke2eHere() == target, what or ("walked to " .. target)) then
        je2eShot("lost")
        for i = math.max(1, #ke2eLog - 12), #ke2eLog do log("  " .. ke2eLog[i]) end
        error("cannot go on; " .. where())
    end
end

-- Talks to the object at (nx, ny) of a map whose parts are joined only through other maps: walks
-- (leaving the map if need be) to a tile beside it first.
function je2eVisit(mapName, nx, ny)
    for _, a in ipairs({{0, 1, KEY.UP}, {-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}, {0, -1, KEY.DOWN}}) do
        local ok, here = pcall(ke2eTo, mapName, nx + a[1], ny + a[2])
        if ok and here and ke2eHere() == mapName then
            face(a[3]); interact()
            if not ke2eControl() then return true end
        end
    end
    return false
end

-- Talks to the object at (nx, ny), screenshots the first box, reads to the end.
function je2eTalk(nx, ny, name, what)
    local ok = ke2eTalk(nx, ny)
    expect(ok, what .. " opened a message (" .. where() .. ")")
    if ok then wait(40); if name then je2eShot(name) end; ke2eRead() end
    return ok
end

-- Waits for a scene to have control, screenshots it, plays it out. Returns battles fought.
function je2eScene(name, what)
    local before = ke2eBattles or 0
    wait(30)
    expect(not ke2eControl(), what .. " took over (" .. where() .. ")")
    if name then je2eShot(name) end
    ke2eAdvance()
    return (ke2eBattles or 0) - before
end

-- Plays a scene until its battle is on screen, screenshots it, then finishes the scene.
function je2eBattle(name, what, psychic)
    ke2eHeal() -- SHORTCUT: the party walks into every leader's battle healthy
    for _ = 1, 200 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(16)
    end
    if not expect(ktrInBattle(), what .. ": the battle began") then error("no battle; " .. where()) end
    wait(300)
    local sp, lv = ktrEnemy(1)
    log(what .. ": enemy species " .. tostring(sp) .. " lv " .. tostring(lv))
    je2eShot(name)
    if psychic then
        -- the lead's first move is resisted: choose the fourth once, the cursor stays there
        for _ = 1, 60 do hold(KEY.B, 4); wait(16) end
        hold(KEY.A, 4); wait(40); hold(KEY.RIGHT, 4); wait(16); hold(KEY.DOWN, 4); wait(16); hold(KEY.A, 4); wait(60)
    end
    ke2eAdvance()
    return sp, lv
end

-- ke2eAdvance, except that a fainted lead is answered: a long fight can faint it (a few leaders
-- and the Rocket base's exploding Pokemon), and the party screen that follows gets the second
-- Pokemon, MEW. je2eLoad puts it in ke2eAdvance's place, so every walk and scene uses it.
-- (SHORTCUT, as in the Kanto playthrough: ke2eHeal refills HP and PP before a scene or a walk.)
function je2eAdvance(limit)
    if not ktrInBattle() then ke2eHeal() end
    local menu = sym("CB2_UpdatePartyMenu") & ~1
    local n, inb = 0, false
    while true do
        if ke2eControl() then
            wait(60)
            if ke2eControl() then break end
        end
        if ktrInBattle() and not inb then inb = true; ke2eBattles = (ke2eBattles or 0) + 1 end
        if (emu:read32(SYM.gMain + 4) & ~1) == menu then
            log("the lead fainted, sending out the next Pokemon")
            wait(30); hold(KEY.DOWN, 4); wait(20); hold(KEY.A, 4); wait(30); hold(KEY.A, 4); wait(60)
        else
            -- SHORTCUT: the authored leader teams hit back, so the lead keeps its HP and PP
            if ktrInBattle() then
                local mon = sym("gBattleMons")
                if emu:read16(mon + 0x28) > 0 then
                    emu:write16(mon + 0x28, emu:read16(mon + 0x2C))
                    for m = 0, 3 do emu:write8(mon + 0x24 + m, 10) end
                end
            end
            hold(KEY.A, 4); wait(16)
        end
        n = n + 1
        if n > (limit or 3000) then shot("je2e_stuck_scene"); error("scene never ended; " .. where()) end
    end
    wait(20)
    return n
end

-- Steps off the current tile and back, and expects no scene: for "it does not replay".
function je2eQuiet(what)
    wait(40)
    expect(ke2eControl(), what .. " (" .. where() .. ")")
end

function je2ePartyHas(species)
    for i = 1, ka1PartyCount() do
        if ja1Mon(i) == species then return true end
    end
    return false
end

-- Walks to (tx, ty) across ice (the router knows nothing of sliding): a search over the tiles the
-- player can come to rest on, each move one direction press and whatever slide follows.
function je2eSlide(tx, ty, rocks)
    rocks = rocks or {} -- {["x,y"] = true}: boulders that stop a slide but are not on screen yet
    local w, h = emu:read32(SYM.gBackupMapLayout) - 15, emu:read32(SYM.gBackupMapLayout + 4) - 14
    local grid, stride = emu:read32(SYM.gBackupMapLayout + 8), w + 15
    local function open(x, y)
        if x < 0 or y < 0 or x >= w or y >= h or keObjectAt(x, y) or rocks[x .. "," .. y] then return false end
        return (emu:read16(grid + 2 * ((y + 7) * stride + x + 7)) >> 10) & 3 == 0
    end
    -- the last two: the one-sided wall (MB_IMPASSABLE_*) that stops leaving a tile that way, and the one
    -- that stops coming in
    local dirs = {{0, -1, KEY.UP, 50, 51}, {0, 1, KEY.DOWN, 51, 50}, {-1, 0, KEY.LEFT, 49, 48}, {1, 0, KEY.RIGHT, 48, 49}}
    local function can(x, y, d)
        return open(x + d[1], y + d[2]) and kbBehavior(x, y) ~= d[4] and kbBehavior(x + d[1], y + d[2]) ~= d[5]
    end
    -- plan again after every move: people only show up once they are near the screen
    for _ = 1, 200 do
    local sx, sy = pos()
    if sx == tx and sy == ty then return true end
    local prev, queue, head = {[sx .. "," .. sy] = false}, {{sx, sy}}, 1
    while queue[head] do
        local x, y = queue[head][1], queue[head][2]; head = head + 1
        if x == tx and y == ty then break end
        for _, d in ipairs(dirs) do
            local nx, ny = x + d[1], y + d[2]
            if can(x, y, d) then
                while kbBehavior(nx, ny) == 32 and can(nx, ny, d) do nx, ny = nx + d[1], ny + d[2] end
                local k = nx .. "," .. ny
                if prev[k] == nil then prev[k] = {x, y, d[3]}; queue[#queue + 1] = {nx, ny} end
            end
        end
    end
    local path, k = {}, tx .. "," .. ty
    if prev[k] == nil then return false end
    while prev[k] do table.insert(path, 1, prev[k][3]); k = prev[k][1] .. "," .. prev[k][2] end
    do
        local key = path[1]
        step(key)
        local lx, ly = pos()
        local still = 0
        for _ = 1, 120 do
            wait(16)
            local x, y = pos()
            still = (x == lx and y == ly) and still + 1 or 0
            if still >= 4 then break end
            lx, ly = x, y
        end
    end
    end
    local x, y = pos()
    return x == tx and y == ty
end
