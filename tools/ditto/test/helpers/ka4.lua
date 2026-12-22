-- Helpers for the area 4 tests (tests/ka4_*.lua: Rock Tunnel, Lavender, Celadon, Erika).
-- Every helper file is loaded into every test, so these all start with "ka4".

-- How many of an item the player has, over every bag pocket (Items, Key Items, Poke
-- Balls, TMs and HMs, Berries). Quantities are XORed with the save's encryption key.
function ka4Count(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for _, p in ipairs({{0x560, 30}, {0x5D8, 30}, {0x650, 16}, {0x690, 64}, {0x790, 46}}) do
        for i = 0, p[2] - 1 do
            local a = sb1 + p[1] + i * 4
            if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
        end
    end
    return n
end

-- The beaten flag of a Kanto trainer, by constant name.
function ka4Flag(name) return ktrFlag(ktrId(name)) end

-- Waits for a battle to start (up to n frames), then wins it with the lead's first move.
-- True once the player has control back on the overworld.
function ka4Fight(n)
    for _ = 1, (n or 600) do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(12)
    end
    if not ktrInBattle() then return false end
    return ktrWinBattle(900) -- returns as soon as it is won; leaders that switch and stall take longer
end

-- Party slot i (1-based): species number and level, or nil. As ktrEnemy().
local ka4GrowthPos = {
    0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3,
}
function ka4PartyMon(i)
    local p = sym("gPlayerParty") + (i - 1) * 100
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    if personality == 0 and otId == 0 then return nil end
    local key = personality ~ otId
    local g = ka4GrowthPos[(personality % 24) + 1]
    local species = (emu:read32(p + 0x20 + g * 12) ~ key) & 0xFFFF
    if species == 0 then return nil end
    return species, emu:read8(p + 0x54)
end

-- The player's coins (SaveBlock1 0x494, XORed with the low half of the encryption key).
function ka4Coins()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    return emu:read16(sb1 + 0x494) ~ key
end

-- A strong lead for battles: level 100, so every fight is won with its first move.
function ka4Lead(species, move, ...)
    givemon(species, 100, move, ...)
    ktrSetBattleStyle()
end

-- Walks to (tx, ty), fighting any trainer that stops the player on the way (with the
-- lead's first move). Returns whether it arrived and how many battles were fought.
function ka4WalkFighting(tx, ty, tries)
    local fights = 0
    for _ = 1, (tries or 8) do
        if go(tx, ty, {replans = 8}) and hascontrol() then
            local x, y = pos()
            if x == tx and y == ty then return true, fights end
        end
        wait(30)
        if not hascontrol() then
            if ka4Fight() then fights = fights + 1 end
            wait(60)
        end
    end
    local x, y = pos()
    return x == tx and y == ty, fights
end

-- Sets the player's money and coins (encrypted with the save's key, as ktrMoney() reads).
function ka4SetMoney(n)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    emu:write32(sb1 + 0x490, n ~ emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC))
end
function ka4SetCoins(n)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    emu:write16(sb1 + 0x494, n ~ (emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF))
end

-- The metatile id at (x, y) on the current map (low 10 bits of the live grid value).
function ka4Metatile(x, y)
    local v = keTile(x, y)
    return v and (v & 0x3FF)
end

-- Opens a script menu (multichoice or yes/no) by pressing A, moves the cursor down n
-- times and picks. Returns false if no menu opened.
function ka4Pick(n)
    if not untilmenu() then return false end
    for _ = 1, n do press(KEY.DOWN, 1, 8) end
    hold(KEY.A, 4); wait(30)
    return true
end
