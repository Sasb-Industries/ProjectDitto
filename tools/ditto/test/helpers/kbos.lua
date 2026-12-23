-- Helpers for the boss move and Light Ball tests (tests/kbos_*.lua). Names start with "kbos".

-- Position (0-3) of the Attacks substructure for each personality % 24.
local kbosAttackPos = {}
do
    local n = 0
    local function perm(prefix, left)
        if #left == 0 then
            kbosAttackPos[n] = prefix:find("A") - 1
            n = n + 1
        end
        for i = 1, #left do perm(prefix .. left:sub(i, i), left:sub(1, i - 1) .. left:sub(i + 1)) end
    end
    perm("", "GAEM")
end

-- The four moves of enemy party slot i (1-6), decrypted from RAM.
function kbosMoves(i)
    local p = sym("gEnemyParty") + (i - 1) * 100
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    local at = p + 0x20 + kbosAttackPos[personality % 24] * 12
    local out = {}
    for w = 0, 1 do
        local v = emu:read32(at + w * 4) ~ (personality ~ otId)
        out[#out + 1] = v & 0xFFFF
        out[#out + 1] = (v >> 16) & 0xFFFF
    end
    return out
end

-- Starts a real battle against `trainer` and checks enemy slots' moves. want: {[slot] = {species, moves}}.
function kbosParty(tag, trainer, want)
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    if not ktrStartBattle(trainer) then expect(false, tag .. ": battle started"); return end
    wait(200)
    for slot, w in pairs(want) do
        local species = ktrEnemy(slot)
        local got = kbosMoves(slot)
        expect(species == w[1], tag .. ": slot " .. slot .. " species " .. tostring(species))
        for n = 1, 4 do
            expect(got[n] == w[2][n], tag .. ": slot " .. slot .. " move " .. n .. " is " .. got[n] .. ", want " .. w[2][n])
        end
        log(string.format("%s slot %d: %d %d %d %d", tag, slot, got[1], got[2], got[3], got[4]))
    end
    wait(300)
    shot("kbos_" .. tag)
    kbaiEnd()
end

-- One hit by a level 50 Pikachu (holding `item`) on a Splashing Mew with a fixed seed.
function kbosHit(move, item, seed)
    kbaiStart({{species = C.SPECIES_MEW, level = 100, moves = {C.MOVE_SPLASH}}},
        {{species = C.SPECIES_PIKACHU, level = 100, moves = {move}}}, seed)
    kbaiMenu()
    emu:write16(sym("gBattleMons") + 0x2E, item)
    -- givemon's Pokemon differ from one battle to the next, so pin the stats damage reads.
    local mons = sym("gBattleMons")
    emu:write16(mons + 2, 150); emu:write16(mons + 8, 150)
    emu:write16(mons + 0x58 + 4, 200); emu:write16(mons + 0x58 + 10, 200)
    local a, d = ksplStats(0), ksplStats(1)
    local before = kbaiMon(1, "hp")
    kbaiTurn(1, seed)
    local dealt, crit = 0, false
    for i = 1, 1200 do
        local hp = kbaiMon(1, "hp")
        if hp < before then
            dealt, crit = before - hp, emu:read8(sym("gCritMultiplier")) == 2
            break
        end
        wait(2)
        if i % 8 == 0 then hold(KEY.B, 2) end
    end
    wait(60)
    shot("kbos_hit_" .. move .. "_" .. item)
    kbaiEnd()
    return dealt, crit, a, d
end
