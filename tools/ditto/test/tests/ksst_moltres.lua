-- Mt. Ember's summit: the Strength puzzle, one battle at level 55, gone when beaten.
test(function()
    ksstStart(7)
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_STRENGTH, C.MOVE_PSYCHIC, C.MOVE_PSYCHIC)
    giveitem(C.ITEM_HM04) -- a field move needs its HM in the bag
    warp(C.MAP_MT_EMBER_SUMMIT, 9, 14)
    shot("ksst_summit")
    local keys = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
    local delta = {U = {0, -1}, D = {0, 1}, L = {-1, 0}, R = {1, 0}}
    local strong = false
    for c in ("URUULLULLUULURRRRUU"):gmatch(".") do
        local x, y = pos()
        local bx, by = x + delta[c][1], y + delta[c][2]
        if objat(bx, by) then
            if not strong then
                face(keys[c]); interact()
                ksstRun("strength", 2)
                strong = true
            end
            hold(keys[c], 24); wait(40)
        else
            expect(step(keys[c]), "stepped " .. c .. " (" .. where() .. ")")
        end
    end
    local x, y = pos()
    expect(x == 9 and y == 7, "solved the boulders, below Moltres (" .. where() .. ")")
    shot("ksst_moltres_here")
    face(KEY.UP); interact(); wait(100)
    hold(KEY.A, 4); wait(200)
    for _ = 1, 600 do if ktrInBattle() then break end hold(KEY.A, 4); wait(10) end
    expect(ktrInBattle(), "the battle starts")
    wait(400)
    local sp, lv = ktrEnemy(1)
    expect(sp == C.SPECIES_MOLTRES and lv == 55, "Moltres at 55 (" .. tostring(sp) .. ", " .. tostring(lv) .. ")")
    shot("ksst_moltres_battle")
    expect(ktrWinBattle(), "won")
    ksstRun("moltres_after", 3)
    expect(flag(C.FLAG_KANTO_STORY_FOUGHT_MOLTRES) and objat(9, 6) == nil, "Moltres is gone")
    warp(C.MAP_MT_EMBER_SUMMIT, 9, 7)
    expect(objat(9, 6) == nil, "and stays gone")
end)
