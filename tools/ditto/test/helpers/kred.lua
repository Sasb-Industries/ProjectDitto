-- Helpers for the Mt. Silver postgame tests (tests/kred_*.lua). Names start with "kred".

function kredShot(name) wait(60); shot("kred_" .. name) end

-- Presses A until the player is back at `mapConst` with control (credits, soft reset, title,
-- Continue). `onFrame` is called each turn. True if it got there.
function kredUntil(mapConst, x, y, onFrame)
    for _ = 1, 12000 do
        if onFrame then onFrame() end
        if map() == mapConst and (not x or at(mapConst, x, y)) and hascontrol() then return true end
        hold(KEY.A, 4); wait(24)
    end
    return false
end

-- Runs the real Hall of Fame: the HoF room's own script records the team, rolls the credits and
-- soft-resets; Continue wakes the player at home with FLAG_SYS_GAME_CLEAR saved.
function kredHallOfFame()
    pcall(warp, C.MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16)
    wait(200)
    return kredUntil(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F)
end

-- The respawn point, as map() would give it (SaveBlock1.lastHealLocation).
function kredRespawnMap()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    return emu:read8(sb1 + 0x1C) << 8 | emu:read8(sb1 + 0x1D)
end

-- Stands below Red and talks; presses A until the battle is up. True if it is.
function kredChallenge()
    pcall(warp, C.MAP_SILVER_CAVE_ROOM_3, 9, 11)
    wait(60)
    face(KEY.UP)
    interact()
    kredShot("speech")
    return kjtToBattle(300)
end

-- Fights the battle out with the lead's first move, topping up its HP and PP (the test is
-- about the scene around the battle, not the odds of winning it).
function kredWinBattle()
    local mon = sym("gBattleMons")
    local shots = 0
    for _ = 1, 3000 do
        if not ktrInBattle() then return true end
        emu:write8(mon + 0x24, 10)
        for o = 2, 10, 2 do emu:write16(mon + o, 999) end   -- one hit must not end it between top-ups
        if emu:read16(mon + 0x28) > 0 then emu:write16(mon + 0x28, emu:read16(mon + 0x2C)) end
        -- the foe to 1 HP: RED at level 100 can knock out any Pokemon between two top-ups
        if emu:read16(mon + 0x58 + 0x28) > 1 then emu:write16(mon + 0x58 + 0x28, 1) end
        hold(KEY.A, 4); wait(24)
        shots = shots + 1
        if shots == 40 then shot("kred_battle_mid") end
    end
    return false
end
