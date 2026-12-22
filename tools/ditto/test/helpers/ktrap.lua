-- Helpers for the script-trap tests (tests/ktrap_*.lua, tools/ditto/check_script_traps.py).

-- How many object events are frozen (struct ObjectEvent is 0x24 bytes, `frozen` is bit 8).
function ktrapFrozen()
    local n = 0
    for i = 0, 15 do
        local v = emu:read32(SYM.gObjectEvents + i * 0x24)
        if v & 1 ~= 0 and v & 0x100 ~= 0 then n = n + 1 end
    end
    return n
end

-- The player can act: START opens the menu (a coord event that fires every frame swallows it).
function ktrapStartMenuWorks()
    hold(KEY.START, 4); wait(40)
    local open = not hascontrol()
    shot("ktrap_menu_" .. map() .. "_" .. tostring(open))
    hold(KEY.B, 4); wait(40)
    return open and hascontrol()
end
