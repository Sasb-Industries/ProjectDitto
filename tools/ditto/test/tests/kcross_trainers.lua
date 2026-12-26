-- Tidal Hollow's two trainers: each spots a player walking the normal way through, has the
-- team written for them, is beaten once, and does not fight again.
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_THUNDERBOLT)
    repel(); ktrSetBattleStyle()
    local function fight(name, id, team, m, x, y, dir)
        warp(m, x, y); wait(20)
        shot("kcross_" .. name .. "_1_before")
        expect(not ktrInBattle() and hascontrol(), name .. ": not spotted yet")
        step(dir); wait(60); shot("kcross_" .. name .. "_2_spotted")
        expect(kjtToBattle(900), name .. ": the battle starts (" .. where() .. ")")
        if not ktrInBattle() then return end
        for i = 1, 6 do
            local s, l = ktrEnemy(i)
            local w = team[i]
            expect(s == (w and w[1]) and (not w or l == w[2]), name .. " slot " .. i .. ": " .. tostring(s) .. " Lv " .. tostring(l))
        end
        wait(280); shot("kcross_" .. name .. "_3_battle")
        expect(ktrWinBattle(500), name .. ": won (" .. where() .. ")")
        expect(flag(ktrFlag(id)), name .. ": marked as beaten")
        step(dir == KEY.UP and KEY.DOWN or KEY.RIGHT); step(dir); wait(60)
        expect(hascontrol() and not ktrInBattle(), name .. ": no second battle (" .. where() .. ")")
    end
    local C0 = 1761 + 14 -- TRAINERS_JOHTO_END + 14
    fight("sailor", C0, {{C.SPECIES_QWILFISH, 25}, {C.SPECIES_MANTINE, 26}, {C.SPECIES_QUAGSIRE, 26}, {C.SPECIES_OCTILLERY, 27}},
        C.MAP_TIDAL_HOLLOW_HALL, 5, 6, KEY.UP)
    fight("pokemaniac", C0 + 1, {{C.SPECIES_CUBONE, 26}, {C.SPECIES_LICKITUNG, 26}, {C.SPECIES_HAUNTER, 27}, {C.SPECIES_SCYTHER, 28}},
        C.MAP_TIDAL_HOLLOW_WEST, 9, 15, KEY.LEFT)
end)
