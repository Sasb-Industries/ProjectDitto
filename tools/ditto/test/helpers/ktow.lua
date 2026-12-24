-- Helpers for the Trainer Tower tests (tests/ktow_*.lua). Names start with "ktow". They lean on
-- helpers/kanto_trainers.lua (ktr*) and helpers/kanto.lua.

-- SaveBlock1's dittoTower (the last 24 bytes): best times, timer, mode, floors, state bits.
function ktowSave()
    local p = emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestTowerOffset"))
    local bits = emu:read8(p + 22)
    return {
        best = {emu:read32(p), emu:read32(p + 4), emu:read32(p + 8), emu:read32(p + 12)},
        timer = emu:read32(p + 16), mode = emu:read8(p + 20), floors = emu:read8(p + 21),
        active = bits & 1 ~= 0, spoke = bits & 2 ~= 0,
    }
end

local ktowFloors = {
    C.MAP_TRAINER_TOWER_1F, C.MAP_TRAINER_TOWER_2F, C.MAP_TRAINER_TOWER_3F, C.MAP_TRAINER_TOWER_4F,
    C.MAP_TRAINER_TOWER_5F, C.MAP_TRAINER_TOWER_6F, C.MAP_TRAINER_TOWER_7F, C.MAP_TRAINER_TOWER_8F,
}

function ktowStart()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_DRAGON_CLAW, C.MOVE_EARTHQUAKE, C.MOVE_AERIAL_ACE, C.MOVE_CRUNCH)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_KYOGRE, 100, C.MOVE_SURF, C.MOVE_ICE_BEAM)
    givemon(C.SPECIES_GROUDON, 100, C.MOVE_EARTHQUAKE, C.MOVE_ROCK_SLIDE)
    givemon(C.SPECIES_METAGROSS, 100, C.MOVE_METEOR_MASH, C.MOVE_EARTHQUAKE)
    givemon(C.SPECIES_SALAMENCE, 100, C.MOVE_DRAGON_CLAW, C.MOVE_AERIAL_ACE)
    ktrSetBattleStyle()
end

-- Presses A until the player has control (text and menus: A takes the first choice).
function ktowAdvance(limit)
    for _ = 1, (limit or 60) do
        wait(40)
        if hascontrol() or ktrInBattle() then return end
        hold(KEY.A, 4)
    end
end

local function ktowMenuUp()
    local f = sym("Task_HandleMultichoiceInput") | 1
    for i = 0, 15 do
        local t = sym("gTasks") + i * 40
        if emu:read8(t + 4) == 1 and emu:read32(t) == f then return true end
    end
    return false
end

-- Presses A through the text until a list is on screen.
local function ktowToMenu()
    for _ = 1, 20 do
        for _ = 1, 20 do
            wait(10)
            if ktowMenuUp() then wait(20); return true end
        end
        hold(KEY.A, 4)
    end
    return false
end

-- From the lobby's door, up to the counter and into a challenge (0 SINGLE, 1 DOUBLE, ...).
function ktowEnter(mode)
    warp(C.MAP_TRAINER_TOWER_LOBBY, 9, 9)
    walk(KEY.UP, 2)
    wait(60)
    shot("ktow_counter")
    expect(ktowToMenu(), "the YES / NO / INFO list")
    hold(KEY.A, 4)
    for _ = 1, 60 do wait(2); if not ktowMenuUp() then break end end
    expect(ktowToMenu(), "the list of challenges")
    shot("ktow_mode_menu")
    for _ = 1, mode do press(KEY.DOWN, 1, 12) end
    hold(KEY.A, 4)
    ktowAdvance()
end

function ktowUpFromLobby()
    go(9, 2)
    pushwarp(KEY.RIGHT, 90); wait(120)
end

