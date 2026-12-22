-- Helpers for the Trainer Tower tests (tests/ktow_*.lua). Names start with "ktow". They lean on
-- helpers/kanto_trainers.lua (ktr*) and helpers/kanto.lua.

-- SaveBlock1's dittoTower (the last 24 bytes): best times, timer, mode, floors, state bits.
function ktowSave()
    local p = emu:read32(SYM.gSaveBlock1Ptr) + 14612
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
    for i = 1, (limit or 1200) do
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
        if ktrInBattle() then emu:write16(sym("gDisableStructs") + 4, 0) end
        -- a move out of PP would be picked for ever: move the cursor now and then
        if ktrInBattle() and i % 60 == 0 then press(i % 120 == 0 and KEY.DOWN or KEY.RIGHT, 1, 4) end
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
