-- Helpers for the Sevii Islands tests (tests/ksev_*.lua). Names start with "ksev".

-- Warps and reports where the player ended up, with a screenshot.
function ksevVisit(mapConst, x, y, name)
    warp(mapConst, x, y)
    wait(100) -- the map name pop-up is up
    expect(at(mapConst, x, y) and hascontrol(), name .. ": arrived and in control (" .. where() .. ")")
    shot("ksev_" .. name)
end

-- Current and maximum HP of the lead party Pokemon; ksevHurt sets the current HP to 1.
function ksevHP()
    local p = sym("gPlayerParty")
    return emu:read16(p + 0x56), emu:read16(p + 0x58)
end
function ksevHurt() emu:write16(sym("gPlayerParty") + 0x56, 1) end
