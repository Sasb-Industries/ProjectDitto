-- CRUNCH now lowers DEFENSE (not SP. DEF) and WATERFALL can make the foe flinch.
local function stage(side, stat) return emu:read8(sym("gBattleMons") + side * 0x58 + 0x18 + stat) end

-- One turn of `move` against a slow SNORLAX that only has `foeMove`, seed by seed, until
-- `seen` returns true.
local function try(move, foeMove, seen)
    for seed = 1, 60 do
        kbaiStart({{species = C.SPECIES_SNORLAX, level = 100, moves = {foeMove, foeMove, foeMove, foeMove}}},
            {{species = C.SPECIES_GYARADOS, level = 100, moves = {move}}}, seed)
        kbaiMenu()
        local foeHp, hp = kbaiMon(1, "hp"), kbaiMon(0, "hp")
        kbaiTurn(1, seed)
        kbaiMenu()
        local ok = kbaiMon(1, "hp") < foeHp and seen(hp)
        if ok then shot("kleg_mv_effect_" .. move) end
        kbaiEnd()
        if ok then return seed end
    end
end

test(function()
    newgame()
    local DEF, SPDEF = 2, 5
    local s = try(C.MOVE_CRUNCH, C.MOVE_SPLASH, function() return stage(1, DEF) == 5 and stage(1, SPDEF) == 6 end)
    expect(s ~= nil, "CRUNCH lowered DEFENSE by one stage")
    s = try(C.MOVE_WATERFALL, C.MOVE_TACKLE, function(hp) return kbaiMon(0, "hp") == hp end)
    expect(s ~= nil, "WATERFALL made SNORLAX flinch")
end)
