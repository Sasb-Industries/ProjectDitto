-- Helpers for the Johto area 6 tests (tests/ja6_*.lua: Mahogany, the Rocket base, Lake of Rage).
-- Every helper file is loaded into every test, so every name here starts with "ja6".

-- Whether enemy party slot 1 is shiny (the shiny value of its personality and the player's id).
function ja6EnemyShiny()
    local p = sym("gEnemyParty")
    local pers, otid = emu:read32(p), emu:read32(p + 4)
    local v = ((otid >> 16) ~ (otid & 0xFFFF) ~ (pers >> 16) ~ (pers & 0xFFFF)) & 0xFFFF
    return v < 8
end

-- Presses A until `cond()` is true or `n` presses are used. Returns the presses used.
function ja6PressUntil(cond, n, gap)
    for i = 1, (n or 60) do
        if cond() then return i - 1 end
        hold(KEY.A, 4); wait(gap or 30)
    end
    return n or 60
end

-- Frames-limited wait for a condition.
function ja6WaitFor(cond, frames)
    for _ = 1, (frames or 300) do
        if cond() then return true end
        wait(1)
    end
    return cond()
end

-- Money, set and read (the save's encryption key is applied).
function ja6SetMoney(n)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    emu:write32(sb1 + 0x490, n ~ emu:read32(sb2 + 0xAC))
end

-- A strong, safe party lead for story fights.
function ja6Lead()
    ka5Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
end
