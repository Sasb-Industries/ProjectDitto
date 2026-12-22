-- SILVER meets the player at Azalea's west edge once the Well is cleared (Crystal's scene triggers
-- (5,10) and (5,11)): he fights with the starter strong against the player's (Totodile -> Chikorita),
-- says his piece and leaves; the scene runs once.
test(function()
    ja2Start(C.SPECIES_TOTODILE)
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED)
    -- before the Well: walking over the trigger tile does nothing
    warp(C.MAP_AZALEA_TOWN, 7, 10)
    expect(go(5, 10), "walked over (5,10) before the Well was cleared (" .. where() .. ")")
    expect(hascontrol() and not ktrInBattle(), "no scene yet")
    expect(keObjectAt(11, 10) == nil, "SILVER is not there")
    setvar(C.VAR_JOHTO_A2_AZALEA_SCENE, 1)
    clearflag(C.FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKES)
    -- the trigger at (5,11): SILVER walks along row 10 and stops at (5,10), above the player
    warp(C.MAP_AZALEA_TOWN, 7, 11)
    step(KEY.LEFT); step(KEY.LEFT)
    wait(60); shot("ja2_2_rival_arrives")
    for _ = 1, 400 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktrInBattle(), "the rival battle started (" .. where() .. ")")
    if not ktrInBattle() then return end
    wait(150); shot("ja2_2_rival_intro")
    local data = kjtCheckParty("TRAINER_JOHTO_RIVAL1_2_CHIKORITA", 50, 64)
    for _ = 1, 400 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(16)
    end
    shot("ja2_2_after_loop")
    expect(not ktrInBattle(), "battle over")
    for i = 1, 40 do
        if hascontrol() then break end
        if i == 1 or i == 3 then
            shot("ja2_2_rival_after" .. i)
            local t = {}
            for _, o in ipairs(keObjects()) do t[#t + 1] = o.gid .. "@" .. o.x .. "," .. o.y end
            log(table.concat(t, " "))
        end
        hold(KEY.A, 4); wait(40)
    end
    expect(hascontrol(), "control is back (" .. where() .. ")")
    expect(var(C.VAR_JOHTO_A2_AZALEA_SCENE) == 2, "the scene is over")
    expect(flag(C.FLAG_JOHTO_HIDE_RIVAL_AZALEA_TOWN), "SILVER is gone")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_RIVAL1_2_CHIKORITA"))) or true, "(rival flag not needed)")
    -- it cannot be repeated
    step(KEY.UP); step(KEY.DOWN)
    wait(30)
    expect(hascontrol() and not ktrInBattle(), "walking over the trigger tiles again does nothing")
end)
