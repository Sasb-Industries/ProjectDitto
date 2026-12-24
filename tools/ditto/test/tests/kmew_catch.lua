-- The chase on FARAWAY ISLAND: Mew fled from and beaten is there again, caught it stays caught
-- and obeys under the badge cap. Screenshots: kmew_catch_*.png.
local function arrive()
    warp(C.MAP_FARAWAY_ISLAND_ENTRANCE, 13, 37)
    kmewToInterior()
end
local function leave()
    expect(go(12, 18), "back to the way out; " .. where())
    step(KEY.DOWN); pushwarp(KEY.DOWN)
    expect(at(C.MAP_FARAWAY_ISLAND_ENTRANCE), "out; " .. where())
end

test(function()
    newgame(); repel(); ktrSetBattleStyle()
    cmd(7); givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_EXTREME_SPEED)
    giveitem(C.ITEM_MASTER_BALL)
    SYM_BCF = sym("gBattlerControllerFuncs")
    arrive()
    shot("kmew_catch_forest")
    expect(kmewChase("kmew_catch_first"), "the battle")
    expect(kitmWaitBattleMenu(), "menu")
    shot("kmew_catch_battle")
    press(KEY.RIGHT, 1, 16); press(KEY.DOWN, 1, 16); hold(KEY.A, 4) -- RUN
    for _ = 1, 30 do if hascontrol() then break end hold(KEY.A, 4); wait(60) end
    shot("kmew_catch_fled")
    expect(not flag(C.FLAG_CAUGHT_MEW) and kmewMew() == nil, "it is gone for now")
    leave(); kmewToInterior()
    expect(kmewMew() ~= nil, "there again after fleeing")

    expect(kmewChase("kmew_catch_second"), "the second battle")
    -- MEW outfights a Lv 100 RAYQUAZA and the chase is under test, not the fight: one hit is enough
    expect(kitmWaitBattleMenu(), "menu")
    emu:write16(sym("gBattleMons") + 0x58 + 0x28, 1)
    expect(ktrWinBattle(400), "knocked out")
    wait(200); if not hascontrol() then shot("kmew_catch_stuck"); dismiss(20) end
    expect(flag(C.FLAG_DEFEATED_MEW), "beaten")
    leave(); kmewToInterior()
    expect(kmewMew() ~= nil, "there again after being beaten")

    expect(kmewChase("kmew_catch_third"), "the third battle")
    expect(kitmWaitBattleMenu(), "menu")
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    press(KEY.RIGHT, 1, 20); hold(KEY.A, 4); wait(90) -- BAG
    press(KEY.RIGHT, 1, 24); hold(KEY.A, 4); wait(40); hold(KEY.A, 4)
    for i = 1, 60 do
        if hascontrol() then break end
        wait(60); if i % 6 == 0 then shot("kmew_catch_ball_" .. i) end
        hold(KEY.B, 4)
    end
    expect(flag(C.FLAG_CAUGHT_MEW), "caught")
    local mon = kitmMon(1)
    expect(mon.species == C.SPECIES_MEW and mon.level == 85, "MEW Lv85 in the party (" .. mon.species .. " " .. mon.level .. ")")
    leave(); kmewToInterior()
    expect(kmewMew() == nil, "gone once caught")

    -- Mew to the front; under the badge cap it does as told
    local party = sym("gPlayerParty")
    for i = 0, 99 do
        local a, b = emu:read8(party + i), emu:read8(party + 100 + i)
        emu:write8(party + i, b); emu:write8(party + 100 + i, a)
    end
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET,
                        C.FLAG_BADGE05_GET, C.FLAG_BADGE06_GET, C.FLAG_BADGE07_GET, C.FLAG_BADGE08_GET}) do setflag(f) end
    kantobadges(8)
    kcapOn()
    expect(kcapCap() >= 85, "the cap after the badges is " .. kcapCap())
    cmd(14, C.SPECIES_MAGIKARP, 2, 0)
    expect(kitmWaitBattleMenu(), "menu")
    hold(KEY.A, 4); wait(30); hold(KEY.A, 4)
    wait(200); shot("kmew_catch_obeys")
    ktrWinBattle(60)
    local _, disobeyed, checks = kcapRead()
    expect(checks > 0 and disobeyed == 0, "obeys (" .. disobeyed .. "/" .. checks .. ")")
end)