-- Fights until the script lets go of the player. A takes move and target; with no damage for a
-- while the other move is tried.
function ktowFight(limit)
    ktowSawMusic = false
    for i = 1, (limit or 4000) do
        if ktrInBattle() and kmusIs(C.MUS_RG_VS_TRAINER) then ktowSawMusic = true end
        if not ktrInBattle() and hascontrol() then return true end
        -- the next Pokemon after a faint: move down the party until one is taken
        -- (in a double battle slot 2 is the partner already out)
        if (emu:read32(sym("gMain") + 4) & ~1) == (sym("CB2_UpdatePartyMenu") & ~1) then
            local first = (emu:read32(sym("gBattleTypeFlags")) & 1 == 1) and 2 or 1
            for i = first, 5 do
                if emu:read16(sym("gPlayerParty") + i * 100 + 0x56) > 0 then
                    wait(20); emu:write8(sym("gPartyMenu") + 9, i); break
                end
            end
        end
        if ktrInBattle() then emu:write16(sym("gDisableStructs") + 4, 0); ktrNoTorment() end
        -- keep the fight going: PP topped up, FIGHT under the cursor, and the move changed now
        -- and then in case the first does nothing
        if ktrInBattle() then
            for b = 0, 3 do
                -- the player's side stays on its feet: the climb is under test, not the fights
                local mon = sym("gBattleMons") + b * 0x58
                if b % 2 == 0 and emu:read16(mon + 0x28) > 0 then
                    emu:write16(mon + 0x28, emu:read16(mon + 0x2C)); emu:write32(mon + 0x4C, 0)
                    for m = 0, 3 do emu:write8(mon + 0x24 + m, 5) end
                elseif b % 2 == 1 and i % 300 == 0 and emu:read16(mon + 0x28) > 1 then
                    emu:write16(mon + 0x28, 1) -- a foe that heals itself for ever
                end
                emu:write8(sym("gActionSelectionCursor") + b, 0)
                emu:write8(sym("gMoveSelectionCursor") + b, (i // 80) % 2)
            end
        end
        hold(KEY.A, 4); wait(16)
    end
    ktowStuck = (ktowStuck or 0) + 1
    shot("ktow_stuck_" .. ktowStuck)
    log(string.format("fight not over; %s cb2 %x cb1 %x outcome %d flags %x script %x", where(), emu:read32(sym("gMain") + 4), emu:read32(sym("gMain")), emu:read8(sym("gBattleOutcome")), emu:read32(sym("gBattleTypeFlags")), emu:read32(sym("sGlobalScriptContext") + 8)))
    return false
end

-- Walks onto the floor's trigger and waits for the battle to begin.
function ktowChallenge(x, y)
    go(x, y)
    for _ = 1, 100 do
        if ktrInBattle() then return true end
        wait(30); hold(KEY.A, 4)
    end
    return ktrInBattle()
end

-- Up the stairs at the far side of a floor.
function ktowStairs()
    local m = map()
    for _, key in ipairs({KEY.LEFT, KEY.RIGHT}) do
        go(15, 6)
        if map() == m then pushwarp(key, 90) end
        if map() ~= m then break end
    end
    wait(120)
end

function ktowFloor(n) return ktowFloors[n] end

-- A real save from the START menu, a reset and CONTINUE.
function ktowSaveContinue()
    local counter = emu:read32(sym("gSaveCounter"))
    hold(KEY.START, 4); wait(40)
    local list, n = sym("sCurrentStartMenuActions"), emu:read8(sym("sNumStartMenuActions"))
    local cur, want = emu:read8(sym("sStartMenuCursorPos")), nil
    for i = 0, n - 1 do if emu:read8(list + i) == 5 then want = i end end -- MENU_ACTION_SAVE
    expect(want ~= nil, "SAVE is in the START menu")
    press(KEY.DOWN, (want - cur) % n)
    hold(KEY.A, 4)
    for _ = 1, 30 do
        wait(100)
        if emu:read32(sym("gSaveCounter")) ~= counter then break end
        press(KEY.UP, 1, 8); hold(KEY.A, 4)
    end
    expect(emu:read32(sym("gSaveCounter")) ~= counter, "the game saved")
    wait(240)
    for _ = 1, 12 do
        if hascontrol() then break end
        hold(KEY.B, 4); wait(60)
    end
    wait(120)
    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset(); wait(60)
    local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end
    for _ = 1, 40 do
        if cb2() == (sym("CB2_MainMenu") & ~1) then break end
        hold(KEY.START, 4); wait(40)
    end
    wait(90); hold(KEY.A, 4)
    for _ = 1, 90 do
        wait(10)
        if cb2() == (sym("CB2_Overworld") & ~1) then break end
    end
    for _ = 1, 120 do if hascontrol() then break end; wait(10) end
    wait(30)
end

function ktowHP(i) return emu:read16(sym("gPlayerParty") + i * 100 + 0x56) end
function ktowMaxHP(i) return emu:read16(sym("gPlayerParty") + i * 100 + 0x58) end

-- Experience of party slot i (0-based), from the encrypted Growth substruct.
local ktowGrowth = {0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3}
function ktowExp()
    local t = {}
    for i = 0, 5 do
        local p = sym("gPlayerParty") + i * 100
        local personality, otId = emu:read32(p), emu:read32(p + 4)
        local g = ktowGrowth[(personality % 24) + 1]
        t[#t + 1] = personality == 0 and 0 or (emu:read32(p + 0x20 + g * 12 + 4) ~ (personality ~ otId))
    end
    return table.concat(t, ",")
end

local function ktowLayoutIsDouble()
    local id = emu:read16(emu:read32(SYM.gSaveBlock1Ptr) + 0x32)
    for line in io.lines(OUT .. "/../../include/constants/layouts.h") do
        local n, v = line:match("^#define (LAYOUT_TRAINER_TOWER_%dF_DOUBLES)%s+(%d+)")
        if n and tonumber(v) == id then return true end
    end
    return false
end

-- A whole challenge to the roof, the owner's prize and the time on the board.
function ktowFullClimb(mode, name, prize, prizeFlag)
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_RAYQUAZA, 90, C.MOVE_DRAGON_CLAW, C.MOVE_EARTHQUAKE, C.MOVE_AERIAL_ACE, C.MOVE_CRUNCH)
    givemon(C.SPECIES_MEWTWO, 90, C.MOVE_PSYCHIC, C.MOVE_BRICK_BREAK, C.MOVE_THUNDERBOLT, C.MOVE_FLAMETHROWER)
    givemon(C.SPECIES_KYOGRE, 90, C.MOVE_SURF, C.MOVE_ICE_BEAM, C.MOVE_THUNDERBOLT)
    givemon(C.SPECIES_GROUDON, 90, C.MOVE_EARTHQUAKE, C.MOVE_ROCK_SLIDE, C.MOVE_FIRE_BLAST)
    givemon(C.SPECIES_METAGROSS, 90, C.MOVE_METEOR_MASH, C.MOVE_EARTHQUAKE, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_SALAMENCE, 90, C.MOVE_DRAGON_CLAW, C.MOVE_AERIAL_ACE, C.MOVE_FLAMETHROWER)
    ktrSetBattleStyle()
    local exp, money = ktowExp(), ktrMoney()
    ktowEnter(mode)
    expect(ktowSave().active and ktowSave().mode == mode, name .. " has begun")
    ktowUpFromLobby()
    local doubles = 0
    for n = 1, 8 do
        expect(at(ktowFloor(n)), "floor " .. n .. " (" .. where() .. ")")
        local d = ktowLayoutIsDouble()
        if d then doubles = doubles + 1 end
        expect(ktowChallenge(d and 9 or 10, 13), "floor " .. n .. " battles")
        expect((emu:read32(sym("gBattleTypeFlags")) & 1 == 1) == d, "floor " .. n .. " battle kind, double " .. tostring(d))
        expect(ktowFight(), "floor " .. n .. " won")
        expect(ktowSawMusic, "floor " .. n .. " plays MUS_RG_VS_TRAINER")
        expect(ktowExp() == exp, "floor " .. n .. " gives no exp: " .. ktowExp())
        expect(ktowSave().floors == n, "floors cleared " .. ktowSave().floors)
        shot("ktow_" .. name .. "_floor" .. n)
        ktowStairs()
    end
    log(name .. " double floors " .. doubles)
    expect(at(C.MAP_TRAINER_TOWER_ROOF), "the roof (" .. where() .. ")")
    go(9, 8); face(KEY.UP); interact()
    for _ = 1, 30 do
        wait(150)
        if hascontrol() then break end
        hold(KEY.A, 4)
    end
    local s = ktowSave()
    expect(flag(prizeFlag) and ja2Count(prize) == 1, name .. " prize")
    expect(s.best[mode + 1] == s.timer and s.timer > 600, name .. " time is the record: " .. s.timer)
    expect(ktrMoney() == money, "no money won")
    warp(C.MAP_TRAINER_TOWER_LOBBY, 8, 11)
    face(KEY.UP); interact(); wait(60)
    shot("ktow_" .. name .. "_board")
    hold(KEY.A, 4); wait(60)
    expect(hascontrol(), "the board closes")
    return doubles
end
