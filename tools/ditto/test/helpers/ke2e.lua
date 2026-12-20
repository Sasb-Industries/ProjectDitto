-- Helpers for the end-to-end first-visit playthrough (tests/ke2e_*.lua). Names start with
-- "ke2e" so they cannot clash with the other helper files.
--
-- The playthrough is split across several files because one emulator run is capped in time.
-- Each file ends with ke2eSave(n), which writes a save state beside the screenshots, and the
-- next file starts with ke2eLoad(n). A file run alone (without its predecessor) fails with a
-- clear message; run the whole series with `run.py ke2e`.

MAX_FRAMES = 60 * 60 * 40 -- lib.lua's cap is 10 minutes of game time; a long playthrough needs more

-- ---------------------------------------------------------------------------------------
-- Save states: the previous file's end state.
-- ---------------------------------------------------------------------------------------
function ke2eSave(n)
    wait(30)
    local ok = emu:saveStateFile(OUT .. "/ke2e_" .. n .. ".ss", 31)
    expect(ok, "saved the end state of part " .. n)
end

function ke2eLoad(n)
    local path = OUT .. "/ke2e_" .. n .. ".ss"
    local f = io.open(path, "rb")
    if not f then error("no end state from part " .. n .. " (" .. path .. "); run the ke2e files in order") end
    f:close()
    emu:loadStateFile(path, 31)
    wait(30)
    ktrSetBattleStyle()
end

-- ---------------------------------------------------------------------------------------
-- Reading the map data (a tiny JSON reader; the maps are plain JSON).
-- ---------------------------------------------------------------------------------------
local root = OUT .. "/../.."

