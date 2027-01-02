-- Helpers for the end-to-end first-visit playthrough (tests/ke2e_*.lua). Names start with
-- "ke2e" so they cannot clash with the other helper files.
--
-- The playthrough is split across several files because one emulator run is capped in time.
-- Each file ends with ke2eSave(n), which writes a save state beside the screenshots, and the
-- next file starts with ke2eLoad(n). A file run alone (without its predecessor) fails with a
-- clear message; run the whole series with `run.py ke2e`.

MAX_FRAMES = 60 * 60 * 120 -- lib.lua's cap is 10 minutes of game time; a long playthrough needs more

-- ---------------------------------------------------------------------------------------
-- Save states: the previous file's end state.
-- ---------------------------------------------------------------------------------------
function ke2eSave(n)
    wait(30)
    local ok = emu:saveStateFile(OUT .. "/ke2e_" .. n .. ".ss", 31)
    expect(ok, "saved the end state of part " .. n .. " (emulated frame " .. emu:currentFrame() .. ")")
end

function ke2eLoad(n)
    ke2eActive = true -- only the playthrough uses its own surfon (other tests keep their timing)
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

-- True when the player can move: the overworld mailbox answers and no battle is running
-- (hascontrol() alone can say yes during a battle).
function ke2eControl()
    if ktrInBattle() or not overworld() then return false end
    -- no script may be alive (a script waiting on a battle or a menu leaves the mailbox open)
    if emu:read8(sym("sGlobalScriptContextStatus")) ~= 2 then return false end
    return hascontrol()
end

function ke2eAdvance(limit)
    if not ktrInBattle() then ke2eHeal() end
    local n = 0
    local m0 = map()
    if ke2eVerbose then log("advance start " .. where()) end
    local inb = false
    while true do
        if ke2eControl() then
            wait(60) -- control can flicker on between a battle and the script that follows it
            if ke2eControl() then break end
        end
        if ktrInBattle() and not inb then inb = true; ke2eBattles = (ke2eBattles or 0) + 1; if ke2eVerbose then local sp, lv = ktrEnemy(1); log("battle begins: " .. keMessage():sub(1, 80) .. " enemy species " .. tostring(sp) .. " lv " .. tostring(lv)) end end
        if ke2eVerbose and n % 10 == 0 then log("msg: " .. keMessage():sub(1, 100)) end
        -- only A is pressed, so a disabled first move would be picked for ever
        if ktrInBattle() then emu:write16(sym("gDisableStructs") + 4, 0); ktrNoTorment() end
        -- a double battle: keep the second Pokemon up (A alone cannot send in another for it)
        if ktrInBattle() and emu:read8(sym("gBattlersCount")) == 4 then
            local m = sym("gBattleMons") + 2 * 0x58
            if emu:read16(m + 0x28) > 0 then emu:write16(m + 0x28, emu:read16(m + 0x2C)) end
            emu:write16(m + 4, 5000) -- Defense: two Cross Chops a turn beat BLISSEY otherwise
        end
        if not (ke2eHook and ke2eHook()) then hold(KEY.A, 4); wait(16) end
        n = n + 1
        if n % 100 == 0 then shot("ke2e_progress") end
        if n > (limit or ke2eAdvanceLimit or 600) then shot("ke2e_stuck_scene"); error("scene never ended; " .. where()) end
    end
    wait(20)
    if ke2eVerbose then log("advance end after " .. n .. " " .. where()) end
    return n
end

-- Warps and connections lead to a new map with a fade; wait until the player is in control.
local function settle()
    for _ = 1, 8 do
        if ke2eControl() then return true end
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
-- Tiles of the current map's warps, except (x, y), for go() to route around.
local function warpTiles(x, y)
    local t = {}
    for _, wp in ipairs(ke2eMapData(ke2eHere()).warp_events or {}) do
        if not (wp.x == x and wp.y == y) then t[wp.x .. "," .. wp.y] = true end
    end
    return t
end

