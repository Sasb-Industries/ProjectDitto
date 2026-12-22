-- Route 36: Sudowoodo blocks until the SQUIRTBOTTLE is used on it, then fights (a real static battle,
-- level from the Whitney stage's wild band), sets FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO and stays gone.
-- Before: no path to the Route 37 exit. After: a walked path to it.
test(function()
    jbStart()
    kclkSet(1, 12)
    warp(C.MAP_ROUTE_36, 36, 9); wait(40)
    expect(keObjectAt(35, 9) ~= nil, "Sudowoodo stands at (35,9)")
    -- the other half of the route's walkers get no way round it
    expect(not kbGo(28, 1, {replans = 6, quiet = true}), "no path to the Route 37 exit while it stands")
    -- DECLINING the prompt (with the bottle) does nothing
    giveitem(C.ITEM_SQUIRT_BOTTLE)
    face(KEY.LEFT); interact(); wait(60)
    jbShot("ja3_sudowoodo_prompt")
    hold(KEY.B, 4); wait(60); advance(40)
    expect(hascontrol() and keObjectAt(35, 9) ~= nil and not flag(C.FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO), "answering NO leaves Sudowoodo and the flag alone")
    -- YES
    face(KEY.LEFT); interact(); wait(60)
    for _ = 1, 6 do hold(KEY.A, 4); wait(24); if ktrInBattle() then break end end
    jbShot("ja3_sudowoodo_used")
    expect(ja3PressUntil(ktrInBattle, 40), "the battle started")
    local sp, lv = ktrEnemy(1)
    expect(sp == ktrSpeciesId("SPECIES_SUDOWOODO") and lv == 60, "a level 60 Sudowoodo (species " .. tostring(sp) .. " lv " .. tostring(lv) .. ")")
    jbShot("ja3_sudowoodo_battle")
    ka2Fight(10)
    advance(80)
    jbShot("ja3_sudowoodo_won")
    expect(flag(C.FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO) and flag(C.FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO), "the fought flag and the hide flag are set")
    expect(keObjectAt(35, 9) == nil, "Sudowoodo is gone from the map")
    -- the corridor is open
    expect(kbGo(28, 1, {replans = 40}) or at(C.MAP_ROUTE_37), "walked on to the Route 37 exit (" .. where() .. ")")
    -- and it stays gone after a reload
    warp(C.MAP_ROUTE_36, 36, 9); wait(40)
    expect(keObjectAt(35, 9) == nil, "still gone after re-entering the map")
    jbShot("ja3_sudowoodo_gone")
end)