local function jparse(s)
    local i = 1
    local function ws() i = s:find("%S", i) or (#s + 1) end
    local value
    local function str()
        local j = i + 1
        while true do
            local c = s:sub(j, j)
            if c == "\\" then j = j + 2
            elseif c == '"' then break
            else j = j + 1 end
        end
        local r = s:sub(i + 1, j - 1)
        i = j + 1
        return r
    end
    function value()
        ws()
        local c = s:sub(i, i)
        if c == "{" then
            local t = {}
            i = i + 1; ws()
            if s:sub(i, i) == "}" then i = i + 1; return t end
            while true do
                ws(); local k = str(); ws(); i = i + 1 -- ':'
                t[k] = value(); ws()
                local d = s:sub(i, i); i = i + 1
                if d == "}" then return t end
            end
        elseif c == "[" then
            local t = {}
            i = i + 1; ws()
            if s:sub(i, i) == "]" then i = i + 1; return t end
            while true do
                t[#t + 1] = value(); ws()
                local d = s:sub(i, i); i = i + 1
                if d == "]" then return t end
            end
        elseif c == '"' then return str()
        else
            local lit = s:match("^[%w%.%-+]+", i)
            i = i + #lit
            if lit == "true" then return true elseif lit == "false" then return false elseif lit == "null" then return nil end
            return tonumber(lit)
        end
    end
    return value()
end

local groupNames, idToName, nameToNum, mapCache

local function loadWorld()
    if groupNames then return end
    local f = io.open(root .. "/data/maps/map_groups.json"); local g = jparse(f:read("*a")); f:close()
    groupNames, idToName, nameToNum, mapCache = {}, {}, {}, {}
    for gi, gname in ipairs(g.group_order) do
        groupNames[gi - 1] = g[gname]
        for n, name in ipairs(g[gname]) do
            local mf = io.open(root .. "/data/maps/" .. name .. "/map.json")
            if mf then
                local head = mf:read(400); mf:close()
                local id = head:match('"id":%s*"(MAP_[%w_]+)"')
                if id then idToName[id] = name; nameToNum[name] = (gi - 1) * 256 + (n - 1) end
            end
        end
    end
end

-- The map data for a map name ("PalletTown"): {warps, connections, ...}.
function ke2eMapData(name)
    loadWorld()
    if not mapCache[name] then
        local f = io.open(root .. "/data/maps/" .. name .. "/map.json")
        if not f then error("no map " .. name) end
        mapCache[name] = jparse(f:read("*a")); f:close()
    end
    return mapCache[name]
end

-- The name of the current map ("PalletTown").
function ke2eHere()
    loadWorld()
    local m = map()
    return groupNames[m >> 8][(m & 0xFF) + 1]
end

-- The number (as map() returns it) of a map id such as "MAP_PALLET_TOWN".
function ke2eNum(id)
    loadWorld()
    return nameToNum[idToName[id]]
end

function ke2eAtMap(id) return map() == ke2eNum(id) end

-- ---------------------------------------------------------------------------------------
-- Interruptions: a trainer spots the player, a scene starts. Presses A until control is
-- back (battles are won with the lead's first move). Returns the number of presses.
-- ---------------------------------------------------------------------------------------
ke2eLog = {}
function ke2eAdvance(limit)
    if not ktrInBattle() then ke2eHeal() end
    local n = 0
    local m0 = map()
    while not hascontrol() do
        hold(KEY.A, 4); wait(16)
        n = n + 1
        if n > (limit or 600) then shot("ke2e_stuck_scene"); error("scene never ended; " .. where()) end
    end
    wait(20)
    return n
end

-- Warps and connections lead to a new map with a fade; wait until the player is in control.
local function settle()
    for _ = 1, 8 do
        if hascontrol() then return true end
        wait(10)
    end
    return false
end

-- ---------------------------------------------------------------------------------------
-- Walking.
-- ---------------------------------------------------------------------------------------
-- Walks to (x, y) on the current map, handling interruptions (a trainer who spots the
-- player, a scene that takes control: ke2eAdvance() plays them out). Falls back to the
-- surfing planner when the land planner finds no way. Returns true on arrival.
function ke2eGo(x, y, opts)
    local m0 = map()
    if not ktrInBattle() then ke2eHeal() end
    for attempt = 1, ((opts and opts.tries) or 6) do
        local px, py = pos()
        if px == x and py == y then return true end
        if not hascontrol() then
            ke2eLog[#ke2eLog + 1] = "interrupt at " .. where()
            ke2eAdvance()
            if map() ~= m0 then return false end
        end
        local ok = go(x, y, {replans = 14})
        ke2eLog[#ke2eLog + 1] = "go " .. x .. "," .. y .. " -> " .. tostring(ok) .. " at " .. where() .. " control " .. tostring(hascontrol())
        if map() ~= m0 then return false end
        if ok then return true end
        if hascontrol() then
            ok = goany(x, y, {replans = 14})
            if map() ~= m0 then return false end
            if ok then return true end
        end
    end
    local px, py = pos()
    return px == x and py == y
end

-- Leaves the current map by the warp tile (x, y) or the connection edge: walks onto the
-- tile and, if the map did not change, pushes in each direction. True if the map changed.
function ke2eUseWarp(x, y)
    local m0 = map()
    ke2eGo(x, y)
    ke2eLog[#ke2eLog + 1] = "usewarp after go: " .. where() .. " control " .. tostring(hascontrol())
    if map() ~= m0 then settle(); return true end
    for _ = 1, 90 do wait(1); if map() ~= m0 then wait(60); settle(); return true end end -- a door fades out by itself
    for _, d in ipairs({KEY.DOWN, KEY.UP, KEY.LEFT, KEY.RIGHT}) do
        local px, py = pos()
        if map() ~= m0 then settle(); return true end
        if px == x and py == y then
            emu:setKeys(d)
            for _ = 1, 150 do wait(1); if map() ~= m0 then break end end
            emu:setKeys(0)
            ke2eLog[#ke2eLog + 1] = "pushed " .. d .. ": " .. where() .. " control " .. tostring(hascontrol())
            if map() ~= m0 then wait(60); settle(); return true end
            wait(6)
        end
    end
    if map() ~= m0 then settle(); return true end
    return false
end

local DIRKEY = {up = KEY.UP, down = KEY.DOWN, left = KEY.LEFT, right = KEY.RIGHT}
local DIRVEC = {up = {0, -1}, down = {0, 1}, left = {-1, 0}, right = {1, 0}}

-- Crosses the map edge in direction `dir` ("up" etc.): picks the walkable border tile
-- nearest the player whose neighbour outside is walkable too (live map grid), goes there
-- and steps out. `near` = {x, y} biases the choice.
function ke2eCrossEdge(dir, near)
    local m0 = map()
    local w = emu:read32(SYM.gBackupMapLayout) - 14
    local h = emu:read32(SYM.gBackupMapLayout + 4) - 14
    local px, py = pos()
    if near then px, py = near[1], near[2] end
    local v = DIRVEC[dir]
    local best, bd
    local function passable(x, y)
        local t = keTile(x, y)
        return t and ((t >> 10) & 3) == 0
    end
    local len = (dir == "up" or dir == "down") and w or h
    for k = 0, len - 1 do
        local x, y
        if dir == "up" then x, y = k, 0 elseif dir == "down" then x, y = k, h - 1
        elseif dir == "left" then x, y = 0, k else x, y = w - 1, k end
        if passable(x, y) and passable(x + v[1], y + v[2]) then
            local d = math.abs(x - px) + math.abs(y - py)
            if not bd or d < bd then best, bd = {x, y}, d end
        end
    end
    if not best then return false end
    local tried = {}
    ke2eGo(best[1], best[2])
    if map() ~= m0 then settle(); return true end
    local px2, py2 = pos()
    if px2 ~= best[1] or py2 ~= best[2] then return false end
    step(DIRKEY[dir])
    if map() ~= m0 then settle(); return true end
    return false
end

-- Takes one hop of the world graph: from the current map to `dest` (a map name), by a warp
-- or a connection. `near` biases the choice of warp or edge. True if it arrived.
function ke2eHop(dest, near)
    local here = ke2eHere()
    local data = ke2eMapData(here)
    local px, py = pos()
    if near then px, py = near[1], near[2] end
    local cands = {}
    loadWorld()
    for _, wp in ipairs(data.warp_events or {}) do
        if idToName[wp.dest_map] == dest then cands[#cands + 1] = wp end
    end
    table.sort(cands, function(p, q)
        return math.abs(p.x - px) + math.abs(p.y - py) < math.abs(q.x - px) + math.abs(q.y - py)
    end)
    for _, wp in ipairs(cands) do
        if ke2eUseWarp(wp.x, wp.y) then return true end
        if map() ~= ke2eNum(data.id) then return true end
        ke2eLog[#ke2eLog + 1] = "warp tile (" .. wp.x .. "," .. wp.y .. ") on " .. here .. " did not warp"
    end
    if #cands > 0 then return false end
    for _, c in ipairs(data.connections or {}) do
        loadWorld()
        if idToName[c.map] == dest then return ke2eCrossEdge(c.direction, near) end
    end
    error("no way from " .. here .. " to " .. dest)
end

-- The next hop on the shortest path (by map hops) from the current map to `target`.
local function nextHop(from, target)
    loadWorld()
    local prev, queue, head = {[from] = false}, {from}, 1
    while queue[head] do
        local cur = queue[head]; head = head + 1
        if cur == target then break end
        local d = ke2eMapData(cur)
        local nbrs = {}
        for _, wp in ipairs(d.warp_events or {}) do nbrs[#nbrs + 1] = idToName[wp.dest_map] end
        for _, c in ipairs(d.connections or {}) do nbrs[#nbrs + 1] = idToName[c.map] end
        for _, n in ipairs(nbrs) do
            if n and prev[n] == nil and not (ke2eAvoid and ke2eAvoid[n]) then prev[n] = cur; queue[#queue + 1] = n end
        end
    end
    if prev[target] == nil then return nil end
    local n = target
    while prev[n] ~= from do n = prev[n]; if n == false then return nil end end
    return n
end

-- Maps the router must not route through (a table {MapName = true}); set by a beat to keep
-- a shortcut out of the walk, e.g. ke2eAvoid = {DiglettsCave_North = true}.
ke2eAvoid = nil

-- Walks, map by map, to `target` (a map name) and then to (x, y) if given. Warps and edges
-- are chosen by the graph's shortest path; interruptions are played out. True on arrival.
function ke2eTo(target, x, y)
    for _ = 1, 60 do
        local here = ke2eHere()
        if here == target then break end
        local n = nextHop(here, target)
        if not n then error("no route from " .. here .. " to " .. target) end
        if not ke2eHop(n) then
            log("could not leave " .. here .. " for " .. n .. "; " .. where())
            for i = math.max(1, #ke2eLog - 6), #ke2eLog do log("  " .. ke2eLog[i]) end
            shot("ke2e_stuck")
            return false
        end
        ke2eLog[#ke2eLog + 1] = here .. " -> " .. n
    end
    if ke2eHere() ~= target then return false end
    if x then return ke2eGo(x, y) end
    return true
end

-- Walks to a tile beside the object at (nx, ny) and talks to it. True once a message is open.
function ke2eTalk(nx, ny)
    for _ = 1, 4 do
        if talkto(nx, ny) and not hascontrol() then return true end
        if not hascontrol() then return true end
        wait(30)
    end
    return false
end

-- Presses A through a conversation or scene (answering YES) until control is back, and
-- returns the presses.
function ke2eRead() return ke2eAdvance() end

-- Waits for a battle to start (pressing A through the intro text), then wins it with the
-- lead's first move. Returns true once control is back.
function ke2eFight(n)
    for _ = 1, (n or 300) do
        if ktrInBattle() then break end
        hold(KEY.A, 3); wait(10)
    end
    if not ktrInBattle() then return false end
    return ktrWinBattle(500)
end

-- The player's party size and the species/level of slot i, from helpers/ka1.lua.
function ke2eHasKey(item) return ka1BagCount(item) > 0 end

-- Screenshot with a part number prefix.
function ke2eShot(name) shot("ke2e_" .. name) end

-- The strong starting team for the playthrough: a level 100 lead that wins any battle with
-- its first move (Mewtwo, Psychic), and a second Pokemon that carries Cut, Surf and Strength.
function ke2eTeam()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_FLASH, C.MOVE_ROCK_SMASH, C.MOVE_FLY, C.MOVE_SOFT_BOILED)
end

-- Is the object with local id `lid` active and visible on the current map? Returns x, y.
function ke2eObj(lid) return ka1Object(lid) end

-- Cuts the cut tree at (x, y): walks beside it, talks to it (A, YES) and plays the messages.
-- True once the tree object is gone. The party must have a Cut user and the badge.
function ke2eCut(x, y)
    if not talkto(x, y) then return false end
    ke2eAdvance()
    wait(30)
    return keObjectAt(x, y) == nil
end

-- ---------------------------------------------------------------------------------------
-- Healing the party without visiting a Pokemon Center (a test-side stand-in: a Lv 100 lead
-- spends its first move's PP over a long playthrough, and a battle with no PP left never
-- ends). Fills HP, clears status and sets every move's PP to 30 on the whole party.
-- ---------------------------------------------------------------------------------------
local ORDERS = {"GAEM","GAME","GEAM","GEMA","GMAE","GMEA","AGEM","AGME","AEGM","AEMG","AMGE","AMEG",
                "EGAM","EGMA","EAGM","EAMG","EMGA","EMAG","MGAE","MGEA","MAGE","MAEG","MEGA","MEAG"}
local function pos_of(letter, personality)
    local o = ORDERS[(personality % 24) + 1]
    return o:find(letter, 1, true) - 1
end

function ke2eHeal()
    local n = emu:read8(sym("gPlayerPartyCount"))
    for i = 0, n - 1 do
        local p = sym("gPlayerParty") + i * 100
        local personality, otId = emu:read32(p), emu:read32(p + 4)
        local key = personality ~ otId
        local a = p + 0x20 + pos_of("A", personality) * 12
        local w0, w1, w2 = emu:read32(a) ~ key, emu:read32(a + 4) ~ key, emu:read32(a + 8) ~ key
        local old = w2
        local function pp(shift, moveWord)
            return moveWord
        end
        local newpp = w2
        for b = 0, 3 do
            local mv = (b < 2) and ((w0 >> (16 * b)) & 0xFFFF) or ((w1 >> (16 * (b - 2))) & 0xFFFF)
            local mask = 0xFF << (8 * b)
            if mv ~= 0 then newpp = (newpp & ~mask) | (30 << (8 * b)) end
        end
        if newpp ~= old then
            emu:write32(a + 8, newpp ~ key)
            local function sum16(x) return (x & 0xFFFF) + (x >> 16) end
            local cs = emu:read16(p + 0x1C)
            emu:write16(p + 0x1C, (cs - sum16(old) + sum16(newpp)) & 0xFFFF)
        end
        emu:write16(p + 0x56, emu:read16(p + 0x58)) -- HP = max HP
        emu:write32(p + 0x50, 0) -- status
    end
end
