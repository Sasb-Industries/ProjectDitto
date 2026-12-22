-- Lorelei in Icefall Cave: the scene, the Rocket battle, and her house before and after.
test(function()
    ksltReady()
    warp(C.MAP_FOUR_ISLAND_LORELEIS_HOUSE, 4, 6)
    local lorelei = function()
        for _, o in ipairs(keObjects()) do
            if o.gid == keGfx("KANTO_LORELEI") then return o end
        end
    end
    expect(lorelei() == nil, "her house is empty before the cave")
    warp(C.MAP_FOUR_ISLAND_ICEFALL_CAVE_BACK, 12, 20)
    step(KEY.UP); step(KEY.UP)
    wait(100)
    expect(not hascontrol(), "the scene starts at the trigger (" .. where() .. ")")
    shot("kslt_lorelei_scene")
    expect(ksltToBattle(), "the poacher battles")
    wait(200); shot("kslt_lorelei_battle")
    expect(ksltWin(), "won")
    ksltPlay()
    shot("kslt_lorelei_after")
    expect(flag(C.FLAG_KANTO_HIDE_ICEFALL_CAVE_ROCKETS), "rockets gone")
    expect(not flag(C.FLAG_KANTO_HIDE_LORELEI_IN_HER_HOUSE), "she is home now")
    warp(C.MAP_FOUR_ISLAND_ICEFALL_CAVE_BACK, 12, 20)
    step(KEY.UP); step(KEY.UP); wait(40)
    expect(hascontrol(), "no second scene")
    warp(C.MAP_FOUR_ISLAND_LORELEIS_HOUSE, 4, 6)
    local o = lorelei()
    expect(o ~= nil, "she is in her house")
    if o then
        expect(keTalkToGfx(keGfx("KANTO_LORELEI")), "talking to her")
        shot("kslt_lorelei_house")
        dismiss()
    end
end)
