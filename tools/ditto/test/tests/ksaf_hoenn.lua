-- Hoenn's Safari Zone is as before: POKeBLOCK CASE, ¥500, 500 steps, {POKEBLOCK} / GO NEAR, RETIRE.
test(function()
    newgame()
    SYM_BCF = sym("gBattlerControllerFuncs")
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    giveitem(C.ITEM_POKEBLOCK_CASE)
    ksafSetMoney(1000)
    warp(C.MAP_ROUTE121_SAFARI_ZONE_ENTRANCE, 9, 4)
    walk(KEY.LEFT, 1)
    for _ = 1, 40 do
        if at(C.MAP_SAFARI_ZONE_SOUTH) then break end
        wait(60); hold(KEY.A, 4); wait(20)
    end
    wait(200)
    expect(at(C.MAP_SAFARI_ZONE_SOUTH) and ksafInGame(), "in Hoenn's zone (" .. where() .. ")")
    expect(ksafMoney() == 500 and ksafBalls() == 30 and ksafSteps() == 500, "¥500, 30 balls, 500 steps (" .. ksafSteps() .. ")")
    expect(ksafEncounter(C.MAP_SAFARI_ZONE_SOUTH, 23, 29), "a Safari battle in the grass")
    shot("ksaf_hoenn_menu")
    local catch0, esc = ksafStruct(KSAF_CATCH), ksafStruct(KSAF_ESCAPE)
    expect(esc == 3, "Emerald's flee factor (" .. esc .. ")")
    ksafSetStruct(KSAF_ESCAPE, 0)
    ksafPick(3) -- GO NEAR
    wait(60); shot("ksaf_hoenn_gonear")
    expect(ksafAfterAction(), "back at the menu")
    log("catch " .. catch0 .. " -> " .. ksafStruct(KSAF_CATCH) .. " near " .. ksafStruct(KSAF_ROCK))
    expect(ksafStruct(KSAF_CATCH) > catch0 and ksafStruct(KSAF_ROCK) == 1, "GO NEAR still raises the catch factor")
    ksafPick(2); wait(150); shot("ksaf_hoenn_pokeblock")
    press(KEY.B, 1, 120)
    expect(kitmWaitBattleMenu(600), "the POKeBLOCK case opened and closed")
    expect(ksafRun(), "ran")
    emu:write8(sym("sStartMenuCursorPos"), 0)
    hold(KEY.START, 4); wait(60); hold(KEY.A, 4); wait(150)
    for _ = 1, 8 do
        if at(C.MAP_ROUTE121_SAFARI_ZONE_ENTRANCE) then break end
        hold(KEY.A, 4); wait(100)
    end
    wait(250)
    expect(at(C.MAP_ROUTE121_SAFARI_ZONE_ENTRANCE) and hascontrol() and not ksafInGame(), "retired to Route 121 (" .. where() .. ")")
end)
