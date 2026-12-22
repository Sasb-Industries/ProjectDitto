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
