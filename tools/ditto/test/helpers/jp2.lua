-- Helpers for tests/jp2_*.lua (the Johto comb of areas 2, 3 and 3b).

-- The scripted bad steps logged since count `from`, as "kind@x,y" (src/event_object_movement.c).
function jp2Bad(from)
    local out = {}
    for i = from, emu:read16(SYM.gDittoBadStepCount) - 1 do
        local a = SYM.gDittoBadSteps + (i % 32) * 8
        out[#out + 1] = emu:read8(a) .. "@" .. emu:read16(a + 4) .. "," .. emu:read16(a + 6)
    end
    return table.concat(out, " ")
end
