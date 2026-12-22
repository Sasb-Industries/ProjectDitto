-- Helpers for the Johto trainer tests (tests/kjt_*.lua). Names start with "kjt" so they cannot
-- clash with other helper files. They lean on helpers/kanto_trainers.lua (ktr*: ktrFlag,
-- ktrEnemy, ktrInBattle, ktrWinBattle, ktrMoney, ktrSetBattleStyle, ktrSpeciesId).
-- Johto trainers are TRAINER_JOHTO_* in include/constants/opponents_johto.h, with data in
-- src/data/trainers_johto.h and trainer_parties_johto.h.

local kjtRepo = OUT .. "/../.."

-- Every Johto trainer's id by constant name.
local kjtIds
local function kjtAll()
    if not kjtIds then
        kjtIds = {}
        for line in io.lines(kjtRepo .. "/include/constants/opponents_johto.h") do
            local n, v = line:match("^#define (TRAINER_JOHTO_[%w_]+)%s+(%d+)")
            if n then kjtIds[n] = tonumber(v) end
        end
    end
    return kjtIds
end

function kjtId(name)
    local id = kjtAll()[name]
    if not id then error("no Johto trainer " .. name) end
    return id
end

-- Marks every Johto trainer beaten, so a walk through Johto meets nobody (tests that are
-- about something else call this after newgame()).
function kjtBeatAll()
    for _, id in pairs(kjtAll()) do setflag(ktrFlag(id)) end
end

-- Marks the named Johto trainers beaten.
function kjtBeat(...)
    for _, name in ipairs({...}) do setflag(ktrFlag(kjtId(name))) end
end

-- A Johto trainer's generated data: class, name, party ({species = "SPECIES_X", lvl = n}).
function kjtData(name)
    local t, cur = {}, false
    for line in io.lines(kjtRepo .. "/src/data/trainers_johto.h") do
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
    for line in io.lines(kjtRepo .. "/src/data/trainer_parties_johto.h") do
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

-- Checks the enemy party in RAM against the generated data and the level band. `lo`, `hi`: the
-- band every Pokemon's level must lie in (for ordinary trainers, johto_levels.py's trainer band
-- less the party spread below the top).
function kjtCheckParty(name, lo, hi)
    local data = kjtData(name)
    local n = 0
    for i = 1, 6 do
        local species, level = ktrEnemy(i)
        local want = data.party[i]
        if species or want then
            n = n + 1
            expect(want and species == ktrSpeciesId(want.species) and level == want.lvl,
                string.format("%s: enemy slot %d is %s level %s (got species %s level %s)", name, i,
                    want and want.species or "empty", want and want.lvl or "-", tostring(species), tostring(level)))
            if level and lo then
                expect(level >= lo and level <= hi, string.format("%s: slot %d level %d is inside %d-%d", name, i, level, lo, hi))
            end
        end
    end
    expect(n == #data.party, name .. ": party of " .. #data.party)
    return data
end

-- Waits up to n frames for a battle to start (the trainer spots the player, walks up and talks).
-- Presses A through the intro text only while no battle has started: A inside a battle fights.
function kjtToBattle(n)
    for _ = 1, (n or 600) do
        if ktrInBattle() then return true end
        wait(8)
        if ktrInBattle() then return true end
        hold(KEY.A, 2)
    end
    return ktrInBattle()
end

-- Replaces the party with one fresh level-100 Mewtwo whose first move (the one battle helpers
-- pick) is Psychic, so a test with many battles never runs its PP down. Same mailbox protocol
-- as lib.lua's cmd() (command 7, CLEAR_PARTY).
function kjtFreshLead()
    for i = 1, 6 do emu:write16(SYM.gDittoTest + 8 + (i - 1) * 2, 0) end
    emu:write32(SYM.gDittoTest, 0xD1770E57)
    emu:write16(SYM.gDittoTest + 4, 7)
    for _ = 1, 1800 do
        wait(1)
        if emu:read16(SYM.gDittoTest + 4) == 0 then break end
    end
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
end
