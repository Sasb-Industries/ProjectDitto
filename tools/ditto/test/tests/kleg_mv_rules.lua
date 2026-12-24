-- Emerald Legacy's rule changes: SKY ATTACK hits in one turn, RAZOR WIND traps, STOCKPILE raises both
-- defenses, HYPER VOICE can confuse, SAND VEIL shields SP. DEF in a sandstorm, eggs count every 192 steps.
local function mon(side) return sym("gBattleMons") + side * 0x58 end
local function stage(side, stat) return emu:read8(mon(side) + 0x18 + stat) end
local function status2(side) return emu:read32(mon(side) + 0x50) end

local function start(species, move, seed, foe)
    kbaiStart({{species = foe or C.SPECIES_SNORLAX, level = 100, moves = {C.MOVE_SPLASH, C.MOVE_SPLASH, C.MOVE_SPLASH, C.MOVE_SPLASH}}},
        {{species = species, level = 60, moves = {move}}}, seed)
    kbaiMenu()
end
-- One turn per seed until `seen` holds.
local function try(species, move, name, seen)
    for seed = 1, 30 do
        start(species, move, seed)
        local hp = kbaiMon(1, "hp")
        kbaiTurn(1, seed); kbaiMenu()
        local ok = seen(hp)
        if ok then shot("kleg_rules_" .. name) end
        kbaiEnd()
        if ok then return true end
    end
end

test(function()
    newgame()
    expect(try(C.SPECIES_PIDGEOT, C.MOVE_SKY_ATTACK, "sky", function(hp)
        return kbaiMon(1, "hp") < hp and (status2(0) & 0x1000) == 0 end), "SKY ATTACK did damage on its first turn")
    expect(try(C.SPECIES_SHIFTRY, C.MOVE_RAZOR_WIND, "wind", function(hp)
        return kbaiMon(1, "hp") < hp and (status2(1) & 0xE000) ~= 0 end), "RAZOR WIND hit at once and trapped SNORLAX")
    expect(try(C.SPECIES_EXPLOUD, C.MOVE_HYPER_VOICE, "voice", function(hp)
        return kbaiMon(1, "hp") < hp and (status2(1) & 7) ~= 0 end), "HYPER VOICE confused SNORLAX")
    start(C.SPECIES_SWALOT, C.MOVE_STOCKPILE, 1)
    kbaiTurn(1, 1); shot("kleg_rules_stockpile"); kbaiMenu()
    expect(stage(0, 2) == 7 and stage(0, 5) == 7, "STOCKPILE raised DEFENSE and SP. DEF: " .. stage(0, 2) .. " " .. stage(0, 5))
    for i = 2, 4 do kbaiTurn(1, i); kbaiMenu() end
    expect(stage(0, 2) == 9 and stage(0, 5) == 9, "three stockpiles at most: " .. stage(0, 2) .. " " .. stage(0, 5))
    kbaiEnd()
    -- The same SURF at SANDSHREW (SAND VEIL, no Rock type), in clear weather and in a sandstorm.
    local function surf(weather)
        start(C.SPECIES_MARILL, C.MOVE_WATER_PULSE, 5, C.SPECIES_SANDSLASH)
        emu:write16(sym("gBattleWeather"), weather)
        local hp = kbaiMon(1, "hp"); local d = 0
        for t = 1, 4 do kbaiTurn(1, 5); kbaiMenu(); d = hp - kbaiMon(1, "hp"); if d > 0 then break end end
        kbaiEnd()
        return d
    end
    local clear, sand = surf(0), surf(1 << 4)
    log("SAND VEIL: clear " .. clear .. ", sandstorm " .. sand)
    expect(sand > 0 and sand * 100 < clear * 85, "SAND VEIL took less in the sandstorm")
end)
