-- Tin Tower 1F: walking in plays the meeting and starts Suicune (Lv 70). As in Crystal the player
-- cannot run, ROAR and TELEPORT fail; beating it brings Eusine and the three sages, hides the other
-- beasts and ends the sightings.
local function move(cursorRight, cursorDown)
    hold(KEY.A, 4); wait(30)           -- FIGHT
    mn = (mn or 0) + 1; shot("ja9_suicune_movemenu" .. mn)
    press(KEY.LEFT, 1, 8); press(KEY.UP, 1, 8)
    if cursorRight then press(KEY.RIGHT, 1, 8) end
    if cursorDown then press(KEY.DOWN, 1, 8) end
    hold(KEY.A, 4); wait(60)
end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_ROAR, C.MOVE_TELEPORT, C.MOVE_EARTHQUAKE)
    ktrSetBattleStyle(); kjtBeatAll(); repel(); kclkSet(1, 12)
    warp(C.MAP_TIN_TOWER_1F, 9, 15)
    wait(120); shot("ja9_suicune_approach")
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == C.SPECIES_SUICUNE and lvl == 70, "Suicune Lv 70 (" .. tostring(sp) .. " " .. tostring(lvl) .. ")")
    shot("ja9_suicune_battle")
    expect(not ja9Run(), "RUN does not end the battle")
    shot("ja9_suicune_cant_escape")
    for _ = 1, 4 do hold(KEY.B, 4); wait(40) end
    expect(kitmWaitBattleMenu(), "back at the menu")
    press(KEY.LEFT, 1, 8); press(KEY.UP, 1, 8)
    move(false, false) -- ROAR
    wait(90); shot("ja9_suicune_roar")
    expect(kitmWaitBattleMenu(), "ROAR did not end the battle")
    expect(ktrInBattle(), "still in battle after ROAR")
    move(true, false) -- TELEPORT
    wait(90); shot("ja9_suicune_teleport")
    expect(kitmWaitBattleMenu(), "TELEPORT did not end the battle")
    expect(ktrInBattle(), "still in battle after TELEPORT")
    for _ = 1, 12 do
        if not ktrInBattle() then break end
        move(false, true) -- EARTHQUAKE (physical: MIRROR COAT cannot answer it)
        for _ = 1, 30 do
            hold(KEY.A, 4); wait(16)
            if not ktrInBattle() then break end
        end
    end
    expect(not ktrInBattle(), "beaten")
    wait(300); shot("ja9_suicune_after_battle")
    local shots = 0
    for i = 1, 60 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(50)
        if i % 4 == 0 and shots < 5 then shots = shots + 1; shot("ja9_suicune_scene_" .. shots) end
    end
    expect(hascontrol(), "control is back")
    shot("ja9_suicune_done")
    expect(flag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE), "FOUGHT_SUICUNE is set")
    expect(flag(C.FLAG_JOHTO_HIDE_TIN_TOWER_1F_SUICUNE) and keObjectAt(9, 11) == nil, "Suicune is gone")
    expect(flag(C.FLAG_JOHTO_HIDE_TIN_TOWER_1F_RAIKOU) and keObjectAt(7, 9) == nil, "Raikou is not placed")
    expect(flag(C.FLAG_JOHTO_HIDE_TIN_TOWER_1F_ENTEI) and keObjectAt(12, 9) == nil, "Entei is not placed")
    expect(keObjectAt(7, 13) ~= nil and keObjectAt(9, 13) ~= nil and keObjectAt(11, 13) ~= nil, "the three sages came in")
    expect(flag(C.FLAG_JOHTO_HIDE_TIN_TOWER_1F_EUSINE), "Eusine left")
    expect(var(C.VAR_JOHTO_SUICUNE_CHASE) == 4 and var(C.VAR_JOHTO_CIANWOOD_SCENE) == 2, "sightings are over")
    expect(flag(C.FLAG_JOHTO_A6_SUICUNE_SEEN_42), "Route 42's sighting too")
    -- come back: no second Suicune, the stairs are still floor
    warp(C.MAP_ECRUTEAK_CITY, 37, 8)
    warp(C.MAP_TIN_TOWER_1F, 9, 12)
    wait(60)
    expect(hascontrol() and keObjectAt(9, 9) == nil, "no second meeting")
    expect(metatile(10, 2) == C.METATILE_Johto_TinTower_FLOOR, "the stairs are still floor (" .. metatile(10, 2) .. ")")
    shot("ja9_tintower_1f_nostairs")
    kclkRelease()
end)
