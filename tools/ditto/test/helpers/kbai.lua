-- Battle AI and weather tests (tests/kbai_*.lua). Names start with "kbai".
-- A battle here is a real trainer battle (ktrStartBattle) against TRAINER_SAWYER_1 (the full
-- ordinary AI: CHECK_BAD_MOVE, TRY_TO_FAINT, CHECK_VIABILITY, no items), whose party is then
-- overwritten in RAM with the team the test wants, before anything is sent out.

local BMON = 0x58 -- sizeof(struct BattlePokemon)

local function kbaiCopyParty(src, n)
    local out = {}
    for i = 1, n do
        out[i] = {}
        for o = 0, 99 do out[i][o] = emu:read8(src + (i - 1) * 100 + o) end
    end
    return out
end

-- Sets hp (percent of max) and status1 of a party struct in RAM.
local function kbaiPatch(base, m)
    if m.status then emu:write32(base + 0x50, m.status) end
    if m.hp then emu:write16(base + 0x56, m.hp) end
    if m.hpPct then
        emu:write16(base + 0x56, math.max(1, math.floor(emu:read16(base + 0x58) * m.hpPct / 100)))
    end
end

local function kbaiGive(list)
    cmd(7)
    for _, m in ipairs(list) do
        local mv = m.moves
        givemon(m.species, m.level, mv[1], mv[2] or C.MOVE_SPLASH, mv[3] or C.MOVE_SPLASH, mv[4] or C.MOVE_SPLASH)
    end
end

-- enemy, player: lists of {species=, level=, moves={...}, hp=, hpPct=, status=}.
-- Enemy mons have exactly the moves given (empty slots are cleared in battle by kbaiStart).
function kbaiStart(enemy, player, seed, trainer)
    kbaiGive(enemy)
    local pp = sym("gPlayerParty")
    local blobs = kbaiCopyParty(pp, #enemy)
    kbaiGive(player)
    for i, m in ipairs(player) do kbaiPatch(pp + (i - 1) * 100, m) end
    ktrSetBattleStyle()
    emu:write32(sym("gRngValue"), seed or 1)
    if not ktrStartBattle(trainer or C.TRAINER_SAWYER_1) then expect(false, "battle started"); return false end
    local ep = sym("gEnemyParty")
    for i = 1, 6 do
        for o = 0, 99 do emu:write8(ep + (i - 1) * 100 + o, blobs[i] and blobs[i][o] or 0) end
    end
    for i, m in ipairs(enemy) do kbaiPatch(ep + (i - 1) * 100, m) end
    emu:write8(sym("gEnemyPartyCount"), #enemy)
    SYM_BCF = sym("gBattlerControllerFuncs")
    return true
end

function kbaiMon(side, field)
    local base = sym("gBattleMons") + side * BMON
    local at = {species = {0x00, 2}, hp = {0x28, 2}, maxHP = {0x2C, 2}, status1 = {0x4C, 4}}
    local f = at[field]
    if f[2] == 2 then return emu:read16(base + f[1]) end
    return emu:read32(base + f[1])
end

-- Waits for the battle menu. False if the battle ended or never reached it.
function kbaiMenu()
    local addrs = kitmSymAll("HandleInputChooseAction")
    for i = 1, 500 do
        if not ktrInBattle() then return false end
        local fn = emu:read32(SYM_BCF) & ~1
        for _, a in ipairs(addrs) do if fn == a then wait(30); return true end end
        if i % 4 == 0 then emu:setKeys(KEY.A); wait(2); emu:setKeys(0) end
        wait(14)
    end
    return false
end

-- Enemy moves in unused slots are Splash (givemon cannot clear a slot), so a test lists the
-- moves it cares about and, where Splash would matter, fills all four.

-- At the battle menu: uses the player's move in `slot` (1-4) and returns what the enemy chose
-- this turn: {action = 0 move / 1 item / 2 switch, move = id, species = enemy before acting}.
function kbaiTurn(slot, seed)
    if seed then emu:write32(sym("gRngValue"), seed) end
    local r = {species = kbaiMon(1, "species")}
    emu:write8(sym("gMoveSelectionCursor"), (slot or 1) - 1)
    emu:write8(sym("gActionSelectionCursor"), 0)
    hold(KEY.A, 4); wait(30)
    hold(KEY.A, 4); wait(40)
    r.action = emu:read8(sym("gChosenActionByBattler") + 1)
    r.move = emu:read16(sym("gChosenMoveByBattler") + 2)
    return r
end

function kbaiSetWeather(w) emu:write16(sym("gBattleWeather"), w) end

-- Leaves the battle however it stands: marks it won so the next one can start.
function kbaiEnd()
    emu:write8(sym("gBattleOutcome"), 1)
    emu:write32(sym("gBattleMainFunc"), sym("HandleEndTurn_BattleWon") | 1)
    for _ = 1, 200 do
        if not ktrInBattle() and hascontrol() then wait(30); return true end
        hold(KEY.A, 4); wait(16)
    end
    return false
end
