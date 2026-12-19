-- Helpers for the Johto tests (tests/johto_*.lua).

-- Waits until the current map is mapConst, up to `limit` frames. True if it got there.
function waitmap(mapConst, limit)
    for _ = 1, (limit or 300) do
        if map() == mapConst then return true end
        wait(1)
    end
    return map() == mapConst
end

-- True if the player can act. The test mailbox only takes commands while the player has
-- control, so this asks for a flag and sees whether the game answers within half a second.
-- (dismiss() would press B if not, which can answer a question.)
function incontrol()
    for i = 1, 6 do emu:write16(SYM.gDittoTest + 8 + (i - 1) * 2, 0) end
    emu:write32(SYM.gDittoTest, 0xD1770E57)
    emu:write16(SYM.gDittoTest + 4, 8)
    for _ = 1, 30 do
        wait(1)
        if emu:read16(SYM.gDittoTest + 4) == 0 then return true end
    end
    emu:write16(SYM.gDittoTest + 4, 0)
    return false
end

-- Holds a direction until the map changes (a door, a mat or a connection), up to `limit`
-- frames. Returns true if the map changed.
function pushuntilmap(dir, limit)
    local m0 = map()
    emu:setKeys(dir)
    for _ = 1, (limit or 120) do
        wait(1)
        if map() ~= m0 then emu:setKeys(0); return true end
    end
    emu:setKeys(0); wait(2)
    return false
end

-- Enters a building through its door from the tile below it, checks the player arrives
-- in control, then walks back out and checks they come out at that door in control.
-- `name` labels screenshots and messages. Returns true if both trips worked.
function doortrip(name, town, dx, dy, interior, noshot)
    warp(town, dx, dy + 1)
    if not noshot then shot("johto_town_" .. name) end
    local okIn = pushuntilmap(KEY.UP, 120) and waitmap(interior, 200)
    wait(90)
    local ix, iy = pos()
    okIn = expect(okIn and map() == interior, name .. ": door at (" .. dx .. "," .. dy .. ") leads inside (" .. where() .. ")")
    if not okIn then shot("johto_door_" .. name .. "_fail_in"); return false end
    expect(incontrol(), name .. ": player has control inside at (" .. ix .. "," .. iy .. ")")
    if not noshot then shot("johto_door_" .. name .. "_inside") end
    -- Back out: the exit mat is the arrival tile; pressing south on it leaves.
    local out = pushuntilmap(KEY.DOWN, 120) and waitmap(town, 200)
    wait(90)
    local ox, oy = pos()
    local okOut = expect(out and map() == town and ox == dx and (oy == dy or oy == dy + 1),
        name .. ": walking out returns to the door (" .. where() .. ")")
    expect(incontrol(), name .. ": player has control outside")
    if not okOut then shot("johto_door_" .. name .. "_fail_out") end
    return okIn and okOut
end

-- Presses A `n` times with a pause: talks, and answers YES to any question.
function mash(n, gap)
    for _ = 1, n do hold(KEY.A, 4); wait(gap or 40) end
end

-- go() that never plans through the tiles in `avoid` (a list of {x, y}), such as pits.
-- lib.lua's go() has no way to be told about tiles that are walkable but unwanted.
function goavoid(tx, ty, avoid)
    local bad = {}
    for _, t in ipairs(avoid or {}) do bad[t[1] .. "," .. t[2]] = true end
    local w = emu:read32(SYM.gBackupMapLayout)
    local h = emu:read32(SYM.gBackupMapLayout + 4)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    local startMap = map()
    local function ok(x, y)
        local vx, vy = x + 7, y + 7
        if vx < 0 or vy < 0 or vx >= w or vy >= h or bad[x .. "," .. y] then return false end
        local v = emu:read16(grid + 2 * (vy * w + vx))
        return (v >> 10) & 3 == 0 and (v >> 12) ~= 1
    end
    local dirs = {{0, -1, KEY.UP}, {0, 1, KEY.DOWN}, {-1, 0, KEY.LEFT}, {1, 0, KEY.RIGHT}}
    for _ = 1, 30 do
        local sx, sy = pos()
        if sx == tx and sy == ty then return true end
        local prev, queue, head, found = {[sx .. "," .. sy] = false}, {{sx, sy}}, 1, false
        while queue[head] do
            local x, y = queue[head][1], queue[head][2]; head = head + 1
            if x == tx and y == ty then found = true; break end
            for _, d in ipairs(dirs) do
                local nx, ny = x + d[1], y + d[2]
                local k = nx .. "," .. ny
                if prev[k] == nil and ok(nx, ny) then prev[k] = {x, y, d[3]}; queue[#queue + 1] = {nx, ny} end
            end
        end
        if not found then return false end
        local path, k = {}, tx .. "," .. ty
        while prev[k] do table.insert(path, 1, prev[k][3]); k = prev[k][1] .. "," .. prev[k][2] end
        local x, y = sx, sy
        for _, key in ipairs(path) do
            for _, d in ipairs(dirs) do if d[3] == key then x, y = x + d[1], y + d[2] end end
            if not step(key) then bad[x .. "," .. y] = true; break end
            if map() ~= startMap then return false end
            local px, py = pos()
            if px ~= x or py ~= y then break end
        end
    end
    local px, py = pos()
    return px == tx and py == ty
end

-- Walks in through a door from the tile below it. True if the player ends up on `interior`.
function enter(town, dx, dy, interior)
    warp(town, dx, dy + 1)
    local ok = pushuntilmap(KEY.UP, 120) and waitmap(interior, 200)
    wait(90)
    return ok
end

-- Talks to a placeholder leader the player faces, checks the badge flag, talks again for
-- the "already have it" line. `name` labels screenshots.
function badgetalk(name, badge)
    expect(not flag(badge), name .. ": no badge before talking")
    interact()
    shot("johto_leader_" .. name .. "_1")
    local n1 = dismiss()
    expect(n1 > 0 and flag(badge), name .. ": talking gives the badge (" .. n1 .. " presses)")
    interact()
    shot("johto_leader_" .. name .. "_2")
    local n2 = dismiss()
    expect(n2 > 0 and n2 < n1, name .. ": the second talk is the short 'already have it' line (" .. n2 .. " presses)")
end

-- The metatile id at (x, y) on the current map, as the game has it now.
function metatile(x, y)
    local w = emu:read32(SYM.gBackupMapLayout)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    return emu:read16(grid + 2 * ((y + 7) * w + (x + 7))) & 0x3FF
end

-- Starts surfing from land facing water: A, then A again for YES, and waits. True if surfing.
function startsurf(dir)
    face(dir)
    for _ = 1, 8 do
        if surfing() and incontrol() then return true end
        hold(KEY.A, 4); wait(45)
    end
    wait(60)
    return surfing()
end

-- Gets out of a wild battle by choosing RUN, and waits for the overworld. Needs a lead
-- Pokemon fast enough to always escape (a high level does it). True if back in control.
function fleebattle()
    wait(300)
    for _ = 1, 40 do
        if incontrol() then return true end
        hold(KEY.B, 4); wait(20)
        hold(KEY.RIGHT, 4); wait(6); hold(KEY.DOWN, 4); wait(6)
        hold(KEY.A, 4); wait(60)
    end
    return incontrol()
end
