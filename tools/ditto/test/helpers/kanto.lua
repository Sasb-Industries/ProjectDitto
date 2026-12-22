-- Helpers for the Kanto and Kanto-Johto link tests. Every helper file is loaded into
-- every test, so names here must not clash with helpers/johto.lua.

-- Waits up to n frames for the map to change from m0. Returns true if it did.
function waitmapchange(m0, n)
    for _ = 1, (n or 400) do
        if map() ~= m0 then wait(90); return true end
        wait(1)
    end
    return false
end

-- True if the player has control: the game takes a mailbox command (it only does so
-- when the player could move) within 20 frames. Presses nothing.
function hascontrol()
    for i = 1, 6 do emu:write16(SYM.gDittoTest + 8 + (i - 1) * 2, 0) end
    emu:write32(SYM.gDittoTest, 0xD1770E57)
    emu:write16(SYM.gDittoTest + 4, 8) -- GET_FLAG 0
    for _ = 1, 20 do
        wait(1)
        if emu:read16(SYM.gDittoTest + 4) == 0 then return true end
    end
    emu:write16(SYM.gDittoTest + 4, 0)
    return false
end

-- Holds a direction until the map changes (an arrow warp or door), up to n frames.
-- Returns true if the map changed.
function pushwarp(dir, n)
    local m0 = map()
    emu:setKeys(dir)
    for _ = 1, (n or 120) do
        wait(1)
        if map() ~= m0 then emu:setKeys(0); wait(90); return true end
    end
    emu:setKeys(0); wait(10)
    return waitmapchange(m0, 200)
end

-- From the tile south of a door at (x, y) on `city`, walks north through it.
-- Returns true if the player ends up on `interior` in control.
function enterdoor(city, x, y, interior)
    warp(city, x, y + 1)
    local ok = pushwarp(KEY.UP)
    return ok and at(interior) and hascontrol()
end

-- Leaves an interior by its south exit mat: walks to (x, y) and presses down.
function leavesouth(x, y)
    if x then go(x, y) end
    return pushwarp(KEY.DOWN)
end

-- Gives every Kanto badge from 1 to n.
KANTO_BADGES = {C.FLAG_BADGE_KANTO_1_GET, C.FLAG_BADGE_KANTO_2_GET, C.FLAG_BADGE_KANTO_3_GET, C.FLAG_BADGE_KANTO_4_GET,
                C.FLAG_BADGE_KANTO_5_GET, C.FLAG_BADGE_KANTO_6_GET, C.FLAG_BADGE_KANTO_7_GET, C.FLAG_BADGE_KANTO_8_GET}
function kantobadges(n)
    for i = 1, n do setflag(KANTO_BADGES[i]) end
end

-- Walks next to the object at (nx, ny) (trying below, left, right, above), faces it and
-- presses A. Returns true if a tile beside it was reached.
function talkto(nx, ny)
    for _, a in ipairs({{0, 1, KEY.UP}, {-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}, {0, -1, KEY.DOWN}}) do
        if go(nx + a[1], ny + a[2], {replans = 8}) then
            face(a[3]); interact()
            return true
        end
    end
    return false
end

-- How many of an item are in the TM/HM pocket (SaveBlock1 0x6E8, 72 slots; quantities
-- are XORed with the low half of SaveBlock2's encryption key at 0xAC).
function hmcount(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for i = 0, 71 do
        local a = sb1 + 0x6E8 + i * 4
        if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
    end
    return n
end

-- Starts surfing on the water in direction `dir` (the player must stand beside it on
-- land): turns, presses A, answers YES. Returns true if the player is surfing.
function surfon(dir)
    face(dir)
    interact()
    wait(170) -- the prompt prints slowly; A before the YES/NO box appears does nothing
    press(KEY.A, 1, 10)
    for _ = 1, 300 do if surfing() and hascontrol() then break end wait(1) end
    if not surfing() then dismiss() end
    return surfing()
end

-- Facing a waterfall while surfing: presses A and answers YES. Returns true if the
-- player went up it.
function climbwaterfall()
    local x0, y0 = pos()
    interact()
    wait(170)
    press(KEY.A, 1, 120)
    -- "<MON> used WATERFALL!" waits for a button; then the climb runs
    for _ = 1, 20 do
        local x, y = pos()
        if y < y0 and hascontrol() then break end
        hold(KEY.B, 4); wait(30)
    end
    local x, y = pos()
    if y >= y0 then dismiss() end
    return y < y0
end

-- Like go(), but crosses between land and water: it starts surfing where the path
-- enters water, gets off where it reaches land, and tries Waterfall when a northward
-- step while surfing is refused (opts.waterfall). Learns ledges, NPCs and one-sided
-- walls by bumping. The map must not change on the way.
function goany(tx, ty, opts)
    opts = opts or {}
    local blocked = {}
    for k, v in pairs(opts.blocked or {}) do blocked[k] = v end
    local startMap = map()
    local function grid()
        return emu:read32(SYM.gBackupMapLayout), emu:read32(SYM.gBackupMapLayout + 4), emu:read32(SYM.gBackupMapLayout + 8)
    end
    local w, h, g = grid()
    local function cell(x, y)
        -- stay inside this map: the grid also holds 7 tiles of each connected map
        if x < 0 or y < 0 or x >= w - 14 or y >= h - 14 then return nil end
        if blocked[x .. "," .. y] then return nil end
        local v = emu:read16(g + 2 * ((y + 7) * w + x + 7))
        if (v >> 10) & 3 ~= 0 then return nil end
        return (v >> 12) == 1 and "water" or "land"
    end
    local dirs = {{0, -1, KEY.UP}, {0, 1, KEY.DOWN}, {-1, 0, KEY.LEFT}, {1, 0, KEY.RIGHT}}
    for _ = 1, (opts.replans or 40) do
        local sx, sy = pos()
        if sx == tx and sy == ty then return true end
        local prev, queue, head, found = {[sx .. "," .. sy] = false}, {{sx, sy}}, 1, false
        while queue[head] do
            local x, y = queue[head][1], queue[head][2]; head = head + 1
            if x == tx and y == ty then found = true; break end
            for _, d in ipairs(dirs) do
                local nx, ny = x + d[1], y + d[2]
                local k = nx .. "," .. ny
                if prev[k] == nil and (cell(nx, ny) or (nx == tx and ny == ty)) then
                    prev[k] = {x, y, d}; queue[#queue + 1] = {nx, ny}
                end
            end
        end
        if not found then return false end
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
                if not ok and surfing() and d[3] == KEY.UP and opts.waterfall then
                    ok = climbwaterfall()
                    if ok then break end -- replan from the top of the falls
                end
            end
            if map() ~= startMap then return false end
            if not ok then blocked[nx .. "," .. ny] = true; break end
            local px, py = pos()
            if px ~= nx or py ~= ny then break end
            x, y = nx, ny
        end
    end
    local px, py = pos()
    return px == tx and py == ty
end
