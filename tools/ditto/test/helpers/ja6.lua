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

-- Mashes A through a scripted scene (no mailbox calls, which wait for player control), winning any
-- battle that starts. Returns how many battles were fought. `n` is the number of A presses.
function ja6Mash(n)
    local battles, choosing = 0, false
    local menu = sym("CB2_UpdatePartyMenu") & ~1
    for _ = 1, n do
        if ktrInBattle() then
            if not choosing then
                battles = battles + 1
                local sp, lvl = ktrEnemy(1)
                log("battle " .. battles .. ": species " .. tostring(sp) .. " Lv" .. tostring(lvl))
                wait(120)
            end
            choosing = false
            while ktrInBattle() do
                -- keep the lead's first move usable (gBattleMons[0].pp[0], offset 0x24): long fights run it dry
                emu:write8(sym("gBattleMons") + 0x24, 10)
                -- and keep the lead alive and awake (gBattleMons[0].hp 0x28, maxHP 0x2C, status1 0x4C): these
                -- tests are about the story scripts, not about winning fights
                local fainted = emu:read16(sym("gBattleMons") + 0x28) == 0
                if not fainted then
                    emu:write16(sym("gBattleMons") + 0x28, emu:read16(sym("gBattleMons") + 0x2C))
                    emu:write32(sym("gBattleMons") + 0x4C, 0)
                else -- Destiny Bond and Explosion take the lead with them: send the next one out
                    hold(KEY.DOWN, 4); wait(12)
                end
                hold(KEY.A, 4); wait(16)
            end
        elseif battles > 0 and (emu:read32(SYM.gMain + 4) & ~1) == menu then
            -- the lead fainted and the game asks who is next: the same battle goes on
            choosing = true
            hold(KEY.B, 4); wait(30); hold(KEY.DOWN, 4); wait(12)
            for _ = 1, 3 do hold(KEY.A, 4); wait(40) end
            for _ = 1, 300 do if ktrInBattle() then break end wait(1) end
        else
            hold(KEY.A, 4); wait(14)
        end
    end
    return battles
end

-- Holds a direction for `frames` frames without waiting for control (the first frames may only turn).
function ja6Hold(dir, frames)
    emu:setKeys(dir); wait(frames or 40); emu:setKeys(0); wait(10)
end

-- A strong lead for long fights: Lv 100 Mewtwo whose only move is Swift (never misses, and Dark types
-- are not immune to it as they are to Psychic). A fight's PP is topped up by ja6Mash.
function ja6Army()
    ka5Lead(C.SPECIES_MEWTWO, C.MOVE_SWIFT)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
end
