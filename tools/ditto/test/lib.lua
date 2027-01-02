-- Project Ditto test library for mgba-headless. Loaded before each test by run.py,
-- which also defines the tables SYM (addresses), C (constants) and OUT (output folder).
-- A test file calls test(function() ... end); the body runs as a coroutine, one
-- resume per emulated frame, so it can simply call wait(), walk(), press() and so on.

local MAGIC = 0xD1770E57
local MB = SYM.gDittoTest
local CMD = {SET_FLAG=1, CLEAR_FLAG=2, SET_VAR=3, GIVE_ITEM=4, GIVE_MON=5, WARP=6, CLEAR_PARTY=7, GET_FLAG=8, GET_VAR=9, NEW_GAME=0xFF}
KEY = {A=1, B=2, SELECT=4, START=8, RIGHT=16, LEFT=32, UP=64, DOWN=128, R=256, L=512}
local failures = 0

function log(s) console:log("[ditto] " .. s) end
function wait(n) for _ = 1, (n or 1) do coroutine.yield() end end

function expect(cond, what)
    if cond then log("PASS " .. what) else failures = failures + 1; log("FAIL " .. what) end
    return cond
end

function shot(name) emu:screenshot(OUT .. "/" .. name .. ".png") end

-- Where the player is: x, y, map id (group << 8 | num, as the MAP_ constants are not; see map()).
function pos()
    local sb = emu:read32(SYM.gSaveBlock1Ptr)
    local x, y = emu:read16(sb), emu:read16(sb + 2)
    if x >= 0x8000 then x = x - 0x10000 end
    if y >= 0x8000 then y = y - 0x10000 end
    return x, y
end

-- The current map as a MAP_ constant value (num | group << 8).
function map()
    local sb = emu:read32(SYM.gSaveBlock1Ptr)
    return emu:read8(sb + 5) | (emu:read8(sb + 4) << 8)
end

function at(mapConst, x, y)
    local px, py = pos()
    return map() == mapConst and (x == nil or px == x) and (y == nil or py == y)
end

function where()
    local x, y = pos()
    return string.format("map %d.%d at (%d,%d)", map() >> 8, map() & 0xFF, x, y)
end

-- Runs one mailbox command and waits for the game to take it (it waits for player control).
function cmd(c, ...)
    local args = {...}
    for i = 1, 6 do emu:write16(MB + 8 + (i - 1) * 2, args[i] or 0) end
    emu:write32(MB, MAGIC)
    emu:write16(MB + 4, c)
    local n = 0
    while emu:read16(MB + 4) ~= 0 do
        wait(1); n = n + 1
        if n > 1800 then error("mailbox command " .. c .. " was never taken; " .. where()) end
    end
end

function setflag(f) cmd(CMD.SET_FLAG, f) end
function clearflag(f) cmd(CMD.CLEAR_FLAG, f) end
function setvar(v, x) cmd(CMD.SET_VAR, v, x) end
function giveitem(i, n) cmd(CMD.GIVE_ITEM, i, n or 1) end
function givemon(species, level, m1, m2, m3, m4) cmd(CMD.GIVE_MON, species, level, m1 or 0, m2 or 0, m3 or 0, m4 or 0) end
function flag(f) cmd(CMD.GET_FLAG, f); return emu:read16(MB + 10) ~= 0 end
function var(v) cmd(CMD.GET_VAR, v); return emu:read16(MB + 10) end

-- Skips the intro: a new game, standing in Littleroot Town at (10,12), named TEST, no Pokemon.
function newgame()
    local n = 0
    while true do
        if emu:read32(MB) ~= MAGIC then
            emu:write32(MB, MAGIC); emu:write16(MB + 4, CMD.NEW_GAME)
        elseif emu:read16(MB + 4) == 0 then
            break
        end
        wait(1); n = n + 1
        if n > 1200 then error("the game never started") end
    end
    wait(120)
    -- The game starts on FAST text; tests are timed for MID.
    local options = emu:read32(SYM.gSaveBlock2Ptr) + 0x14
    emu:write16(options, (emu:read16(options) & ~7) | 1)
end

-- Warps to a tile and waits for the map to finish fading in.
function warp(mapConst, x, y)
    cmd(CMD.WARP, mapConst >> 8, mapConst & 0xFF, x, y)
    local n = 0
    while not at(mapConst) do
        wait(1); n = n + 1
        if n > 600 then error("warp never arrived; " .. where()) end
    end
    wait(100)
end

function hold(keys, frames) emu:setKeys(keys); wait(frames); emu:setKeys(0); wait(2) end
function press(key, times, gap)
    for _ = 1, (times or 1) do hold(key, 4); wait(gap or 20) end
end

-- Advances any open text with B until the player has control again. Returns the number
-- of B presses it took (0 if nothing was open). B never starts a new conversation.
function dismiss(limit)
    local presses = 0
    while true do
        for i = 1, 6 do emu:write16(MB + 8 + (i - 1) * 2, 0) end
        emu:write32(MB, MAGIC)
        emu:write16(MB + 4, CMD.GET_FLAG)
        local taken = false
        for _ = 1, 20 do
            wait(1)
            if emu:read16(MB + 4) == 0 then taken = true; break end
        end
        if taken then return presses end
        emu:write16(MB + 4, 0)
        hold(KEY.B, 4); wait(12)
        presses = presses + 1
        if presses > (limit or 80) then error("text never closed; " .. where()) end
    end
