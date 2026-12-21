-- Helpers for the Kanto spinner (arrow floor) tests. Routes and expected stops come from
-- tools/ditto/check_kanto_spinners.py --map NAME --route sx,sy tx,ty (it prints ROUTE and TRACE).

local KSPIN_KEYS = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}

-- Holds a direction until the player starts to move, lets go, then waits until the player
-- has stood still for 30 frames (a slide keeps going without the key). Returns x, y, or
-- nil if the map changed.
function kspinPress(dir)
    local x0, y0 = pos(); local m0 = map()
    emu:setKeys(dir)
    for _ = 1, 40 do
        wait(1)
        local x, y = pos()
        if x ~= x0 or y ~= y0 or map() ~= m0 then break end
    end
    emu:setKeys(0)
    local px, py = pos()
    local still = 0
    for _ = 1, 600 do
        wait(1)
        local x, y = pos()
        if map() ~= m0 then return nil end
        if x == px and y == py then still = still + 1 else still = 0; px, py = x, y end
        if still >= 30 then break end
    end
    return px, py
end

-- Plays a route string ("DDLU...") from the current position, checking each stop against
-- trace ("D:27,3 D:27,4 ..." as printed by the tool) when given. Returns true if all matched.
function kspinRoute(keys, trace, label)
    local want = {}
    if trace then for k, x, y in trace:gmatch("(%a):(%-?%d+),(%-?%d+)") do want[#want + 1] = {tonumber(x), tonumber(y)} end end
    for i = 1, #keys do
        local x, y = kspinPress(KSPIN_KEYS[keys:sub(i, i)])
        if x == nil then return false end
        local w = want[i]
        if w and (x ~= w[1] or y ~= w[2]) then
            expect(false, (label or "route") .. ": after key " .. i .. " (" .. keys:sub(i, i) .. ") expected (" .. w[1] .. "," .. w[2] .. ") got (" .. x .. "," .. y .. ")")
            return false
        end
    end
    return true
end
