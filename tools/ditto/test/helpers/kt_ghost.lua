-- Helpers for the Pokemon Tower ghost tests (tests/kt_ghost_*.lua). Names start with "ktg"
-- so they cannot clash with the other helper files.

-- The first enemy Pokemon's current and maximum HP (party structs keep HP unencrypted
-- at +0x56 and +0x58).
function ktgEnemyHp()
    local p = sym("gEnemyParty")
    return emu:read16(p + 0x56), emu:read16(p + 0x58)
end

-- Paces along a row of the tower floor until a wild battle starts (up to maxSteps steps).
-- True once the battle's main loop is running.
function ktgPace(x1, x2, maxSteps)
    local dir = KEY.RIGHT
    for i = 1, (maxSteps or 300) do
        local x = pos()
        if x >= x2 then dir = KEY.LEFT elseif x <= x1 then dir = KEY.RIGHT end
        step(dir)
        if not overworld() then
            for _ = 1, 600 do
                if ktrInBattle() then return true end
                wait(1)
            end
            log("ktgPace: left the overworld at step " .. i .. " but no battle (" .. where() .. ")")
            return false
        end
    end
    log("ktgPace: no battle in " .. (maxSteps or 300) .. " steps (" .. where() .. ")")
    return false
end

-- Every address of a static function name (several .c files have a HandleInputChooseAction).
local ktgMenuFuncs
local function ktgMenuAddrs()
    if ktgMenuFuncs then return ktgMenuFuncs end
    ktgMenuFuncs = {}
    local nm = (os.getenv("DEVKITARM") or "/opt/devkitpro/devkitARM") .. "/bin/arm-none-eabi-nm"
    local f = io.popen(nm .. " " .. OUT .. "/../../pokeemerald_modern.elf")
    for line in f:lines() do
        local addr, n = line:match("^(%x+) %a (%S+)$")
        if n == "HandleInputChooseAction" then ktgMenuFuncs[tonumber(addr, 16) & ~1] = true end
    end
    f:close()
    return ktgMenuFuncs
end

-- Is the player's action menu (FIGHT / BAG / POKeMON / RUN) waiting for input?
function ktgAtMenu()
    local fn = emu:read32(sym("gBattlerControllerFuncs"))
    return ktrInBattle() and ktgMenuAddrs()[fn & ~1] == true
end

-- Presses A through the battle intro until the action menu is up. True if it got there.
function ktgToMenu(limit)
    for _ = 1, (limit or 40) do
        if ktgAtMenu() then wait(10); return true end
        if not ktrInBattle() then return false end
        hold(KEY.A, 4); wait(30)
    end
    return ktgAtMenu()
end

-- Waits (without pressing anything) until the action menu is back, up to `limit` frames.
function ktgWaitForMenu(limit)
    for _ = 1, (limit or 600) do
        if ktgAtMenu() then wait(10); return true end
        wait(1)
    end
    return false
end

-- Moves the action menu's cursor to FIGHT (it remembers the last choice).
function ktgCursorToFight()
    hold(KEY.LEFT, 4); wait(6)
    hold(KEY.UP, 4); wait(6)
end

-- Picks FIGHT and the first move. The screenshots named `shotA` and `shotB` are taken
-- a little and a lot later (the messages after the move). Waits for the menu again.
function ktgFightFirstMove(shotA, shotB)
    ktgCursorToFight()
    hold(KEY.A, 4); wait(40) -- FIGHT
    hold(KEY.A, 4)           -- first move
    wait(160)
    if shotA then shot(shotA) end -- "<mon> is too scared to move!"
    wait(290)
    if shotB then shot(shotB) end -- "GHOST: Get out...... Get out......"
    return ktgWaitForMenu(900)
end

-- Picks BAG, the POKe BALLS pocket and the first ball, and takes the screenshots named
-- `shotA` (the bag) and `shotB` (the message that follows the throw).
function ktgThrowBall(shotBag, shotThrow)
    ktgCursorToFight()
    hold(KEY.RIGHT, 4); wait(8) -- BAG is right of FIGHT
    hold(KEY.A, 4); wait(80)
    hold(KEY.RIGHT, 4); wait(30) -- the POKe BALLS pocket
    if shotBag then shot(shotBag) end
    hold(KEY.A, 4); wait(30) -- the ball
    hold(KEY.A, 4)           -- USE
    wait(480)
    if shotThrow then shot(shotThrow) end -- "It dodged the thrown BALL!"
    return ktgWaitForMenu(900)
end
