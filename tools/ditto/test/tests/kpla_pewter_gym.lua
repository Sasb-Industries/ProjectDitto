-- Pewter Gym's two added trainers: each spots a player walking up the aisle, one at a time, has its
-- three Pokemon, plays FireRed's trainer song, and is beaten once.
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SURF, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    local E = 1761 -- TRAINERS_JOHTO_END
    setflag(ktrFlag(ktrId("TRAINER_KANTO_CAMPER_LIAM")))
    local function fight(name, id, team, y)
        warp(C.MAP_PEWTER_CITY_GYM, 6, y); wait(30); shot("kpla_gym_" .. name .. "_1")
        expect(hascontrol(), name .. ": not spotted yet")
        step(KEY.UP); wait(60); shot("kpla_gym_" .. name .. "_2")
        expect(kjtToBattle(900), name .. ": the battle starts (" .. where() .. ")")
        for i = 1, 4 do
            local s, l = ktrEnemy(i)
            local w = team[i]
            expect(s == (w and w[1]) and (not w or l == w[2]), name .. " slot " .. i .. ": " .. tostring(s) .. " Lv " .. tostring(l))
        end
        wait(280); shot("kpla_gym_" .. name .. "_3")
        expect(kmusIs(C.MUS_RG_VS_TRAINER), name .. ": FireRed's trainer song")
        expect(ktrWinBattle(500), name .. ": won")
        expect(flag(ktrFlag(id)), name .. ": marked as beaten")
        expect(hascontrol() and not ktrInBattle(), name .. ": and lets go (" .. where() .. ")")
    end
    fight("tess", E + 16, {{C.SPECIES_PHANPY, 28}, {C.SPECIES_CORSOLA, 28}, {C.SPECIES_OMANYTE, 29}}, 11)
    fight("grant", E + 17, {{C.SPECIES_RHYHORN, 28}, {C.SPECIES_NOSEPASS, 29}, {C.SPECIES_GRAVELER, 30}}, 7)
    face(KEY.UP); interact()
    expect(kjtToBattle(900), "then BROCK")
    expect(select(1, ktrEnemy(4)) == C.SPECIES_ONIX, "with his four")
end)
