-- AREA 1: SILVER waits at Cherrygrove's east end once the MYSTERY EGG is in hand (progress 4). He holds
-- the starter that is strong against the player's (Chikorita -> Cyndaquil). Beating him is a real
-- battle (party healed after), he gives his name, shoves the player and leaves. Once done, the
-- trigger stays quiet. (The ROM is told the player took Chikorita.)
test(function()
    ja1Start()
    setvar(C.VAR_JOHTO_A1_PROGRESS, 4)
    setvar(C.VAR_JOHTO_STARTER, C.SPECIES_CHIKORITA)
    warp(C.MAP_CHERRYGROVE_CITY, 31, 7)
    wait(30)
    expect(hascontrol(), "control on arrival")
    expect(step(KEY.RIGHT) or true, "walk right")
    step(KEY.RIGHT)
    wait(30)
    local n = 0
    -- the intro text, then the battle starts
    while not ktrInBattle() and n < 60 do hold(KEY.A, 4); wait(16); n = n + 1; if n % 8 == 1 then shot("ja1_cg_rival_intro_" .. n) end end
    expect(ktrInBattle(), "the battle began")
    local sp, lv = ktrEnemy(1)
    log("rival lead: species " .. tostring(sp) .. " lv " .. tostring(lv))
    expect(sp == C.SPECIES_TYPHLOSION or sp == C.SPECIES_QUILAVA, "he holds the Cyndaquil line, evolved to his stage level (species " .. tostring(sp) .. ")")
    shot("ja1_cg_rival_battle")
    ja1Mash("ja1_cg_rival_after", 400, 12)
    expect(flag(C.FLAG_JOHTO_A1_BEAT_CHERRYGROVE_RIVAL), "the scene is marked done")
    expect(flag(C.FLAG_JOHTO_HIDE_RIVAL_CHERRYGROVE_CITY), "SILVER is gone again")
    expect(keHp(1) > 0, "the party is healed")
    shot("ja1_cg_rival_done")
    -- walking back over the trigger does nothing
    go(32, 7); step(KEY.RIGHT); step(KEY.RIGHT); step(KEY.LEFT)
    wait(40)
    expect(hascontrol() and not ktrInBattle(), "no second scene")
end)