end

-- Presses A on whatever is in front and waits for the first text to appear.
function interact() hold(KEY.A, 4); wait(90) end

-- Tries to take one step. Returns true if the player's tile changed (a ledge hop or a
-- map change counts). The first frames may only turn the player, so it holds for a while.
function step(dir)
    local x0, y0 = pos(); local m0 = map()
    emu:setKeys(dir)
    for _ = 1, 40 do
        wait(1)
        local x, y = pos()
        if x ~= x0 or y ~= y0 or map() ~= m0 then
            emu:setKeys(0); wait(18); return true
        end
    end
    emu:setKeys(0); wait(4)
    return false
end

-- Walks up to n steps; returns how many succeeded.
function walk(dir, n)
    local done = 0
    for _ = 1, n do
        if step(dir) then done = done + 1 else break end
    end
    return done
end

function surfing() return emu:read8(SYM.gPlayerAvatar) & 8 ~= 0 end

-- Walks (or surfs, if already surfing) to a tile on the current map, planning a path over
-- the live map grid: collision bits, and water (elevation 1) only while surfing. It knows
-- nothing about NPCs, ledges or one-way tiles; when a step fails it marks that tile
-- blocked and plans again. Returns true on arrival. The map must not change on the way.
function go(tx, ty, opts)
    opts = opts or {}
    local blocked = {}
    for k, v in pairs(opts.blocked or {}) do blocked[k] = v end -- tiles to route around (opts.blocked)
    local w = emu:read32(SYM.gBackupMapLayout)
    local h = emu:read32(SYM.gBackupMapLayout + 4)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    local startMap = map()
    local function ok(x, y, water)
        local vx, vy = x + 7, y + 7
        if vx < 0 or vy < 0 or vx >= w or vy >= h then return false end
        if blocked[x .. "," .. y] then return false end
        local v = emu:read16(grid + 2 * (vy * w + vx))
        if (v >> 10) & 3 ~= 0 then return false end
        local elev = v >> 12
        if water then return elev == 1 end
        return elev ~= 1
    end
    local dirs = {{0, -1, KEY.UP}, {0, 1, KEY.DOWN}, {-1, 0, KEY.LEFT}, {1, 0, KEY.RIGHT}}
    for _ = 1, (opts.replans or 30) do
        local sx, sy = pos()
        if sx == tx and sy == ty then return true end
        local water = surfing()
        local prev, queue, head = {[sx .. "," .. sy] = false}, {{sx, sy}}, 1
        local found = false
        while queue[head] do
            local x, y = queue[head][1], queue[head][2]; head = head + 1
            if x == tx and y == ty then found = true; break end
            for _, d in ipairs(dirs) do
                local nx, ny = x + d[1], y + d[2]
                local k = nx .. "," .. ny
                if prev[k] == nil and (ok(nx, ny, water) or (nx == tx and ny == ty)) then
                    prev[k] = {x, y, d[3]}; queue[#queue + 1] = {nx, ny}
                end
            end
        end
        if not found then return false end
        local path, k = {}, tx .. "," .. ty
        while prev[k] do table.insert(path, 1, prev[k][3]); k = prev[k][1] .. "," .. prev[k][2] end
        local x, y = sx, sy
        for _, key in ipairs(path) do
            for _, d in ipairs(dirs) do if d[3] == key then x, y = x + d[1], y + d[2] end end
            if not step(key) then blocked[x .. "," .. y] = true; break end
            if map() ~= startMap then return false end
            local px, py = pos()
            if px ~= x or py ~= y then break end -- a ledge or forced move; plan again from here
        end
    end
    local px, py = pos()
    return px == tx and py == ty
end

-- Turns to face a direction without moving (a short tap). If the player already faces
-- that way the tap may take a step, so only call it after a warp or a known turn.
function face(dir) hold(dir, 2); wait(10) end

-- Prints the scripted steps that ended in a wall, on water or on somebody (src/event_object_movement.c).
function badsteps()
    if not SYM.gDittoBadStepCount then return end -- the player's build has no detector
    local n = emu:read16(SYM.gDittoBadStepCount)
    local kinds = {"in a wall", "onto water", "onto somebody"}
    for i = 0, math.min(n, 32) - 1 do
        local a = SYM.gDittoBadSteps + i * 8
        local id = emu:read8(a + 1)
        log(string.format("BADSTEP map %d.%d: %s steps %s at (%d,%d)", emu:read8(a + 2), emu:read8(a + 3),
            id == 255 and "the player" or "object " .. id, kinds[emu:read8(a)] or "?", emu:read16(a + 4), emu:read16(a + 6)))
    end
end

function test(body)
    local co = coroutine.create(body)
    local frames = 0
    callbacks:add("frame", function()
        frames = frames + 1
        if coroutine.status(co) ~= "dead" then
            local ok, err = coroutine.resume(co)
            if not ok then failures = failures + 1; log("FAIL error: " .. tostring(err)) end
        end
        if coroutine.status(co) == "dead" or frames > (MAX_FRAMES or 60 * 60 * 10) then
            if frames > (MAX_FRAMES or 60 * 60 * 10) then failures = failures + 1; log("FAIL timed out; " .. where()) shot("timeout") end
            badsteps()
            log("DONE failures=" .. failures)
            os.exit(failures == 0 and 0 or 1)
        end
    end)
end
