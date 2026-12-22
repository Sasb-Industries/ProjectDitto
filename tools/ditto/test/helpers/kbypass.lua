-- Helpers for the Kanto bypass-proof tests (kbypass_*.lua). Names start with "kb".

-- A game in the checker's "oak_parcel" story state: Kanto starter given, Oak's parcel
-- delivered, Viridian's gardener gone, no Kanto badge; five Hoenn badges, HM01/03/06 in the
-- bag, and a lead (level 100, so a Repel holds off everything) that knows Cut, Surf and
-- Rock Smash. Every Kanto trainer is marked beaten so none stops the walk.
function kbStart()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_CUT, C.MOVE_SURF, C.MOVE_ROCK_SMASH)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM06) -- a field move needs its HM in the bag
    ktrSetBattleStyle()
    repel()
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM06)
    setflag(C.FLAG_KANTO_STORY_GOT_STARTER)
    setflag(C.FLAG_KANTO_STORY_HIDE_VIRIDIAN_GARDENER)
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 6)
    setvar(C.VAR_KANTO_STARTER, 1)
    keBeatKantoTrainers()
end

-- Walks beside the cut tree at (tx, ty), faces it and cuts it. Returns true if the tree
-- is gone afterwards.
function kbCut(tx, ty)
    -- (objects far from the player are not loaded, so check only once beside the tree)
    for _, a in ipairs({{0, 1, KEY.UP}, {-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}, {0, -1, KEY.DOWN}}) do
        if kbGo(tx + a[1], ty + a[2], {replans = 12, quiet = true}) then
            face(a[3])
            if keObjectAt(tx, ty) == nil then return true end
            if keCut() then return keObjectAt(tx, ty) == nil end
        end
    end
    return false
end

-- Goes through a door/exit warp: walks to (x, y) and pushes in `dir` (then the other
-- directions if nothing happens); true if the map became `dest` with the player in control.
function kbExit(x, y, dir, dest)
    if not kbGo(x, y, {replans = 40}) then return false end
    local m0 = map()
    for _, d in ipairs({dir, KEY.UP, KEY.DOWN, KEY.LEFT, KEY.RIGHT}) do
        if pushwarp(d, 40) then break end
        if map() ~= m0 then break end
        kbGo(x, y, {replans = 4})
    end
    return at(dest) and hascontrol()
end

