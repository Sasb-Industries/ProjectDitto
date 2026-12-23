-- Legacy part 4, in battle: ILLUMINATE keeps accuracy, MAGMA ARMOR quarters WATER damage, STENCH
-- flinches about one time in ten. The player's ability is written into the battle struct.
local function mon(side) return sym("gBattleMons") + side * 0x58 end
local function setAbility(a) emu:write8(mon(0) + 0x20, a) end
local function heal()
    for side = 0, 1 do
        emu:write16(mon(side) + 0x28, emu:read16(mon(side) + 0x2C))
        for i = 0, 3 do emu:write8(mon(side) + 0x24 + i, 20) end
    end
end
local function start(enemyMove, enemy)
    expect(kbaiStart({{species = enemy, level = 50, moves = {enemyMove, enemyMove, enemyMove, enemyMove}}},
                     {{species = C.SPECIES_JOLTEON, level = 50, moves = {C.MOVE_SWIFT}}}, 7), "battle")
    expect(kbaiMenu(), "battle menu")
end
-- one turn; returns the HP the player lost
local function turn()
    heal()
    local before = emu:read16(mon(0) + 0x28)
    kbaiTurn(1)
    expect(kbaiMenu(), "back to the menu")
    return before - emu:read16(mon(0) + 0x28)
end

test(function()
    newgame()
    -- ILLUMINATE, with a control
    start(C.MOVE_SAND_ATTACK, C.SPECIES_SNORLAX)
    local acc = function() return emu:read8(mon(0) + 0x18 + 6) end
    setAbility(C.ABILITY_VOLT_ABSORB)
    turn()
    expect(acc() == 5, "accuracy fell without it: " .. acc())
    emu:write8(mon(0) + 0x18 + 6, 6)
    setAbility(C.ABILITY_ILLUMINATE)
    heal()
    kbaiTurn(1)
    wait(330)
    for i = 1, 8 do wait(45); shot("kleg_st_illuminate_" .. i) end
    expect(kbaiMenu(), "menu")
    expect(acc() == 6, "ILLUMINATE kept accuracy: " .. acc())
    kbaiEnd()

    -- MAGMA ARMOR
    start(C.MOVE_WATER_GUN, C.SPECIES_BLASTOISE)
    local function average(ability)
        local sum = 0
        for _ = 1, 8 do setAbility(ability); sum = sum + turn() end
        return sum / 8
    end
    local plain, armored = average(C.ABILITY_VOLT_ABSORB), average(C.ABILITY_MAGMA_ARMOR)
    log("water damage " .. plain .. " / " .. armored)
    expect(armored > 0 and armored / plain > 0.18 and armored / plain < 0.36, "a quarter: " .. armored / plain)
    kbaiEnd()

    -- STENCH: the slow SNORLAX flinches when the player's SWIFT has STENCH
    start(C.MOVE_SWIFT, C.SPECIES_SNORLAX)
    local function flinches(ability, n)
        local count = 0
        for _ = 1, n do setAbility(ability); if turn() == 0 then count = count + 1 end end
        return count
    end
    local none = flinches(C.ABILITY_VOLT_ABSORB, 15)
    local stench = flinches(C.ABILITY_STENCH, 80)
    log("flinches " .. none .. " of 15 without, " .. stench .. " of 80 with STENCH")
    expect(none == 0, "no flinch without STENCH: " .. none)
    expect(stench >= 2 and stench <= 18, "about one in ten: " .. stench)
end)
