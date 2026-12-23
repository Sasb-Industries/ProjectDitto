-- Losing to a trainer on board wakes the player in the ship's cabin, and the voyage goes on.
MAX_FRAMES = 60 * 60 * 20
test(function()
    kshipReady(true, true)
    kclkSet(1, 12)
    kshipBoardOlivine()
    expect(at(C.MAP_FAST_SHIP_1F), "aboard; " .. where())
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_POKEFANM_COLIN")))
    setvar(C.VAR_JOHTO_SHIP_SCENE, 0)
    warp(C.MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 3, 6)
    face(KEY.RIGHT); interact()
    expect(ka2ToBattle(200), "battle; " .. where())
    for _ = 1, 600 do
        if not ktrInBattle() and map() == C.MAP_FAST_SHIP_CABINS_SW_SSW_NW and incontrol() then break end
        hold(KEY.A, 4); wait(20)
    end
    wait(100)
    expect(at(C.MAP_FAST_SHIP_CABINS_SW_SSW_NW, 6, 2), "woke in the ship's cabin; " .. where())
    shot("kship_blackout")
    expect(not flag(ktrFlag(kjtId("TRAINER_JOHTO_POKEFANM_COLIN"))), "he is still unbeaten")
    expect(not flag(C.FLAG_JOHTO_SHIP_HAS_ARRIVED), "still at sea")
    kshipVia(2, 0, C.MAP_FAST_SHIP_1F)
    shot("kship_blackout_out")
    kclkRelease()
end)