-- The metatile behaviour byte at (x, y) on the current map (the game's own tables).
function kbBehavior(x, y)
    local w = emu:read32(SYM.gBackupMapLayout)
    local g = emu:read32(SYM.gBackupMapLayout + 8)
    local id = emu:read16(g + 2 * ((y + 7) * w + x + 7)) & 0x3FF
    local layout = emu:read32(sym("gMapHeader"))
    local ts = emu:read32(layout + (id < 512 and 0x10 or 0x14))
    local attrs = emu:read32(ts + 0x10)
    return emu:read16(attrs + 2 * (id < 512 and id or id - 512)) & 0xFF
end

-- run.py's constant resolver does not include metatile_behaviors.h (an enum), so read the
-- enum here: member N is the N-th identifier (or the value after "=").
local KB_HOP = nil
local function kbEnumValues()
    local vals, n = {}, 0
    local f = io.open(OUT .. "/../../include/constants/metatile_behaviors.h")
    for line in f:lines() do
        local name, rest = line:match("^%s*(MB_[%w_]+)%s*(.*)")
        if name then
            local eq = rest:match("^=%s*(%d+)")
            if eq then n = tonumber(eq) end
            vals[name] = n; n = n + 1
        end
    end
    f:close()
    return vals
end
function kbHop(x, y)
    if not KB_HOP then
        local v = kbEnumValues()
        KB_HOP = {[v.MB_JUMP_EAST] = {1, 0, KEY.RIGHT}, [v.MB_JUMP_WEST] = {-1, 0, KEY.LEFT},
                  [v.MB_JUMP_NORTH] = {0, -1, KEY.UP}, [v.MB_JUMP_SOUTH] = {0, 1, KEY.DOWN}}
    end
    return KB_HOP[kbBehavior(x, y)]
end

-- Like goany() (walks, surfs and lands to reach a tile on the current map) but it also
-- hops one-way ledges (found from the metatile behaviour, in the ledge's own direction), and a refused
-- step blocks only that one edge (from this tile, in that direction), not the tile. goany
-- blocks the tile, which wrongly walls off a one-way ledge that was bumped from below and
-- could still be hopped from above. Also fine with NPCs and trees: every approach is tried.
function kbGo(tx, ty, opts)
    opts = opts or {}
    local blocked = {}
    local startMap = map()
    local w = emu:read32(SYM.gBackupMapLayout)
    local h = emu:read32(SYM.gBackupMapLayout + 4)
    local g = emu:read32(SYM.gBackupMapLayout + 8)
    local function cell(x, y)
        if x < 0 or y < 0 or x >= w - 14 or y >= h - 14 then return nil end
        local v = emu:read16(g + 2 * ((y + 7) * w + x + 7))
        if (v >> 10) & 3 ~= 0 then return nil end
        return (v >> 12) == 1 and "water" or "land"
    end
    local dirs = {{0, -1, KEY.UP}, {0, 1, KEY.DOWN}, {-1, 0, KEY.LEFT}, {1, 0, KEY.RIGHT}}
    for _ = 1, (opts.replans or 80) do
        local sx, sy = pos()
        if sx == tx and sy == ty then return true end
        local prev, queue, head, found = {[sx .. "," .. sy] = false}, {{sx, sy}}, 1, false
        while queue[head] do
            local x, y = queue[head][1], queue[head][2]; head = head + 1
            if x == tx and y == ty then found = true; break end
            for _, d in ipairs(dirs) do
                local nx, ny = x + d[1], y + d[2]
                local k = nx .. "," .. ny
                if not blocked[x .. "," .. y .. "," .. d[3]] then
                    if prev[k] == nil and (cell(nx, ny) or (nx == tx and ny == ty)) then
                        prev[k] = {x, y, d}; queue[#queue + 1] = {nx, ny}
                    elseif cell(nx, ny) == nil then
                        local hop = kbHop(nx, ny)
                        if hop and hop[3] == d[3] then
                            local lx, ly = nx + d[1], ny + d[2]
                            local lk = lx .. "," .. ly
                            if prev[lk] == nil and cell(lx, ly) then prev[lk] = {x, y, d}; queue[#queue + 1] = {lx, ly} end
                        end
                    end
                end
            end
        end
        if not found then if opts.quiet then return false end local n, mx = 0, 0; for k2 in pairs(prev) do n = n + 1; local a = tonumber(k2:match("^(-?%d+)")); if a > mx then mx = a end end; log("kbGo: no path from (" .. sx .. "," .. sy .. ") to (" .. tx .. "," .. ty .. "); reached " .. n .. " tiles, max x " .. mx); return false end
        local path, k = {}, tx .. "," .. ty
        while prev[k] do table.insert(path, 1, prev[k][3]); k = prev[k][1] .. "," .. prev[k][2] end
        local x, y = sx, sy
        for _, d in ipairs(path) do
            local nx, ny = x + d[1], y + d[2]
            local ok
            if not surfing() and cell(nx, ny) == "water" then
                ok = surfon(d[3])
                if ok then local px, py = pos(); ok = (px == nx and py == ny) end
            else
                ok = step(d[3])
            end
            if map() ~= startMap then return false end
            if not ok then blocked[x .. "," .. y .. "," .. d[3]] = true; break end
            local px, py = pos()
            if px ~= nx or py ~= ny then break end
            x, y = nx, ny
        end
    end
    local px, py = pos()
    return px == tx and py == ty
end
