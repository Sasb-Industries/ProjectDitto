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
    givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_DRAGON_CLAW, C.MOVE_EARTHQUAKE)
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

-- From the lobby's door, up to the counter and into a challenge (0 SINGLE, 1 DOUBLE, ...).
function ktowEnter(mode)
    warp(C.MAP_TRAINER_TOWER_LOBBY, 9, 9)
    walk(KEY.UP, 2)
    wait(60)
    shot("ktow_counter")
    -- two messages, then YES / NO / INFO
    for _ = 1, 3 do wait(150); hold(KEY.A, 4) end
    wait(90)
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
    for _ = 1, (limit or 1200) do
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
