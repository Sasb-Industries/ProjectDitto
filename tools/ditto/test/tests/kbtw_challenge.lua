-- Arriving from Johto, then a real BATTLE TOWER singles challenge: enter, lose it, come back to
-- the lobby; the way back to Johto is still there.
MAX_FRAMES = 60 * 60 * 60
test(function()
    kbtwReady(true, true)
    setvar(C.VAR_HAS_ENTERED_BATTLE_FRONTIER, 1) -- been there before
    kbtwRideUp()
    for _ = 1, 20 do wait(30); if incontrol() then break end end
    expect(go(6, 6), "to the singles counter; " .. where())
    face(KEY.UP); wait(30); shot("kbtw_challenge_counter"); interact()
    expect(untilmenu(40), "CHALLENGE / INFO / EXIT"); hold(KEY.A, 4); wait(60)
    expect(untilmenu(40), "level menu"); hold(KEY.A, 4); wait(60)
    for _ = 1, 8 do
        if (emu:read32(sym("gMain") + 4) & ~1) ~= (sym("CB2_Overworld") & ~1) then break end
        hold(KEY.A, 4); wait(60)
    end
    wait(120); shot("kbtw_challenge_party")
    for i = 1, 3 do
        hold(KEY.A, 4); wait(40); hold(KEY.A, 4); wait(90)
        if i < 3 then press(KEY.DOWN, 1, 30) end
    end
    hold(KEY.A, 4); wait(300)
    expect(untilmenu(20), "save before entering?"); shot("kbtw_challenge_save")
    hold(KEY.A, 4); wait(300)
    local lobby, battled, inRoom = C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, false, false
    for i = 1, 2500 do
        if ktrInBattle() then
            if not battled then battled = true; wait(200); shot("kbtw_challenge_battle") end
        end
        if map() ~= lobby then inRoom = true end
        if battled and map() == lobby and incontrol() then break end
        if (emu:read32(sym("gMain") + 4) & ~1) == (sym("CB2_UpdatePartyMenu") & ~1) then
            press(KEY.DOWN, 1, 30); hold(KEY.A, 4); wait(40)
        end
        hold(KEY.A, 4); wait(24)
        -- a finished challenge talks in the lobby; stop pressing A once it has closed
    end
    expect(inRoom and battled, "fought in the tower")
    for _ = 1, 60 do
        wait(60)
        if incontrol() then break end
        hold(KEY.B, 4)
    end
    wait(60)
    expect(map() == lobby and incontrol(), "the challenge ended in the lobby; " .. where())
    shot("kbtw_challenge_over")
    expect(objat(3, 3) ~= nil, "the way back is still there")
    expect(go(3, 4), "to the guide; " .. where())
    face(KEY.UP); interact(); kbtwRead(); wait(60); hold(KEY.A, 4)
    for _ = 1, 120 do wait(20); if map() == C.MAP_BATTLE_TOWER_1F then break end; hold(KEY.A, 2) end
    wait(150); kbtwRead(); dismiss()
    expect(at(C.MAP_BATTLE_TOWER_1F, 7, 7), "back in Johto; " .. where())
end)
