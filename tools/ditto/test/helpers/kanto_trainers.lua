-- Helpers for the Kanto trainer test (tests/kanto_trainers.lua). Names start with "ktr"
-- so they cannot clash with the other helper files.

local ktrRepo = OUT .. "/../.."

-- A trainer constant's id, read from the generated header.
function ktrId(name)
    for line in io.lines(ktrRepo .. "/include/constants/opponents_kanto.h") do
        local n, v = line:match("^#define (TRAINER_[%w_]+)%s+(%d+)")
        if n == name then return tonumber(v) end
    end
    error("no trainer " .. name)
end

-- TRAINER_FLAG(id) from include/constants/flags.h: Kanto's ids (864 and up) use the
-- second trainer-flag range at 0x960.
function ktrFlag(id)
    if id < 864 then return 0x500 + id end
    return 0x960 + id - 864
end

-- A trainer's generated data: class, name and party ({species = "SPECIES_X", lvl = n}),
-- read from src/data/trainers_kanto.h and src/data/trainer_parties_kanto.h.
function ktrData(name)
    local t, cur = {}, false
    for line in io.lines(ktrRepo .. "/src/data/trainers_kanto.h") do
        if line:match("^%s*%[" .. name .. "%]") then cur = true
        elseif cur then
            t.class = t.class or line:match("%.trainerClass = (TRAINER_CLASS_[%w_]+)")
            t.name = t.name or line:match('%.trainerName = _%("([^"]*)"%)')
            local p = line:match("%.party = %u[%u_]+%((sParty_[%w_]+)%)")
            if p then t.partyLabel = p; break end
        end
    end
    if not t.partyLabel then error("no trainer data for " .. name) end
    t.party, cur = {}, false
    local mon
    for line in io.lines(ktrRepo .. "/src/data/trainer_parties_kanto.h") do
        if line:match(" " .. t.partyLabel .. "%[%] = {") then cur = true
        elseif cur then
            if line:match("^};") then break end
            local l = line:match("%.lvl = (%d+)")
            if l then mon = {lvl = tonumber(l)}; t.party[#t.party + 1] = mon end
            local s = line:match("%.species = (SPECIES_[%w_]+)")
            if s then mon.species = s end
        end
    end
    return t
end

-- Species number of a SPECIES_ name, from the game's header.
local ktrSpecies
function ktrSpeciesId(name)
    if not ktrSpecies then
        ktrSpecies = {}
        for line in io.lines(ktrRepo .. "/include/constants/species.h") do
            local n, v = line:match("^#define (SPECIES_[%w_]+) (%d+)%s*$")
            if n then ktrSpecies[n] = tonumber(v) end
        end
    end
    return ktrSpecies[name]
end

-- Enemy party slot i (1-based): species number and level, or nil for an empty slot.
-- As kwildEnemy() in kanto_wild.lua: species is in the encrypted Growth substruct.
local ktrGrowthPos = {
    0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3,
}
function ktrEnemy(i)
    local p = sym("gEnemyParty") + (i - 1) * 100
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    if personality == 0 and otId == 0 then return nil end
    local key = personality ~ otId
    local g = ktrGrowthPos[(personality % 24) + 1]
    local species = (emu:read32(p + 0x20 + g * 12) ~ key) & 0xFFFF
    if species == 0 then return nil end
    return species, emu:read8(p + 0x54)
end

function ktrInBattle()
    return (emu:read32(SYM.gMain + 4) & ~1) == (sym("BattleMainCB2") & ~1)
end

-- The player's money, decrypted with the save's encryption key.
function ktrMoney()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    return emu:read32(sb1 + 0x490) ~ emu:read32(sb2 + 0xAC)
end

-- Battle style SET, so winning never stops on "Will you change Pokemon?".
function ktrSetBattleStyle()
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    emu:write8(sb2 + 0x15, emu:read8(sb2 + 0x15) | 2)
end

-- Starts a trainer battle the way an NPC's `trainerbattle_no_intro` would, with no NPC:
-- writes a small event script into gBlockSendBuffer (only used by link play) and points
-- the global script context at it, as ScriptContext_SetupScript() does.
--     lockall; trainerbattle_no_intro <id>, <defeat text>; releaseall; end
-- The trainerbattle command saves the address after itself as the post-battle script,
-- so releaseall/end run when the battle is over.
function ktrStartBattle(id)
    local buf = sym("gBlockSendBuffer") + 0x40
    local text = buf + 0x20
    local bytes = {0x69, 0x5C, 3, -- TRAINER_BATTLE_SINGLE_NO_INTRO_TEXT
                   id & 0xFF, id >> 8, 0, 0,
                   text & 0xFF, (text >> 8) & 0xFF, (text >> 16) & 0xFF, text >> 24,
                   0x6B, 0x02}
    for i, b in ipairs(bytes) do emu:write8(buf + i - 1, b) end
    -- "OK!" then end of string
    for i, b in ipairs({0xC9, 0xC5, 0xAB, 0xFF}) do emu:write8(text + i - 1, b) end
    -- struct ScriptContext: stackDepth, mode, comparisonResult, nativePtr @4, scriptPtr @8,
    -- stack[20] @12, cmdTable @92, cmdTableEnd @96, data[4] @100
    local ctx = sym("sGlobalScriptContext")
    for o = 0, 115, 4 do emu:write32(ctx + o, 0) end
    emu:write8(ctx + 1, 1) -- SCRIPT_MODE_BYTECODE
    emu:write32(ctx + 8, buf)
    emu:write32(ctx + 92, sym("gScriptCmdTable"))
    emu:write32(ctx + 96, sym("gScriptCmdTableEnd"))
    emu:write8(sym("sLockFieldControls"), 1)
    emu:write8(sym("sGlobalScriptContextStatus"), 0) -- CONTEXT_RUNNING
    for _ = 1, 600 do
        if ktrInBattle() then return true end
        wait(1)
    end
    return false
end

-- Only the first move is ever picked, and Torment refuses the same move twice in a row.
function ktrNoTorment()
    local st = sym("gBattleMons") + 0x50
    emu:write32(st, emu:read32(st) & 0x7FFFFFFF)
end

-- Wins a battle by picking the lead's first move every turn and clearing every message
-- with A. True once the player has control back on the overworld.
function ktrWinBattle(limit)
    for _ = 1, (limit or 200) do
        if not ktrInBattle() and hascontrol() then return true end
        -- only A is pressed, so a disabled first move would be picked for ever
        if ktrInBattle() then emu:write16(sym("gDisableStructs") + 4, 0); ktrNoTorment() end
        hold(KEY.A, 4); wait(16)
    end
    return false
end
