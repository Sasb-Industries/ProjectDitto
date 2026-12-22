-- Physical/special split tests (tests/kspl_*.lua). Names start with "kspl". Battles come from
-- helpers/kbai.lua. Damage is worked out here from the two Pokemon's battle stats and compared
-- with what the game took off: the game's random factor leaves it between 85% and 100%.

local BMON = 0x58

local function ksplStat(side, at) return emu:read16(sym("gBattleMons") + side * BMON + at) end

function ksplStats(side)
    return {atk = ksplStat(side, 2), def = ksplStat(side, 4), spa = ksplStat(side, 8), spd = ksplStat(side, 10),
            level = emu:read8(sym("gBattleMons") + side * BMON + 0x2A)}
end

-- The full-roll damage of a hit. o: power, physical (bool), burn, screen, rain (halves),
-- stab (bool), eff (type effectiveness, 1 by default).
function ksplFull(a, d, o)
    local atk, def = o.physical and a.atk or a.spa, o.physical and d.def or d.spd
    local x = atk * o.power * (2 * a.level // 5 + 2) // def // 50
    if o.burn and o.physical then x = x // 2 end
    if o.screen then x = x // 2 end
    if o.rain then x = x // 2 end
    if o.physical and x == 0 then x = 1 end
    x = x + 2
    if o.stab then x = x * 15 // 10 end
    return math.floor(x * (o.eff or 1))
end

-- TRUE if `dealt` is a random roll of `full`.
function ksplFits(dealt, full)
    for r = 85, 100 do
        if dealt == math.max(1, full * r // 100) then return true end
    end
    return false
end

local SIDE_STATUSES = {reflect = 1, lightScreen = 2}

-- One hit of the player's `move` on a Splashing `defender`. opts: status (the attacker's),
-- side ("reflect" or "lightScreen" on the defender's side), weather. Returns the HP taken and
-- both battlers' stats. Retries with another seed after a critical hit (or a miss).
function ksplHit(attacker, move, defender, opts)
    opts = opts or {}
    for seed = 31, 45 do
        kbaiStart({{species = defender, level = 100, moves = {C.MOVE_SPLASH}}},
            {{species = attacker, level = 100, moves = {move}, status = opts.status}}, seed)
        kbaiMenu()
        if opts.side then emu:write16(sym("gSideStatuses") + 2, SIDE_STATUSES[opts.side]) end
        if opts.weather then kbaiSetWeather(opts.weather) end
        local a, d = ksplStats(0), ksplStats(1)
        local before = kbaiMon(1, "hp")
        kbaiTurn(1, seed)
        -- Watch for the hit itself: waiting for the next menu could play a second turn, and
        -- the critical-hit multiplier is reset after the turn.
        local dealt, crit = 0, false
        for i = 1, 300 do
            local hp = kbaiMon(1, "hp")
            if hp < before then
                dealt, crit = before - hp, emu:read8(sym("gCritMultiplier")) == 2
                break
            end
            wait(2)
            if i % 8 == 0 then hold(KEY.B, 2) end
        end
        kbaiEnd()
        if dealt > 0 and not crit then return dealt, a, d end
    end
    expect(false, "no ordinary hit in 15 seeds")
    return 0
end