function ke2eGo(x, y, opts)
    local m0 = map()
    if not ktrInBattle() then ke2eHeal() end
    for attempt = 1, ((opts and opts.tries) or 6) do
        local px, py = pos()
        if px == x and py == y then return true end
        if not ke2eControl() then
            ke2eLog[#ke2eLog + 1] = "interrupt at " .. where()
            ke2eAdvance()
            if map() ~= m0 then return false end
        end
        local ok = go(x, y, {replans = 14, blocked = warpTiles(x, y)})
        if map() == m0 and not ke2eControl() then
            -- a scene started on the last step (a trigger tile): play it out, then check the position again
            ke2eLog[#ke2eLog + 1] = "scene after go at " .. where()
            ke2eAdvance()
            ok = false
        end
        ke2eLog[#ke2eLog + 1] = "go " .. x .. "," .. y .. " -> " .. tostring(ok) .. " at " .. where() .. " control " .. tostring(hascontrol())
        if map() ~= m0 then return false end
        if ok then return true end
        if ke2eControl() then
            ok = goany(x, y, {replans = 14, blocked = warpTiles(x, y)})
            if map() ~= m0 then return false end
            if ok then return true end
        end
    end
    local px, py = pos()
    if px == x and py == y then return true end
    -- blocked: a cut tree or Rock Smash rock may be in the way. Clear the ones that are, nearest
    -- to the target first, and try again.
    if not (opts and opts.noclear) and ke2eControl() then
        local trees = {}
        for _, o in ipairs(keObjects()) do
            if (o.gid == 82 or o.gid == 86) and not o.invisible and o.localId ~= 0xFF then trees[#trees + 1] = o end
        end
        table.sort(trees, function(a, b) return math.abs(a.x - x) + math.abs(a.y - y) < math.abs(b.x - x) + math.abs(b.y - y) end)
        for i = 1, math.min(#trees, 4) do
            local t = trees[i]
            ke2eLog[#ke2eLog + 1] = "clearing the object at (" .. t.x .. "," .. t.y .. ") gfx " .. t.gid
            if ke2eCut(t.x, t.y) then
                return ke2eGo(x, y, {tries = 3, noclear = (i >= 3)})
            end
        end
    end
    -- doors that open on interaction (see ke2eOpenDoors)
    if ke2eOnStuck and not ke2eInStuck and ke2eControl() then
        ke2eInStuck = true
        local opened = ke2eOnStuck(ke2eHere())
        ke2eInStuck = false
        if opened then return ke2eGo(x, y, {tries = 3, noclear = opts and opts.noclear}) end
    end
    return false
end

-- Leaves the current map by the warp tile (x, y) or the connection edge: walks onto the
-- tile and, if the map did not change, pushes in each direction. True if the map changed.
function ke2eUseWarp(x, y)
    local m0 = map()
    ke2eGo(x, y)
    ke2eLog[#ke2eLog + 1] = "usewarp after go: " .. where() .. " control " .. tostring(hascontrol())
    if map() ~= m0 then settle(); return true end
    for _ = 1, 90 do wait(1); if map() ~= m0 then wait(60); settle(); return true end end -- a door fades out by itself
    -- not a walk-on warp: push the way the player was already facing first, then the others
    local order = {KEY.UP, KEY.DOWN, KEY.LEFT, KEY.RIGHT}
    local f = facing()
    if f then table.insert(order, 1, f) end
    for _, d in ipairs(order) do
        if map() ~= m0 then break end
        local px, py = pos()
        if px ~= x or py ~= y then
            ke2eGo(x, y)
            if map() ~= m0 then break end
        end
        emu:setKeys(d)
        for _ = 1, 40 do wait(1); if map() ~= m0 then break end end
        emu:setKeys(0)
        ke2eLog[#ke2eLog + 1] = "pushed " .. d .. ": " .. where()
        if map() ~= m0 then wait(60); settle(); return true end
        wait(6)
    end
    if map() ~= m0 then settle(); return true end
    return false
end

local DIRKEY = {up = KEY.UP, down = KEY.DOWN, left = KEY.LEFT, right = KEY.RIGHT}
local DIRVEC = {up = {0, -1}, down = {0, 1}, left = {-1, 0}, right = {1, 0}}

-- ---------------------------------------------------------------------------------------
-- The static world graph. Each map's walkable tiles (collision 0) are split into regions by
-- a flood fill over the map file; a region's exits are its warps and connection edges, and
-- each exit leads into a region of another map. The router searches this graph, so mazes of
-- ladders (Mt. Moon, the Rocket Hideout) are routed through the right ladders. It knows
-- nothing about NPCs, trees, boulders or ledges: the live walker (go) learns those by
-- bumping, and the caller handles trees and boulders.
-- ---------------------------------------------------------------------------------------
local layoutsById
local gridCache = {}

-- When true the static router lets regions join across water (elevation 1: Surf).
ke2eSurf = false
-- Maps whose regions are merged for routing ({MapName = true}); see ke2eTo's fallback.
ke2eDissolve = nil
-- When true, bg-event doors (script name has "Door") are walls in the static router.
ke2eDoorsClosed = false
-- When true, objects that stand still are walls in the static router.
ke2eObjectsSolid = false

local function gridOf(name)
    local ckey = name .. (ke2eSurf and "S" or "L") .. ((ke2eDissolve and ke2eDissolve[name]) and "D" or "") .. (ke2eDoorsClosed and "C" or "") .. (ke2eObjectsSolid and "O" or "")
    if gridCache[ckey] then return gridCache[ckey] end
    if not layoutsById then
        local f = io.open(root .. "/data/layouts/layouts.json"); local d = jparse(f:read("*a")); f:close()
        layoutsById = {}
        for _, l in ipairs(d.layouts) do layoutsById[l.id] = l end
    end
    local data = ke2eMapData(name)
    local l = layoutsById[data.layout]
    local f = io.open(root .. "/" .. l.blockdata_filepath, "rb")
    local bin = f:read("*a"); f:close()
    local w, h = l.width, l.height
    local g = {w = w, h = h, region = {}, n = 0, ledges = {}}
    local elev = {}
    -- metatile behaviours (2 bytes per metatile: low 9 bits), primary then secondary tileset
    local function attrs(tsym, kind)
        local folder = tsym:gsub("^gTileset_", ""):gsub("(%u)", function(c) return "_" .. c:lower() end):gsub("^_", "")
        local af = io.open(root .. "/data/tilesets/" .. kind .. "/" .. folder .. "/metatile_attributes.bin", "rb")
        if not af then return "" end
        local d = af:read("*a"); af:close(); return d
    end
    local pa, sa = attrs(l.primary_tileset, "primary"), attrs(l.secondary_tileset, "secondary")
    local function behaviour(mt)
        local d, i = pa, mt
        if mt >= 512 then d, i = sa, mt - 512 end
        if #d < i * 2 + 2 then return 0 end
        return (d:byte(i * 2 + 1) | (d:byte(i * 2 + 2) << 8)) & 0x1FF
    end
    local beh = {}
    for y = 0, h - 1 do
        for x = 0, w - 1 do
            local i = (y * w + x) * 2
            local v = bin:byte(i + 1) | (bin:byte(i + 2) << 8)
            g.region[y * w + x] = (((v >> 10) & 3) == 0 and (ke2eSurf or (v >> 12) ~= 1)) and 0 or false -- 0: walkable, not yet in a region
            elev[y * w + x] = v >> 12
            beh[y * w + x] = behaviour(v & 0x3FF)
        end
    end
    for _, wp in ipairs(data.warp_events or {}) do
        if wp.x >= 0 and wp.y >= 0 and wp.x < w and wp.y < h then g.region[wp.y * w + wp.x] = false end -- stepping on one leaves the map
    end
    if ke2eObjectsSolid then
        -- people who stand still (and item balls) are walls
        for _, o in ipairs(data.object_events or {}) do
            local mv = o.movement_type or ""
            if (mv:find("FACE_") or mv:find("LOOK_AROUND") or mv:find("ROTATE")) and o.x >= 0 and o.y >= 0 and o.x < w and o.y < h then g.region[o.y * w + o.x] = false end
        end
    end
    if ke2eDoorsClosed then
        -- card-key style doors count as walls until the test says they can be opened
        for _, b in ipairs(data.bg_events or {}) do
            local sc = b.script or ""
            if sc:find("Door") and not sc:find("DoorAlready") and b.x >= 0 and b.y >= 0 and b.x < w and b.y < h then g.region[b.y * w + b.x] = false end
        end
    end
    for y = 0, h - 1 do
        for x = 0, w - 1 do
            if g.region[y * w + x] == 0 then
                g.n = g.n + 1
                local stack = {{x, y}}
                g.region[y * w + x] = g.n
                while #stack > 0 do
                    local c = table.remove(stack)
                    for _, d in ipairs({{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) do
                        local nx, ny = c[1] + d[1], c[2] + d[2]
                        local e1, e2 = elev[c[2] * w + c[1]], nx >= 0 and ny >= 0 and nx < w and ny < h and elev[ny * w + nx]
                        -- the game blocks a step between two different elevations, except onto
                        -- elevation 0 or 15 (stairs, bridges) and water (1: Surf)
                        local compatible = e2 and (e1 == e2 or e1 == 0 or e2 == 0 or e1 == 1 or e2 == 1 or e1 == 15 or e2 == 15)
                        if compatible and g.region[ny * w + nx] == 0 then
                            g.region[ny * w + nx] = g.n
                            stack[#stack + 1] = {nx, ny}
                        end
                    end
                end
            end
        end
    end
    if ke2eDissolve and ke2eDissolve[name] then
        -- a map whose walls open at run time (beams, locks): treat all its floor as one region
        for k, v in pairs(g.region) do if v then g.region[k] = 1 end end
        g.n = 1
    end
    -- one-way ledges: from the tile before the ledge tile, over it, to the tile after
    local JUMP = {[56] = {1, 0, "right"}, [57] = {-1, 0, "left"}, [58] = {0, -1, "up"}, [59] = {0, 1, "down"}}
    for y = 0, h - 1 do
        for x = 0, w - 1 do
            local j = JUMP[beh[y * w + x]]
            if j then
                local fx, fy, tx, ty = x - j[1], y - j[2], x + j[1], y + j[2]
                if fx >= 0 and fy >= 0 and tx >= 0 and ty >= 0 and fx < w and fy < h and tx < w and ty < h then
                    local fr, tr = g.region[fy * w + fx], g.region[ty * w + tx]
                    if fr and tr and fr ~= tr then g.ledges[#g.ledges + 1] = {fx = fx, fy = fy, dir = j[3], from = fr, to = tr} end
                end
            end
        end
    end
    gridCache[ckey] = g
    return g
end

local function regionAt(name, x, y)
    local g = gridOf(name)
    if x < 0 or y < 0 or x >= g.w or y >= g.h then return nil end
    return g.region[y * g.w + x] or nil
end

-- The region of a warp tile: the tile's own, or (door tiles are blocked in the map data) the
-- first walkable neighbour's, trying south first.
local function portRegion(name, x, y)
    local r = regionAt(name, x, y)
    if r then return r end
    for _, d in ipairs({{0, 1}, {0, -1}, {-1, 0}, {1, 0}}) do
        r = regionAt(name, x + d[1], y + d[2])
        if r then return r end
    end
    return nil
end

-- The region the player stands in (or, on a blocked tile, the first walkable neighbour's).
function ke2eRegion()
    local name = ke2eHere()
    local x, y = pos()
    local r = regionAt(name, x, y)
    if r then return name, r end
    for _, d in ipairs({{0, 1}, {0, -1}, {1, 0}, {-1, 0}}) do
        r = regionAt(name, x + d[1], y + d[2])
        if r then return name, r end
    end
    return name, nil
end

-- The exits of a map, grouped by region: {region = {edge, ...}}. An edge is
-- {kind = "warp", x, y, dest = name, destRegion = r} or
-- {kind = "conn", dir, dest = name, destRegion = r, tiles = {{x, y}, ...}}.
local exitCache = {}
local function exitsOf(name)
    local ckey = name .. (ke2eSurf and "S" or "L") .. ((ke2eDissolve and ke2eDissolve[name]) and "D" or "") .. (ke2eDoorsClosed and "C" or "") .. (ke2eObjectsSolid and "O" or "")
    if exitCache[ckey] then return exitCache[ckey] end
    loadWorld()
    local data = ke2eMapData(name)
    local g = gridOf(name)
    local ex = {}
    local function add(r, e) ex[r] = ex[r] or {}; ex[r][#ex[r] + 1] = e end
    for _, wp in ipairs(data.warp_events or {}) do
        local dest = idToName[wp.dest_map]
        local id = tonumber(wp.dest_warp_id)
        local r = portRegion(name, wp.x, wp.y)
        if dest and id and r then
            local dw = ke2eMapData(dest).warp_events and ke2eMapData(dest).warp_events[id + 1]
            local dr = dw and portRegion(dest, dw.x, dw.y)
            if dr then add(r, {kind = "warp", x = wp.x, y = wp.y, dest = dest, destRegion = dr}) end
        end
    end
    for _, L in ipairs(g.ledges) do
        add(L.from, {kind = "ledge", x = L.fx, y = L.fy, dir = L.dir, dest = name, destRegion = L.to})
    end
    for _, c in ipairs(data.connections or {}) do
        local dest = idToName[c.map]
        if dest then
            local dg = gridOf(dest)
            local byRegion = {}
            local len = (c.direction == "up" or c.direction == "down") and g.w or g.h
            for k = 0, len - 1 do
                local x, y, nx, ny
                if c.direction == "up" then x, y, nx, ny = k, 0, k - c.offset, dg.h - 1
                elseif c.direction == "down" then x, y, nx, ny = k, g.h - 1, k - c.offset, 0
                elseif c.direction == "left" then x, y, nx, ny = 0, k, dg.w - 1, k - c.offset
                else x, y, nx, ny = g.w - 1, k, 0, k - c.offset end
                local r, dr = regionAt(name, x, y), regionAt(dest, nx, ny)
                if r and dr then
                    local key = r .. ":" .. dr
                    byRegion[key] = byRegion[key] or {r = r, dr = dr, tiles = {}}
                    table.insert(byRegion[key].tiles, {x, y})
                end
            end
            for _, e in pairs(byRegion) do
                add(e.r, {kind = "conn", dir = c.direction, dest = dest, destRegion = e.dr, tiles = e.tiles})
            end
        end
    end
    exitCache[ckey] = ex
    return ex
end

-- Edges the walker could not use (a blocked door, a tree): "Map#region>destMap#destRegion@x,y".
ke2eBanned = {}
local function edgeKey(name, r, e)
    return name .. "#" .. r .. ">" .. e.dest .. "#" .. e.destRegion .. "@" .. (e.x or e.dir) .. "," .. (e.y or "")
end

-- Shortest path (fewest exits) from (name, r) to a region of `target` (or the one holding
-- (tx, ty)). Returns the list of edges, each with .from = {name, region}.
local function planRoute(name, r, target, tx, ty)
    local goalRegion = tx and regionAt(target, tx, ty) or nil
    local startKey = name .. "#" .. r
    local prev, queue, head = {[startKey] = false}, {{name, r}}, 1
    while queue[head] do
        local cur = queue[head]; head = head + 1
        local cname, cr = cur[1], cur[2]
        if cname == target and (not goalRegion or cr == goalRegion) then
            local path, k = {}, cname .. "#" .. cr
            while prev[k] do table.insert(path, 1, prev[k]); k = prev[k].fromKey end
            return path
        end
        for _, e in ipairs(exitsOf(cname)[cr] or {}) do
            local k = e.dest .. "#" .. e.destRegion
            if prev[k] == nil and not (ke2eAvoid and ke2eAvoid[e.dest]) and not ke2eBanned[edgeKey(cname, cr, e)] then
                prev[k] = {edge = e, from = {cname, cr}, fromKey = cname .. "#" .. cr}
                queue[#queue + 1] = {e.dest, e.destRegion}
            end
        end
    end
    return nil
end

-- Maps the router must not route through (a table {MapName = true}); set by a beat to keep
-- a shortcut out of the walk, e.g. ke2eAvoid = {DiglettsCave_North = true}.
ke2eAvoid = nil

-- Takes one exit: walks onto the warp tile, or out over the nearest border tile of a
-- connection that lies in the player's region. True if the map changed.
local function takeEdge(e, region)
    local m0 = map()
    if e.kind == "warp" then return ke2eUseWarp(e.x, e.y) end
    if e.kind == "ledge" then
        if not ke2eGo(e.x, e.y) then return false end
        step(DIRKEY[e.dir]); wait(20)
        local _, r2 = ke2eRegion()
        return r2 == e.destRegion
    end
    local px, py = pos()
    local best, bd
    for _, t in ipairs(e.tiles) do
        local d = math.abs(t[1] - px) + math.abs(t[2] - py)
        if not bd or d < bd then best, bd = t, d end
    end
    ke2eGo(best[1], best[2])
    if map() ~= m0 then settle(); return true end
    local qx, qy = pos()
    if qx ~= best[1] or qy ~= best[2] then return false end
    step(DIRKEY[e.dir])
    if map() ~= m0 then settle(); return true end
    return false
end

-- Walks, exit by exit, to `target` (a map name) and then to (x, y) if given; with (x, y)
-- the route ends in the region holding that tile. Interruptions are played out. True on arrival.
function ke2eTo(target, x, y)
    local wasSurf = ke2eSurf
    local ok = ke2eToInner(target, x, y)
    ke2eDissolve = nil
    ke2eSurf = wasSurf
    return ok
end

function ke2eToInner(target, x, y)
    for _ = 1, 80 do
        local here, r = ke2eRegion()
        if not r then error("standing in no region on " .. here .. "; " .. where()) end
        local goalRegion = x and regionAt(target, x, y) or nil
        if here == target and (not goalRegion or r == goalRegion) then break end
        local path = planRoute(here, r, target, x, y)
        if not path and not ke2eSurf then
            -- no way on foot: allow Surf for this search
            ke2eSurf = true -- sticky until this walk ends
            local _, r2 = ke2eRegion()
            if r2 then path = planRoute(here, r2, target, x, y) end
            if path then log("route to " .. target .. " needs Surf from " .. here) else ke2eSurf = false end
        end
        if not path and not ke2eSkipHereDissolve and not (ke2eDissolve and ke2eDissolve[here]) then
            -- walls that open at run time (a beam, a lock): route as if this map were one room
            ke2eDissolve = ke2eDissolve or {}
            ke2eDissolve[here] = true
            local _, r3 = ke2eRegion()
            if r3 then path = planRoute(here, r3, target, x, y) end
            if path then r = r3; log("routing through " .. here .. " as one room") end
        end
        if not path then
            -- still nothing: some map on the way has walls that open at run time; merge every map's regions
            ke2eDissolve = setmetatable({}, {__index = function() return true end})
            local _, r4 = ke2eRegion()
            if r4 then path = planRoute(here, r4, target, x, y) end
            if path then r = r4; log("routing with every map as one room") end
        end
        if not path then error("no route from " .. here .. " to " .. target .. " (region " .. r .. ")") end
        local e = path[1].edge
        local m0 = map()
        local desc = {}
        for _, st in ipairs(path) do desc[#desc + 1] = (st.edge.x and ("(" .. st.edge.x .. "," .. st.edge.y .. ")") or st.edge.dir) .. ">" .. st.edge.dest .. "#" .. st.edge.destRegion end
        ke2eLog[#ke2eLog + 1] = "plan from " .. here .. "#" .. r .. ": " .. table.concat(desc, " ")
        local ok = takeEdge(e, r)
        if not ok then
            log("could not leave " .. here .. " for " .. e.dest .. "; " .. where())
            for i = math.max(1, #ke2eLog - 6), #ke2eLog do log("  " .. ke2eLog[i]) end
            shot("ke2e_stuck")
            if ke2eOnStuck and ke2eOnStuck(here) then
                ke2eBanned = {}
            else
                ke2eBanned[edgeKey(here, r, e)] = true
            end
            if map() == m0 and not path[2] and false then return false end
            ke2eStuck = (ke2eStuck or 0) + 1
            if ke2eStuck > 3 then ke2eStuck = 0; return false end
        else
            ke2eLog[#ke2eLog + 1] = here .. " -> " .. e.dest
        end
    end
    ke2eStuck = 0
    if ke2eHere() ~= target then return false end
    if x then return ke2eGo(x, y) end
    return true
end

-- Walks to a tile beside the object at (nx, ny) (trying below, left, right, above; scenes on
-- the way are played out) and talks to it. True once a message is open (the player has lost
-- control); false if no side could be reached.
function ke2eTalk(nx, ny)
    for _, a in ipairs({{0, 1, KEY.UP}, {-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}, {0, -1, KEY.DOWN}}) do
        local reached = ke2eGo(nx + a[1], ny + a[2], {tries = 3, noclear = true})
        if ke2eVerbose then log("talk side " .. a[1] .. "," .. a[2] .. " reached=" .. tostring(reached) .. " " .. where()) end
        if reached then
            face(a[3]); interact()
            if not ke2eControl() then return true end
        end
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
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM06) -- a field move needs its HM in the bag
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

function ke2eDebugRegions(name)
    local g = gridOf(name)
    for y = 0, g.h - 1 do
        local row = {}
        for x = 0, g.w - 1 do
            local r = g.region[y * g.w + x]
            row[#row + 1] = r and string.format("%x", r % 16) or "."
        end
        log(table.concat(row))
    end
end

-- Plays a spinner-floor route (keys and TRACE from tools/ditto/check_kanto_spinners.py --route)
-- while trainers spot the player on the way: a scene or battle after a key is played out, and the
-- key is repeated if the player did not end up at the traced stop. True if every stop matched.
function ke2eSpin(keys, trace)
    local stops = {}
    for _, x, y in trace:gmatch("(%a):(%-?%d+),(%-?%d+)") do stops[#stops + 1] = {tonumber(x), tonumber(y)} end
    local m0 = map()
    for i = 1, #keys do
        local dir = ({U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT})[keys:sub(i, i)]
        local want = stops[i]
        local ok = false
        for attempt = 1, 4 do
            if not ke2eControl() then ke2eAdvance(800) end
            ke2eHeal()
            local x, y = kspinPress(dir)
            if x == nil then return map() ~= m0 and i == #keys end
            if not ke2eControl() then
                ke2eAdvance(800)
                x, y = pos()
            end
            if want[1] == x and want[2] == y then ok = true; break end
            log("spin key " .. i .. " " .. keys:sub(i, i) .. ": expected (" .. want[1] .. "," .. want[2] .. ") got (" .. x .. "," .. y .. "), attempt " .. attempt)
        end
        if not ok then return false end
    end
    return true
end

-- Replaces helpers/kanto.lua's surfon (this file loads later): a trainer may spot the player at
-- the shore, so a scene or battle is played out instead of pressing B through it.
local kantoSurfon = surfon
function surfon(dir)
    if not ke2eActive then return kantoSurfon(dir) end
    if not ke2eControl() then ke2eAdvance(800) end
    face(dir)
    interact()
    wait(170) -- the prompt prints slowly; A before the YES/NO box appears does nothing
    press(KEY.A, 1, 10)
    for _ = 1, 300 do if surfing() and hascontrol() then break end wait(1) end
    if not surfing() then
        if not ke2eControl() then ke2eAdvance(800) else dismiss() end
    end
    return surfing()
end


-- Card-key style doors: groups of bg-event tiles whose script name contains "Door", closed (solid)
-- until interacted with. Tries each closed group from every free side; true if any was opened.
-- Set `ke2eOnStuck = ke2eOpenDoors` to have a walk that is blocked by one open it and carry on.
function ke2eOpenDoors(name)
    local d = ke2eMapData(name)
    if not d or ke2eHere() ~= name then return false end
    local groups, order = {}, {}
    for _, b in ipairs(d.bg_events or {}) do
        local sc = b.script or ""
        if sc:find("Door") and not sc:find("DoorAlready") then
            if not groups[sc] then groups[sc] = {}; order[#order + 1] = sc end
            groups[sc][#groups[sc] + 1] = {b.x, b.y}
        end
    end
    local opened = false
    local function solid(x, y) local v = keTile(x, y); return v ~= nil and ((v >> 10) & 3) ~= 0 end
    for _, sc in ipairs(order) do
        local tiles = groups[sc]
        if solid(tiles[1][1], tiles[1][2]) then
            local isDoor = {}
            for _, t in ipairs(tiles) do isDoor[t[1] .. "," .. t[2]] = true end
            local done = false
            for _, t in ipairs(tiles) do
                for _, a in ipairs({{0, 1, KEY.UP}, {0, -1, KEY.DOWN}, {-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}}) do
                    local nx, ny = t[1] + a[1], t[2] + a[2]
                    if not done and not isDoor[nx .. "," .. ny] and not solid(nx, ny) then
                        if ke2eGo(nx, ny, {tries = 2, noclear = true}) then
                            face(a[3]); interact(); ke2eAdvance(200)
                            if not solid(t[1], t[2]) then done = true; opened = true end
                        end
                    end
                end
                if done then break end
            end
        end
    end
    return opened
end


-- A teleport pad inside one map: steps onto the pad at (x, y) and waits to be set down on (dx, dy).
-- True if that happened.
function ke2ePad(x, y, dx, dy)
    ke2eGo(x, y)
    for _ = 1, 150 do
        wait(1)
        local px, py = pos()
        if px == dx and py == dy and ke2eControl() then return true end
    end
    local px, py = pos()
    return px == dx and py == dy
end

-- Pokemon Mansion style switches: a statue (bg event with "Statue" in its script) that flips the
-- barriers on every floor. Presses the nearest one on this map (YES), at most `ke2eStatueMax` times
-- in all, so a walk blocked by a barrier can try the other state. Use as `ke2eOnStuck`.
ke2eStatueUses = 0
ke2eStatueMax = 8
function ke2ePressStatue(name)
    if ke2eStatueUses >= ke2eStatueMax then return false end
    local d = ke2eMapData(name)
    if not d or ke2eHere() ~= name then return false end
    local px, py = pos()
    local best
    for _, b in ipairs(d.bg_events or {}) do
        if (b.script or ""):find("Statue") then
            local dist = math.abs(b.x - px) + math.abs(b.y - py)
            if not best or dist < best.dist then best = {x = b.x, y = b.y, dist = dist} end
        end
    end
    if not best then return false end
    local talked = ke2eTalk(best.x, best.y)
    log("statue at " .. best.x .. "," .. best.y .. " on " .. name .. ": reached=" .. tostring(talked) .. " " .. where())
    if talked then
        ke2eAdvance(400)
        ke2eStatueUses = ke2eStatueUses + 1
        log("statue pressed; switch state " .. tostring(flag(C.FLAG_KANTO_STORY_MANSION_SWITCH_STATE)))
        return true
    end
    return false
end

-- Cinnabar Gym style quiz machines (bg events with "Quiz" in the script, two tiles each): presses the
-- nearest machine not yet used, answering YES; a wrong answer's trainer is fought. Use as `ke2eOnStuck`.
ke2eQuizUsed = {}
function ke2ePressQuiz(name)
    local d = ke2eMapData(name)
    if not d or ke2eHere() ~= name then return false end
    local px, py = pos()
    local best
    for _, b in ipairs(d.bg_events or {}) do
        local sc = b.script or ""
        local n = sc:match("Quiz(%d)")
        if n and not ke2eQuizUsed[n] then
            local dist = tonumber(n) * 1000 + math.abs(b.x - px) + math.abs(b.y - py)
            if not best or dist < best.dist then best = {x = b.x, y = b.y, dist = dist, n = n} end
        end
    end
    if not best then return false end
    ke2eQuizUsed[best.n] = true
    local talked = ke2eTalk(best.x, best.y)
    log("quiz " .. best.n .. " at " .. best.x .. "," .. best.y .. ": reached=" .. tostring(talked) .. " " .. where())
    if talked then ke2eAdvance(900); return true end
    ke2eQuizUsed[best.n] = nil
    return false
end
