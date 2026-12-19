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
