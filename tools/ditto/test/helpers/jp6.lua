-- Helpers for the Johto comb tests of areas 6-9 (tests/jp6_*.lua).

-- Logs every active object: local id, tile, graphics id and whether it is invisible.
function jp6Objects(tag)
    local s = tag .. ":"
    for i = 0, 15 do
        local o = sym("gObjectEvents") + i * 0x24
        if emu:read8(o) & 1 ~= 0 then
            s = s .. string.format(" [%d (%d,%d) g%d%s]", emu:read8(o + 8), emu:read16(o + 0x10) - 7,
                emu:read16(o + 0x12) - 7, emu:read16(o + 4), (emu:read8(o + 1) & 32 ~= 0) and " inv" or "")
        end
    end
    log(s)
end

function jp6Bad() return emu:read16(SYM.gDittoBadStepCount) end
