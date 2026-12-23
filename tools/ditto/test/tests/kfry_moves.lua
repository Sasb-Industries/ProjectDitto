-- The five Fairy moves in real battles: damage, the extra effect, and the animation
-- (screenshots kfry_anim_<move>_<n>.png).
MAX_FRAMES = 60 * 60 * 60

-- stat stage of a battler (6 is level): 1 attack, 4 special attack
local function stage(side, stat) return emu:read8(sym("gBattleMons") + side * 0x58 + 0x18 + stat) end
local function active() return emu:read8(sym("gAnimScriptActive")) == 1 end

-- Uses move slot 1 and records the foe's HP loss, the player's HP change and stat drops.
local function fire(move, seed, opts)
    opts = opts or {}
    kbaiStart({{species = C.SPECIES_SNORLAX, level = 100, moves = {C.MOVE_SPLASH}}},
        {{species = C.SPECIES_JIRACHI, level = 50, moves = {move}, hpPct = opts.hpPct}}, seed)
    kbaiMenu()
    local before, mine = kbaiMon(1, "hp"), kbaiMon(0, "hp")
    kbaiTurn(1, seed)
    local n = 0
    for i = 1, 500 do
        wait(2)
        if opts.tag and active() then
            n = n + 1
            if n % 8 == 4 and n < 130 then shot("kfry_anim_" .. opts.tag .. "_" .. n) end
        end
        if i % 16 == 0 and not active() then hold(KEY.B, 2) end
        if i > 250 and not active() then break end
    end
    local r = {dealt = before - kbaiMon(1, "hp"), healed = kbaiMon(0, "hp") - mine,
               atk = stage(1, 1), spa = stage(1, 4)}
    kbaiEnd()
    return r
end

test(function()
    newgame()
    local moves = {
        {"moonblast", C.MOVE_MOONBLAST}, {"gleam", C.MOVE_DAZZLING_GLEAM}, {"rough", C.MOVE_PLAY_ROUGH},
        {"wind", C.MOVE_FAIRY_WIND}, {"kiss", C.MOVE_DRAINING_KISS},
    }
    for _, m in ipairs(moves) do
        local r = fire(m[2], 31, {tag = m[1], hpPct = 40})
        log(string.format("%s: dealt %d healed %d", m[1], r.dealt, r.healed))
        expect(r.dealt > 0, m[1] .. " does damage")
        if m[1] == "kiss" then
            expect(r.healed == (r.dealt * 3 + 2) // 4, "Draining Kiss heals 3/4: " .. r.healed .. " of " .. r.dealt)
        else
            expect(r.healed == 0, m[1] .. " does not heal")
        end
    end
    -- extra effects: Jirachi's Serene Grace doubles the chance; try seeds until it happens
    for _, e in ipairs({{"Moonblast lowers SP. ATK", C.MOVE_MOONBLAST, "spa"},
                        {"Play Rough lowers ATTACK", C.MOVE_PLAY_ROUGH, "atk"}}) do
        local got
        for seed = 40, 70 do
            local r = fire(e[2], seed)
            if r.dealt > 0 and r[e[3]] == 5 then got = seed; break end
        end
        expect(got, e[1])
        log(e[1] .. " at seed " .. tostring(got))
    end
end)
