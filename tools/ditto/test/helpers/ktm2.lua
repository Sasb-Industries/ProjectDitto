-- Helpers for the second round of TM and tutor tests (tests/ktm2_*.lua). Uses kitm.lua.
function ktm2Money(n)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    emu:write32(sb1 + 0x490, n ~ emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC))
end
-- A screenshot after the text has had time to print.
function ktm2Shot(name) wait(90); shot("ktm2_" .. name) end
