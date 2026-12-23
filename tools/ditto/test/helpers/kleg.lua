-- Helpers for the Legacy "small extras" tests (tests/kleg_ex_*.lua). Names start with "kleg".

-- Paces between x1 and x2 until a wild battle against `species` starts, running from the others.
-- Returns its level, or nil after `tries` battles. The species is logged for every battle.
function klegHunt(map_, x, y, x1, x2, species, tries)
    for i = 1, tries do
        local sp, lv = kclkEncounter(x1, x2)
        if not sp then
            warp(map_, x, y); wait(30)
        else
            log("battle " .. i .. ": species " .. sp .. " level " .. lv)
            if sp == species then return lv end
        end
    end
    return nil
end

-- As klegHunt, but stays in the battle with the wanted species.
function klegFind(x1, x2, species, tries)
    for i = 1, tries do
        setvar(C.VAR_REPEL_STEP_COUNT, 0)
        if not kwildPace(x1, x2, 300) then return nil end
        local sp, lv = kwildEnemy()
        log("battle " .. i .. ": species " .. sp .. " level " .. lv)
        wait(400)
        if sp == species then return lv end
        fleebattle()
    end
    return nil
end

-- Writes the held item of party slot i (1-based): encrypted growth substruct and checksum.
function klegHold(i, item)
    local p = sym("gPlayerParty") + (i - 1) * 100
    local pid, otid = emu:read32(p), emu:read32(p + 4)
    local key = pid ~ otid
    local pos = {0,0,0,0,0,0, 1,1,2,3,2,3, 1,1,2,3,2,3, 1,1,2,3,2,3}
    local a = p + 32 + pos[pid % 24 + 1] * 12
    local plain = emu:read32(a) ~ key
    local new = (plain & 0xFFFF) | (item << 16)
    emu:write16(p + 28, (emu:read16(p + 28) + (new >> 16) - (plain >> 16)) & 0xFFFF)
    emu:write32(a, new ~ key)
end

-- A party Pokemon's data through hook 20.
function klegData(slot, what)
    cmd(20, slot, what)
    return emu:read16(SYM.gDittoTest + 12)
end
