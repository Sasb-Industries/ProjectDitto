-- Helpers for the Sevii Islands 4-7 tests (tests/kslt_*.lua). Names start with "kslt".

-- A new game with a strong lead and every Kanto badge.
function ksltReady(extra)
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, extra or C.MOVE_SURF, C.MOVE_ICE_BEAM, C.MOVE_STRENGTH, C.MOVE_CUT)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04) -- a field move needs its HM in the bag
    kantobadges(7)
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE05_GET)
    ktrSetBattleStyle()
end

-- Presses A until the script has finished (battles included). False if it never does.
function ksltPlay(limit)
    for _ = 1, (limit or 250) do
        if not ktrInBattle() and hascontrol() then return true end
        hold(KEY.A, 4); wait(20)
    end
    return false
end

-- Presses A until a battle starts.
function ksltToBattle()
    for _ = 1, 80 do
        if ktrInBattle() then return true end
        hold(KEY.A, 4); wait(20)
    end
    return false
end

-- Talks to whatever is in the given direction and returns the first message shown.
function ksltSay(dir)
    face(dir); interact(); wait(60)
    return keMessage()
end

-- Sets the lead's friendship to the maximum, keeping the encrypted data and checksum in step.
function ksltFriend()
    local p = sym("gPlayerParty")
    local pid, otid = emu:read32(p), emu:read32(p + 4)
    local key = pid ~ otid
    -- the growth substruct's position (of 4, 12 bytes each) for each of the 24 orders
    local pos = {0,0,0,0,0,0, 1,1,2,3,2,3, 1,1,2,3,2,3, 1,1,2,3,2,3}
    local a = p + 32 + pos[pid % 24 + 1] * 12 + 8 -- the word holding ppBonuses and friendship
    local plain = emu:read32(a) ~ key
    local new = (plain & 0xFFFF00FF) | (255 << 8)
    local sum = emu:read16(p + 28)
    sum = (sum + (new & 0xFFFF) - (plain & 0xFFFF)) & 0xFFFF
    emu:write32(a, new ~ key)
    emu:write16(p + 28, sum)
end

-- How many of a key item are held (SaveBlock1's key item pocket).
function ksltKey(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for i = 0, 52 do
        local a = sb1 + 0x5D8 + i * 4
        if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
    end
    return n
end

-- Holds a direction until a boulder moves, then lets the push finish.
function ksltPush(key)
    local function sig()
        local s = {}
        for _, o in ipairs(keObjects()) do s[#s + 1] = o.x .. "," .. o.y end
        return table.concat(s, ";")
    end
    local before = sig()
    emu:setKeys(key)
    for _ = 1, 60 do
        wait(1)
        if sig() ~= before then emu:setKeys(0); wait(45); return true end
    end
    emu:setKeys(0); wait(4)
    return false
end

-- ktrWinBattle for long teams: the lead's HP and PP are topped up every turn.
function ksltWin(limit)
    for _ = 1, (limit or 900) do
        if not ktrInBattle() and hascontrol() then return true end
        local b = sym("gBattleMons")
        if ktrInBattle() and emu:read16(b + 0x28) > 0 then
            emu:write16(b + 0x28, emu:read16(b + 0x2C))
            emu:write32(b + 0x24, 0x0F0F0F0F)
        end
        hold(KEY.A, 4); wait(16)
    end
    return false
end
