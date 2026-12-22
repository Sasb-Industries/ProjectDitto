-- Helpers for Fuchsia's Safari Zone (tests/ksaf_*.lua); names start with "ksaf".

local function ksafKey() return emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) end
local function ksafMoneyAddr() return emu:read32(SYM.gSaveBlock1Ptr) + 0x490 end
function ksafMoney() return emu:read32(ksafMoneyAddr()) ~ ksafKey() end
function ksafSetMoney(n) emu:write32(ksafMoneyAddr(), n ~ ksafKey()) end
function ksafBalls() return emu:read8(sym("gNumSafariBalls")) end
function ksafSteps() return emu:read16(sym("sSafariZoneStepCounter")) end
function ksafSetSteps(n) emu:write16(sym("sSafariZoneStepCounter"), n) end
function ksafInGame() return flag(C.FLAG_SYS_SAFARI_MODE) end

-- A lead strong enough that REPEL holds, money, and the player two steps below the counter.
function ksafReady(money)
    newgame()
    SYM_BCF = sym("gBattlerControllerFuncs")
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_TELEPORT)
    keBeatKantoTrainers()
    ksafSetMoney(money or 1000)
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4)
end

-- From (4,4): one step up onto the counter, then A through the talk (the box's default is YES).
function ksafEnter(tag)
    walk(KEY.UP, 1)
    for i = 1, 40 do
        if at(C.MAP_SAFARI_ZONE_CENTER) then break end
        wait(60)
        if tag and i <= 4 then shot(tag .. "_" .. i) end
        hold(KEY.A, 4); wait(20)
    end
    wait(150)
    return at(C.MAP_SAFARI_ZONE_CENTER)
end

-- Paces in the grass south-west of the start until a battle begins. True once its menu is up.
function ksafEncounter(mapConst, gx, gy)
    mapConst, gx, gy = mapConst or C.MAP_SAFARI_ZONE_CENTER, gx or 22, gy or 26
    if not at(mapConst) then return false end
    local _, y = pos()
    if y ~= gy then go(gx, gy, {replans = 60}) end
    for _ = 1, 200 do
        local x = pos()
        emu:setKeys(x >= gx and KEY.LEFT or KEY.RIGHT); wait(16); emu:setKeys(0); wait(6)
        if not hascontrol() then return kitmWaitBattleMenu(1500) end
    end
    return false
end

function ksafFoe() return sym("gBattleMons") + 0x58 end
function ksafStruct(off) return emu:read8(emu:read32(sym("gBattleStruct")) + off) end
function ksafSetStruct(off, v) emu:write8(emu:read32(sym("gBattleStruct")) + off, v) end
KSAF_ROCK, KSAF_BAIT, KSAF_ESCAPE, KSAF_CATCH = 121, 122, 123, 124

-- The action menu: 1 BALL, 2 BAIT, 3 ROCK, 4 RUN.
function ksafPick(n)
    press(KEY.UP, 1, 8); press(KEY.LEFT, 1, 8)
    if n == 2 or n == 4 then press(KEY.RIGHT, 1, 12) end
    if n >= 3 then press(KEY.DOWN, 1, 12) end
    hold(KEY.A, 4); wait(30)
end

KSAF_SEEN = ""
-- The battle message on screen, letters only.
function ksafBattleText()
    local p, s = sym("gDisplayedStringBattle"), {}
    for i = 0, 199 do
        local c = emu:read8(p + i)
        if c == 0xFF then break end
        if c >= 0xBB and c <= 0xD4 then s[#s + 1] = string.char(65 + c - 0xBB)
        elseif c >= 0xD5 and c <= 0xEE then s[#s + 1] = string.char(97 + c - 0xD5)
        else s[#s + 1] = " " end
    end
    return table.concat(s)
end

-- B through messages until the battle menu is back (true) or the field is (false).
function ksafAfterAction()
    local last = ""
    for _ = 1, 300 do
        wait(1)
        local t = ksafBattleText()
        if t ~= last then KSAF_SEEN = KSAF_SEEN .. "|" .. t; last = t end
    end
    for _ = 1, 80 do
        local fn = emu:read32(sym("gBattlerControllerFuncs")) & ~1
        for _, a in ipairs(kitmSymAll("HandleInputChooseAction")) do if fn == a then wait(20); return true end end
        if hascontrol() then return false end
        hold(KEY.B, 4); wait(30)
    end
    return false
end

-- Runs, and waits for the field.
function ksafRun()
    ksafPick(4)
    for _ = 1, 40 do
        wait(30)
        if hascontrol() then return true end
        hold(KEY.B, 4)
    end
    return false
end

-- A through whatever is showing until control is back at the entrance.
function ksafFinishAtEntrance(tag)
    for i = 1, 60 do
        wait(60)
        if at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE) then
            wait(150)
            if hascontrol() then
                wait(100)
                if hascontrol() then return true end
            end
        end
        if tag then shot(tag .. "_" .. i) end
        hold(KEY.A, 4); wait(10)
    end
    return false
end
