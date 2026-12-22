-- Helpers for the Seafoam Islands boulder puzzle tests (tests/ksea_*.lua).
-- Every helper file is loaded into every test, so every name here starts with "ksea".

-- A new game with Strength in the lead and the five Kanto badges Seafoam needs in FireRed's order
-- (Strength itself comes with the fifth), after walking in through Route 20 so the puzzle is reset.
function kseaStart(kbadges)
    ka7Start(kbadges or 5)
    warp(C.MAP_ROUTE20, 72, 15)
    wait(30)
end

-- The graphics id of a pushable boulder.
function kseaBoulderGfx() return hconst("constants/event_objects.h", "OBJ_EVENT_GFX_PUSHABLE_BOULDER") end

function kseaBoulderAt(x, y) return objat(x, y) == kseaBoulderGfx() end

-- Strength on or off. While it is off the player walks into boulders without moving them, so go()
-- can be used without shoving anything.
function kseaStrength(on)
    if on then setflag(C.FLAG_SYS_USE_STRENGTH) else clearflag(C.FLAG_SYS_USE_STRENGTH) end
end

local ksea_dirs = {[KEY.UP] = {0, -1}, [KEY.DOWN] = {0, 1}, [KEY.LEFT] = {-1, 0}, [KEY.RIGHT] = {1, 0}}

-- Walks to (x, y) with Strength off (so go() never shoves a boulder), turns on Strength and pushes the
-- boulder standing at (bx, by) `n` tiles in direction `dir`, or until it is gone (fell through a hole).
-- The player stays put on a push step and walks into the gap on the next, so this keeps pressing the
-- direction until the boulder has moved. Returns true if the player reached (x, y) and pushed.
function kseaPush(x, y, dir, bx, by, n)
    kseaStrength(false)
    if not go(x, y) then log("kseaPush: could not reach " .. x .. "," .. y .. " from " .. where()); return false end
    kseaStrength(true)
    local d = ksea_dirs[dir]
    for _ = 1, 80 do
        local k
        for i = 0, n do if kseaBoulderAt(bx + i * d[1], by + i * d[2]) then k = i end end
        if k == nil or k >= n then break end
        hold(dir, 14); wait(6)
    end
    wait(40)
    kseaStrength(false)
    return true
end

-- How many tiles of the current map have a current behaviour (the four *_CURRENT behaviours, 0x50-0x53).
function kseaCurrentTiles()
    local w = emu:read32(SYM.gBackupMapLayout)
    local h = emu:read32(SYM.gBackupMapLayout + 4)
    local n = 0
    for y = 0, h - 15 do
        for x = 0, w - 15 do
            local b = kbBehavior(x, y)
            if b >= 0x50 and b <= 0x53 then n = n + 1 end
        end
    end
    return n
end

-- What a player who falls in from B2F's hole at (23,9) ends up with on B4F once the current has carried them
-- and they have control again: {map, x, y, surfing}. kseaCurrentEnd() reads the same things for a player who
-- got onto B3F's current by surfing, so a test can compare the two.
function kseaCurrentEnd()
    local x, y = pos()
    return {map = map(), x = x, y = y, surfing = surfing(), control = hascontrol()}
end

function kseaFallInEnd()
    kseaStart()
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 23, 9)
    local m0 = map()
    leftmap(m0, 900)
    wait(200)
    return kseaCurrentEnd()
end
