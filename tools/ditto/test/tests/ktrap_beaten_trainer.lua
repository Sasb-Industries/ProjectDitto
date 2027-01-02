-- Talking to a beaten Johto trainer (once one with no after-battle text) locked every person on the map in place:
-- the script ended without release.
test(function()
    newgame()
    kjtBeatAll()
    repel()
    warp(C.MAP_ROUTE_38, 19, 10); wait(30)
    face(KEY.UP); interact(); wait(60); dismiss(200)
    expect(not ktrInBattle() and hascontrol(), "no battle, player in control " .. where())
    expect(ktrapFrozen() == 0, "nobody is left frozen (" .. ktrapFrozen() .. " are)")
    shot("ktrap_beaten_trainer")
end)
