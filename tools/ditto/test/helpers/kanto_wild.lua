-- Helpers for the Kanto wild-encounter test (tests/kanto_wild.lua). Names start with
-- "kwild" so they cannot clash with the other helper files.

local kwildRepo = OUT .. "/../.."

-- Species name -> number, read from the game's own header.
local kwildIds
function kwildSpeciesIds()
    if kwildIds then return kwildIds end
    kwildIds = {}
    for line in io.lines(kwildRepo .. "/include/constants/species.h") do
        local name, n = line:match("^#define (SPECIES_[%w_]+) (%d+)%s*$")
        if name then kwildIds[name] = tonumber(n) end
    end
    return kwildIds
end

-- The slots of one table in src/data/wild_encounters.json, e.g. ("gKanto_Route1",
-- "land_mons"): a list of {species = number, name = "SPECIES_X", min = n, max = n}.
-- Relies on the file's fixed layout (one key per line), which the importer keeps.
function kwildTable(label, kind)
    local ids = kwildSpeciesIds()
    local slots, inEntry, inTable, cur = {}, false, false, {}
    for line in io.lines(kwildRepo .. "/src/data/wild_encounters.json") do
        local bl = line:match('"base_label": "([%w_]+)"')
        if bl then inEntry = (bl == label); inTable = false end
        if inEntry then
            if line:match('"' .. kind .. '": {') then inTable = true
            elseif line:match('"[%w_]+_mons[%w_]*": {') then inTable = false end
            if inTable then
                local k, v = line:match('"(%a+_level)": (%d+)')
                if k == "min_level" then cur.min = tonumber(v) end
                if k == "max_level" then cur.max = tonumber(v) end
                local sp = line:match('"species": "(SPECIES_[%w_]+)"')
                if sp then
                    cur.name, cur.species = sp, ids[sp]
                    slots[#slots + 1] = cur
                    cur = {}
                end
            end
        end
    end
    return slots
end

-- The first enemy Pokemon's species and level, from gEnemyParty. Species sits in the
-- encrypted Growth substruct: the 48 secure bytes at +0x20 are XORed with
-- personality ^ otId, and personality % 24 picks the substruct order. Level is at +0x54.
local kwildGrowthPos = {
    0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3,
}
function kwildEnemy()
    local p = sym("gEnemyParty")
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    local key = personality ~ otId
    local g = kwildGrowthPos[(personality % 24) + 1]
    local word = emu:read32(p + 0x20 + g * 12) ~ key
    return word & 0xFFFF, emu:read8(p + 0x54)
end

function kwildInBattle()
    return (emu:read32(SYM.gMain + 4) & ~1) == (sym("BattleMainCB2") & ~1)
end

-- Paces between two tiles in a row (walking, or surfing if already surfing) until a wild
-- battle starts, up to `maxSteps` steps. True once the battle's main loop is running.
function kwildPace(x1, x2, maxSteps)
    local dir = KEY.RIGHT
    for _ = 1, (maxSteps or 400) do
        local x = pos()
        if x >= x2 then dir = KEY.LEFT elseif x <= x1 then dir = KEY.RIGHT end
        step(dir)
        if not overworld() then
            for _ = 1, 600 do
                if kwildInBattle() then return true end
                wait(1)
            end
            return kwildInBattle()
        end
    end
    return false
end

-- Whether the enemy fits a table: its species is in one of the slots and its level lies
-- inside that species' slot range. Returns ok, and a description for the log.
function kwildFits(slots, species, level)
    local names = {}
    for _, s in ipairs(slots) do
        names[#names + 1] = s.name:sub(9) .. " " .. s.min .. "-" .. s.max
        if s.species == species and level >= s.min and level <= s.max then
            return true, "species " .. species .. " level " .. level
        end
    end
    return false, "species " .. species .. " level " .. level .. " not in {" .. table.concat(names, ", ") .. "}"
end
