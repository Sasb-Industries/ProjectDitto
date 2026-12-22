-- Helpers for parts 9 to 13 of the end-to-end playthrough (tests/ke2e_9*.lua). Names start with
-- "ke2e2".

-- The four moves of party slot i (0-based).
function ke2e2MovesOf(i)
    local orders = {"GAEM","GAME","GEAM","GEMA","GMAE","GMEA","AGEM","AGME","AEGM","AEMG","AMGE","AMEG",
                    "EGAM","EGMA","EAGM","EAMG","EMGA","EMAG","MGAE","MGEA","MAGE","MAEG","MEGA","MEAG"}
    local p = sym("gPlayerParty") + i * 100
    local pid, key = emu:read32(p), emu:read32(p) ~ emu:read32(p + 4)
    local a = p + 0x20 + (orders[pid % 24 + 1]:find("A", 1, true) - 1) * 12
    local w0, w1 = emu:read32(a) ~ key, emu:read32(a + 4) ~ key
    return {w0 & 0xFFFF, w0 >> 16, w1 & 0xFFFF, w1 >> 16}
end

-- The party slot (0-based) of the first Pokemon that knows `move`, or nil.
function ke2e2SlotWith(move)
    for i = 0, emu:read8(sym("gPlayerPartyCount")) - 1 do
        for _, m in ipairs(ke2e2MovesOf(i)) do
            if m == move then return i end
        end
    end
end

-- Swaps two whole party slots (a test-side reorder, as part 8 does).
function ke2e2Swap(i, j)
    local a, b = sym("gPlayerParty") + i * 100, sym("gPlayerParty") + j * 100
    for k = 0, 99 do
        local x, y = emu:read8(a + k), emu:read8(b + k)
        emu:write8(a + k, y); emu:write8(b + k, x)
    end
end

-- Cursor cells of the Kanto Fly map.
KE2E2_FLY = {pallet = {8, 12}, viridian = {8, 9}, vermilion = {18, 10}, cinnabar = {8, 15}, cerulean = {18, 4}, indigo = {6, 4}}

-- Flies from the party menu with the Pokemon that knows Fly (its second Pokemon is Blissey:
-- Flash, Rock Smash, Fly), to the destination cell {x, y} and map. True on landing.
function ke2e2Fly(cell, mapConst)
    local slot = ke2e2SlotWith(C.MOVE_FLY)
    emu:write8(sym("sStartMenuCursorPos"), 1) -- POKeMON, below POKeDEX
    partymove(slot, 2)
    wait(60)
    shot("ke2e_fly_map")
    local x, y = kmapCursor()
    if not x then return false end
    if not cell then -- the lit marker to pick: the first, leftmost, other than where we are
        local lit = kmapFlyMarkers()
        table.sort(lit, function(a, b) return a[1] < b[1] end)
        cell = lit[1]
    end
    if not kmapMoveTo(cell[1], cell[2]) then return false end
    press(KEY.A, 1, 60)
    return kmapWaitFlight(mapConst)
end

-- The lit markers of the Fly map (opens and closes it), sorted left to right.
function ke2e2FlyLit(name)
    emu:write8(sym("sStartMenuCursorPos"), 1)
    partymove(ke2e2SlotWith(C.MOVE_FLY), 2)
    wait(60)
    if name then shot(name) end
    local lit = kmapFlyMarkers()
    table.sort(lit, function(a, b) return a[1] < b[1] end)
    local x, y = kmapCursor()
    kmapCloseFly()
    leavemenus() -- the START menu is still open behind the party menu
    return lit, {x, y}
end

-- Walks onto an island harbor's sailor spot and sails to menu entry n (0-based). Asserts arrival.
function ke2e2Sail(harbor, n, dest, name)
    expect(ke2eTo(harbor, 8, 5), "walked to the sailor in " .. harbor .. " (" .. where() .. ")")
    ksstSail(n, name)
    expect(ke2eHere() == dest, "sailed to " .. dest .. " (" .. where() .. ")")
end

