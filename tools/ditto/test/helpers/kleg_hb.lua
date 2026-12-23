-- Helpers for the Legacy late-Hoenn boss tests (tests/kleg_hb_*.lua). Names start with "klegHb".

-- Level and held item of enemy party slot i (1-6), read from RAM.
function klegHbEnemy(i)
    local p = sym("gEnemyParty") + (i - 1) * 100
    local pid, otid = emu:read32(p), emu:read32(p + 4)
    local pos = {0,0,0,0,0,0, 1,1,2,3,2,3, 1,1,2,3,2,3, 1,1,2,3,2,3}
    local growth = emu:read32(p + 32 + pos[pid % 24 + 1] * 12) ~ (pid ~ otid)
    return emu:read8(p + 0x54), growth >> 16
end

-- Starts a battle against `trainer` and checks the whole party: {species, level, item, moves}.
function klegHbParty(tag, trainer, want)
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    if not ktrStartBattle(trainer) then expect(false, tag .. ": battle started"); return end
    wait(200)
    for slot, w in ipairs(want) do
        local species = ktrEnemy(slot)
        local level, item = klegHbEnemy(slot)
        local got = kbosMoves(slot)
        expect(species == w[1], tag .. " " .. slot .. ": species " .. tostring(species))
        expect(level == w[2], tag .. " " .. slot .. ": level " .. level)
        expect(item == w[3], tag .. " " .. slot .. ": item " .. item)
        for n = 1, 4 do
            expect(got[n] == w[4][n], tag .. " " .. slot .. ": move " .. n .. " is " .. got[n])
        end
        log(string.format("%s %d: species %d level %d item %d", tag, slot, species, level, item))
    end
    if want[#want + 1] == nil and #want < 6 then
        expect(emu:read32(sym("gEnemyParty") + #want * 100) == 0, tag .. ": no more than " .. #want)
    end
    wait(300)
    shot("kleg_hb_" .. tag)
    kbaiEnd()
end

-- Plays the running battle with nothing healed or topped up: always the first move, and the next
-- Pokemon down when the lead faints. Returns the last HP seen for the first n party slots.
function klegHbFight(n, tag)
    local hp, fainted, turns = {}, 0, 0
    for i = 1, 6000 do
        if hascontrol() then break end
        for s = 1, n do
            local p = sym("gPlayerParty") + (s - 1) * 100
            hp[s] = {emu:read16(p + 0x56), emu:read16(p + 0x58)}
        end
        if emu:read16(sym("gBattleMons") + 0x28) == 0 then
            fainted = fainted + 1
            if fainted % 20 == 0 then -- "Choose a POKeMON.": RIGHT to the second slot, DOWN to a later one
                hold(KEY.B, 4); wait(40); hold(KEY.B, 4); wait(40)
                hold(KEY.RIGHT, 4); wait(16)
                for _ = 1, (fainted // 20 - 1) % (n - 1) do hold(KEY.DOWN, 4); wait(16) end
                hold(KEY.A, 4); wait(30); hold(KEY.A, 4); wait(60)
            end
        else
            fainted = 0
        end
        if i == 150 then shot("kleg_hb_" .. tag .. "_mid") end
        hold(KEY.A, 4); wait(20)
    end
    for s = 1, n do if hp[s] then log(tag .. ": party " .. s .. " HP " .. hp[s][1] .. "/" .. hp[s][2]) end end
    return hp
end
