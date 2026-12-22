-- Helpers for the quality-of-life tests (tests/kqol_*.lua).

-- Gives the party Pokemon in `slot` (0-based) the shiny value `value` by changing its
-- trainer ID, re-encrypting its data to match (the checksum is over the plain data).
function kqolSetShinyValue(slot, value)
    local mon = sym("gPlayerParty") + slot * 100
    local personality, old = emu:read32(mon), emu:read32(mon + 4)
    local new = (personality ~ value) & 0xFFFFFFFF
    for i = 0, 11 do
        local a = mon + 32 + i * 4
        emu:write32(a, emu:read32(a) ~ old ~ new)
    end
    emu:write32(mon + 4, new)
end

-- Opens the summary screen of the party Pokemon in `slot` (0-based).
function kqolSummary(slot)
    partymove(slot, -1)
    wait(120)
end
