-- Helpers for the area 5 tests (tests/ka5_*.lua: Snorlax to Koga). Every helper file is
-- loaded into every test, so every name here starts with "ka5".

-- How many of an item the player has, over every bag pocket (Items, Key Items, Poke
-- Balls, TMs and HMs, Berries). Quantities are XORed with the save's encryption key.
function ka5Count(item)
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

-- A strong lead: level 100, battle style SET, so every fight is won with its first move.
function ka5Lead(species, move, ...)
    givemon(species, 100, move, ...)
    ktrSetBattleStyle()
end

-- Waits for a battle to start (up to n frames) while pressing A, then wins it with the
-- lead's first move. True once the player has control back on the overworld.
function ka5Fight(n)
    for _ = 1, (n or 900) do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(12)
    end
    if not ktrInBattle() then return false end
    return ktrWinBattle(500)
end

-- Waits for a battle to start, up to n frames, without pressing anything. True if it did.
function ka5WaitBattle(n)
    for _ = 1, (n or 900) do
        if ktrInBattle() then return true end
        wait(1)
    end
    return false
end

-- Answers a YES/NO box: waits for the text to print, then presses A (YES) or B (NO).
function ka5Answer(yes, frames)
    wait(frames or 190)
    if yes then press(KEY.A, 1, 10) else press(KEY.B, 1, 10) end
end

-- Presses A (advancing text) up to n times, stopping early when the player has control.
function ka5Advance(n)
    for _ = 1, (n or 30) do
        if hascontrol() then return true end
        hold(KEY.A, 4); wait(20)
    end
    return hascontrol()
end

-- Money, as ktrMoney(); sets it (the save's key encrypts it).
function ka5SetMoney(v)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    emu:write32(sb1 + 0x490, v ~ emu:read32(sb2 + 0xAC))
end

-- Marks the first n National Dex entries caught (and seen) in SaveBlock2's Pokedex
-- (owned[] at 0x28, seen[] at 0x5C; one bit per entry, entry 1 is bit 0 of byte 0).
function ka5SetCaught(n)
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    for b = 0, 51 do
        local bits = 0
        for k = 0, 7 do if b * 8 + k < n then bits = bits | (1 << k) end end
        emu:write8(sb2 + 0x28 + b, bits)
        emu:write8(sb2 + 0x5C + b, bits)
    end
end

-- Fast text speed (SaveBlock2 options byte 0x14, low 3 bits = 2), so pages print quickly.
function ka5FastText()
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    emu:write8(sb2 + 0x14, (emu:read8(sb2 + 0x14) & ~7) | 2)
end

-- Reads a conversation that has `pages` pages before its YES/NO box: after the first page
-- is open (call interact() or talkto() first), presses A through the pages, then answers.
function ka5PagesThenAnswer(pages, yes)
    for _ = 1, pages do
        wait(100); hold(KEY.A, 4); wait(10)
    end
    wait(100)
    if yes then hold(KEY.A, 4) else hold(KEY.B, 4) end
    wait(20)
end
