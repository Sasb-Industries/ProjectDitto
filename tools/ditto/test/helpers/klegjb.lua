-- Helpers for the authored Johto boss teams (tests/kleg_jb_*.lua).

-- The held item of enemy party slot i (1-6): the high half of the Growth substructure's first word.
function klegjbItem(i)
    local order, n, pos = "GAEM", 0, {}
    local function perm(prefix, left)
        if #left == 0 then pos[n] = prefix:find("G") - 1; n = n + 1 end
        for k = 1, #left do perm(prefix .. left:sub(k, k), left:sub(1, k - 1) .. left:sub(k + 1)) end
    end
    perm("", order)
    local p = sym("gEnemyParty") + (i - 1) * 100
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    return (emu:read32(p + 0x20 + pos[personality % 24] * 12) ~ (personality ~ otId)) >> 16
end

-- C only holds the constants a test or helper names literally (and items are an enum).
local klegjbItems = {SITRUS_BERRY = C.ITEM_SITRUS_BERRY, LUM_BERRY = C.ITEM_LUM_BERRY, LEFTOVERS = C.ITEM_LEFTOVERS,
                    SHARP_BEAK = C.ITEM_SHARP_BEAK, SPELL_TAG = C.ITEM_SPELL_TAG}
-- Move ids are read from the header.
local klegjbIds = {}
local function klegjbId(header, name)
    if not klegjbIds[header] then
        klegjbIds[header] = {}
        for line in io.lines(OUT .. "/../../include/constants/" .. header) do
            local n, v = line:match("^#define%s+([%w_]+)%s+(%d+)")
            if n then klegjbIds[header][n] = tonumber(v) end
        end
    end
    return klegjbIds[header][name]
end

-- Starts a battle against a Johto trainer and checks every slot:
-- want = {{species, level, item, {four moves}}, ...}, all names without their prefixes.
function klegjbParty(name, want)
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    if not ktrStartBattle(kjtId("TRAINER_JOHTO_" .. name)) then expect(false, name .. ": battle started"); return end
    wait(200)
    for i = 1, 6 do
        local species, level = ktrEnemy(i)
        local w = want[i]
        expect((species ~= nil) == (w ~= nil), name .. ": slot " .. i .. " filled or not")
        if w and species then
            local sp = ktrSpeciesId("SPECIES_" .. w[1])
            expect(species == sp and level == w[2], string.format("%s slot %d: species %d lv %d, want %s lv %d", name, i, species, level, w[1], w[2]))
            local item, moves = klegjbItem(i), kbosMoves(i)
            local wantItem = w[3] and klegjbItems[w[3]] or 0
            expect(item == wantItem, string.format("%s slot %d: item %d, want %s", name, i, item, tostring(w[3])))
            for m = 1, 4 do
                expect(moves[m] == klegjbId("moves.h", "MOVE_" .. w[4][m]), string.format("%s slot %d: move %d is %d, want %s", name, i, m, moves[m], w[4][m]))
            end
        end
    end
    wait(300)
    shot("kleg_jb_" .. name:lower())
    kbaiEnd()
end

-- Presses A until the battle is over, keeping the player's active Pokemon at full HP and PP: for
-- tests about what follows a leader fight, not the fight (the authored teams hit back).
function klegjbWin(limit)
    for _ = 1, (limit or 1500) do
        if not ktrInBattle() and hascontrol() then return true end
        if ktrInBattle() then
            local mon = sym("gBattleMons")
            if emu:read16(mon + 0x28) > 0 then emu:write16(mon + 0x28, emu:read16(mon + 0x2C)) end
            emu:write8(mon + 0x24, 10)
            emu:write16(sym("gDisableStructs") + 4, 0)
        end
        hold(KEY.A, 4); wait(16)
    end
    return false
end
