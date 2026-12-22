-- Map weather in battle: sand.
local function fight(map_, x, y, mask, name)
    warp(map_, x, y)
    wait(120)
    SYM_BCF = sym("gBattlerControllerFuncs")
    cmd(14, C.SPECIES_MAGIKARP, 30, 0)
    expect(kitmWaitBattleMenu(), name .. ": the battle menu comes up")
    shot("kan3_weather_battle_" .. name)
    local w = emu:read16(sym("gBattleWeather"))
    expect((mask == 0 and w == 0) or (mask ~= 0 and w & mask ~= 0), name .. ": weather " .. w)
    if name == "snow" then
        for _ = 1, 3 do
            hold(KEY.A, 4); wait(30); hold(KEY.A, 4); wait(600)
            expect(kitmWaitBattleMenu(), name .. ": next turn")
            expect(emu:read16(sym("gBattleWeather")) & mask ~= 0, "the hail goes on")
        end
        shot("kan3_weather_battle_snow_later")
    end
end

test(function()
    newgame()
    repel()
    givemon(C.SPECIES_REGICE, 100, C.MOVE_PROTECT)
    fight(C.MAP_SEVEN_ISLAND_SEVAULT_CANYON, 12, 41, 0x18, "sand")
end)