-- Plays a Strength route: each key walks one tile, or pushes the boulder ahead (the player stays
-- put). Turns Strength on at the first boulder met. A trainer who spots the player is fought and
-- the key retried if the player did not move. True if every key did what was asked.
function ke2e2Soko(keys, name)
    local DIR = {U = {KEY.UP, 0, -1}, D = {KEY.DOWN, 0, 1}, L = {KEY.LEFT, -1, 0}, R = {KEY.RIGHT, 1, 0}}
    local m0 = map()
    for i = 1, #keys do
        local d = DIR[keys:sub(i, i)]
        local x, y = pos()
        if objat(x + d[2], y + d[3]) == 86 then -- a Rock Smash rock: smash it first
            face(d[1]); interact()
            ksstRun("e2e_smash_" .. name, 3)
            expect(objat(x + d[2], y + d[3]) == nil, name .. ": smashed the rock at " .. (x + d[2]) .. "," .. (y + d[3]))
        end
        local nv = keTile(x + d[2], y + d[3])
        if name == "walk" and nv and (nv >> 12) == 1 and not surfing() and (keTile(x, y) >> 12) == 3 then
            face(d[1]); interact()
            ksstRun("e2e_surf", 3)
        end
        local ahead = objat(x + d[2], y + d[3]) == kseaBoulderGfx()
        if ahead and not flag(C.FLAG_SYS_USE_STRENGTH) then
            face(d[1]); interact()
            ksstRun("e2e_strength_" .. name, 3)
        end
        local ok = false
        for _ = 1, 4 do
            if ahead then
                emu:setKeys(d[1])
                for _ = 1, 40 do wait(1); if objat(x + d[2], y + d[3]) == nil then break end end
                emu:setKeys(0); wait(50)
                ok = objat(x + d[2], y + d[3]) == nil
            else
                step(d[1])
                local nx, ny = pos()
                ok = (nx == x + d[2] and ny == y + d[3]) or map() ~= m0
            end
            if not ke2eControl() then ke2eAdvance(2000) end
            local nx, ny = pos()
            if ok or nx ~= x or ny ~= y then ok = true; break end
        end
        if not ok then
            local nx, ny = x + d[2], y + d[3]
            log("soko " .. name .. " failed at key " .. i .. " " .. where() .. " next obj " .. tostring(objat(nx, ny)) .. " tile " .. tostring(keTile(nx, ny)) .. " here " .. tostring(keTile(x, y)))
            shot("ke2e_soko_fail")
            return false
        end
        if map() ~= m0 then return true end
    end
    return true
end

-- Walks to (tx, ty) planning over the live grid with the game's elevation rule (a tile of
-- elevation 0 or 15 keeps the player's own), around people, boulders and other warps. Unlike go()
-- it manages the stairs and ledge-like steps of Victory Road. True on arrival.
function ke2e2Walk(tx, ty)
    local DIR = {{"U", 0, -1}, {"D", 0, 1}, {"L", -1, 0}, {"R", 1, 0}}
    for _ = 1, 6 do
        local sx, sy = pos()
        if sx == tx and sy == ty then return true end
        local warps = {}
        for _, w in ipairs(ke2eMapData(ke2eHere()).warp_events or {}) do warps[w.x .. "," .. w.y] = true end
        local e0 = keTile(sx, sy) >> 12
        local start = sx .. "," .. sy .. "," .. e0
        local prev, queue, head, found = {[start] = false}, {{sx, sy, e0, start}}, 1, nil
        while queue[head] and not found do
            local x, y, e, k = table.unpack(queue[head]); head = head + 1
            for _, d in ipairs(DIR) do
                local nx, ny = x + d[2], y + d[3]
                local v = keTile(nx, ny)
                if v and (v >> 10) & 3 == 0 and ((nx == tx and ny == ty) or (not warps[nx .. "," .. ny] and objat(nx, ny) == nil)) then
                    local f = v >> 12
                    if e == 0 or f == 0 or f == 15 or e == f or (e == 3 and f == 1) or (e == 1 and f == 3) then
                        local ne = (f == 15) and e or f
                        local nk = nx .. "," .. ny .. "," .. ne
                        if prev[nk] == nil then
                            prev[nk] = {k, d[1]}
                            queue[#queue + 1] = {nx, ny, ne, nk}
                            if nx == tx and ny == ty then found = nk; break end
                        end
                    end
                end
            end
        end
        if not found then log("no walk to " .. tx .. "," .. ty .. " from " .. where()); return false end
        local keys, k = "", found
        while prev[k] do keys = prev[k][2] .. keys; k = prev[k][1] end
        ke2e2Soko(keys, "walk")
    end
    local x, y = pos()
    return x == tx and y == ty
end

-- The field moves party slot `slot` (0-based) offers in its menu, in move order.
function ke2e2FieldMovesOf(slot)
    local field = {}
    for _, m in ipairs({"CUT", "FLASH", "ROCK_SMASH", "STRENGTH", "SURF", "FLY", "DIVE", "WATERFALL", "TELEPORT",
                        "DIG", "SECRET_POWER", "MILK_DRINK", "SOFT_BOILED", "SWEET_SCENT", "ROCK_CLIMB"}) do
        field[hconst("constants/moves.h", "MOVE_" .. m)] = true
    end
    local out = {}
    for _, m in ipairs(ke2e2MovesOf(slot)) do
        if field[m] then out[#out + 1] = m end
    end
    return out
end
