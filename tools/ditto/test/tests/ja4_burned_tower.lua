-- Area 4 spine: the Burned Tower. Eusine introduces himself, the rival (SILVER) fights at (11,9), the
-- floor gives way and the player falls to B1F, the beasts are released at (10,6) and the ladder appears.
test(function()
    ja4Ready()
    setvar(C.VAR_JOHTO_STARTER, C.SPECIES_CHIKORITA)   -- the player took Chikorita: the rival has Cyndaquil's line
    warp(C.MAP_BURNED_TOWER_1F, 9, 15); wait(40)
    shot("ja4_bt_enter")
    -- Eusine's introduction plays on the first entry
    advance(40)
    shot("ja4_bt_eusine_done")
    expect(flag(C.FLAG_JOHTO_STORY_MET_EUSINE) and var(C.VAR_JOHTO_BURNED_TOWER_SCENE) == 1, "Eusine met, rival trigger armed")
    expect(hascontrol(), "control after Eusine (" .. where() .. ")")
    -- the hole is shut before the rival scene: (10,9) is floor
    warp(C.MAP_BURNED_TOWER_1F, 10, 10); wait(30)
    step(KEY.UP)
    expect(map() == C.MAP_BURNED_TOWER_1F, "stepping on (10,9) before the scene drops nobody (" .. where() .. ")")
    shot("ja4_bt_floor_closed")
    -- the rival: the trigger at (11,9)
    warp(C.MAP_BURNED_TOWER_1F, 11, 10); wait(30)
    expect(ja4Here(8, 9), "the rival stands at (8,9)")
    step(KEY.UP)
    wait(20); shot("ja4_bt_rival_1")
    local battled = false
    for i = 1, 100 do
        if ktrInBattle() then battled = true; break end
        hold(KEY.A, 4); wait(16)
    end
    expect(battled, "the rival's battle started")
    shot("ja4_bt_rival_battle")
    local sp, lv = ktrEnemy(1)
    expect(sp ~= nil and lv >= 58, "the rival's first Pokemon is level " .. tostring(lv))
    -- the battle is won by pressing A (Mewtwo's first move), then the scene runs on and the player falls
    local fell, calm = false, 0
    for i = 1, 1200 do
        if map() == C.MAP_BURNED_TOWER_B1F and hascontrol() then fell = true; break end
        hold(KEY.A, 4); wait(16)
        -- the scene is under test, not the fight: Crobat's Confuse Ray can make Mewtwo knock itself out,
        -- so its HP stays full and its confusion (the low 3 bits of status2) is cleared
        if ktrInBattle() then
            local b = sym("gBattleMons")
            if emu:read16(b + 0x28) > 0 then
                emu:write16(b + 0x28, emu:read16(b + 0x2C))
                emu:write32(b + 0x50, emu:read32(b + 0x50) & ~7)
            end
        end
        if not ktrInBattle() then
            calm = calm + 1
            if calm == 3 then shot("ja4_bt_rival_after") end
            if calm == 10 then shot("ja4_bt_hole_1") end
            if calm == 14 then shot("ja4_bt_hole_2") end
        end
    end
    shot("ja4_bt_after_loop"); expect(fell, "won the battle and fell to B1F (" .. where() .. ")")
    wait(60)
    expect(map() == C.MAP_BURNED_TOWER_B1F, "fell to B1F (" .. where() .. ")")
    local x, y = pos()
    expect(x == 10 and y == 9, "landed at (10,9) (" .. where() .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_BURNED_TOWER_HOLE) and var(C.VAR_JOHTO_BURNED_TOWER_SCENE) == 2, "hole open, scene done")
    expect(hascontrol(), "control on B1F (" .. where() .. ")")
    shot("ja4_bt_b1f_arrival")
    -- the beasts are standing in the room (dormant)
    expect(ja4Here(7, 3) and ja4Here(12, 3) and ja4Here(10, 4), "the three dormant beasts are in the room")
    -- the ladder is hidden: stepping on (7,15) does nothing
    warp(C.MAP_BURNED_TOWER_B1F, 7, 14); wait(30)
    step(KEY.DOWN)
    expect(map() == C.MAP_BURNED_TOWER_B1F, "B1F's ladder is hidden before the release (" .. where() .. ")")
    shot("ja4_bt_ladder_hidden")
    -- go up to the beasts
    warp(C.MAP_BURNED_TOWER_B1F, 10, 8); wait(30)
    step(KEY.UP)
    emu:setKeys(KEY.UP); wait(20); emu:setKeys(0)   -- onto (10,6): the scene starts (cmd() would wait for control, so only look)
    for i = 1, 36 do
        wait(20)
        shot(string.format("ja4_bt_release_%02d", i))
    end
    for i = 1, 20 do if hascontrol() then break end; wait(30) end
    wait(30); shot("ja4_bt_release_done")
    expect(flag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED), "the beasts are released")
    expect(var(C.VAR_JOHTO_SUICUNE_CHASE) == 1, "chase step 1")
    expect(not ja4Here(7, 3) and not ja4Here(12, 3) and not ja4Here(10, 4), "the beasts are gone and not placed anywhere")
    expect(ja4Here(10, 12), "Eusine appeared at (10,12)")
    expect(hascontrol(), "control after the release (" .. where() .. ")")
    -- it plays once: stepping on (10,6) again does nothing
    step(KEY.DOWN); step(KEY.UP)
    expect(hascontrol(), "no second release")
    -- Eusine's goodbye
    warp(C.MAP_BURNED_TOWER_B1F, 10, 13); wait(30)
    face(KEY.UP); interact(); wait(20); shot("ja4_bt_eusine_talk")
    advance(60)
    wait(60); shot("ja4_bt_eusine_gone")
    expect(not ja4Here(10, 12) and flag(C.FLAG_JOHTO_HIDE_EUSINE_IN_BURNED_TOWER), "Eusine left")
    -- the ladder is back
    warp(C.MAP_BURNED_TOWER_B1F, 7, 14); wait(30)
    shot("ja4_bt_ladder_shown")
    step(KEY.DOWN); wait(60)
    expect(map() == C.MAP_BURNED_TOWER_1F, "the ladder at (7,15) leads up to 1F (" .. where() .. ")")
    wait(30); shot("ja4_bt_1f_after")
    expect(not ja4Here(14, 14) and not ja4Here(12, 12), "Morty and Eusine have left the 1F")
end)
