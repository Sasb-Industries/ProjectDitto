-- Helpers for the Kanto and Kanto-Johto link tests.

-- Waits up to n frames for the map to change from m0. Returns true if it did.
function waitmapchange(m0, n)
    for _ = 1, (n or 400) do
        if map() ~= m0 then wait(90); return true end
        wait(1)
    end
    return false
end

-- True if the player has control (a mailbox command is taken at once).
function incontrol()
    return dismiss(0) == 0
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
    return ok and at(interior) and incontrol()
end

-- Leaves an interior by its south exit mat: walks to (x, y) and presses down.
function leavesouth(x, y)
    if x then go(x, y) end
    return pushwarp(KEY.DOWN)
end

-- Answers YES at a yes/no box (A) and then dismisses the rest with B.
function yes() press(KEY.A, 1, 40) end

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

-- How many of an item are in the TM/HM pocket (SaveBlock1 0x690, 64 slots; quantities
-- are XORed with the low half of SaveBlock2's encryption key at 0xAC).
function hmcount(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for i = 0, 63 do
        local a = sb1 + 0x690 + i * 4
        if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
    end
    return n
end
