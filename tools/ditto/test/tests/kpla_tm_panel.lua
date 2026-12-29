-- A TM in a shop shows its move's name, power and accuracy in the details panel
-- (BuyMenuGetMoveDetails in src/shop.c); other goods and CANCEL keep their description.
-- Celadon's list starts TM03 Water Pulse, TM04 Calm Mind, TM05 Roar, TM06 Toxic, TM08 Bulk Up, TM09 Bullet Seed.
-- Screenshots: build/ditto-test/kpla_tm_panel_*.png, to be looked at.
test(function()
    newgame()
    warp(C.MAP_CELADON_CITY_DEPARTMENT_STORE_2F, 3, 8); wait(60)
    local ok = false
    for _, a in ipairs({{2, 0, KEY.LEFT}, {0, 2, KEY.UP}, {0, -2, KEY.DOWN}}) do
        if go(1 + a[1], 6 + a[2], {replans = 8}) then face(a[3]); interact(); ok = true; break end
    end
    expect(ok, "reached the TM clerk")
    wait(100); hold(KEY.A, 4); wait(100); hold(KEY.A, 4); wait(150)
    for n, name in ipairs({"water_pulse", "calm_mind", "roar", "toxic"}) do
        wait(30); shot("kpla_tm_panel_" .. name)
        hold(KEY.DOWN, 4); wait(20)
    end
    hold(KEY.A, 4); wait(200); shot("kpla_tm_panel_buying")
    for _ = 1, 3 do hold(KEY.B, 4); wait(150) end
    for _ = 1, 8 do if hascontrol() then break end; press(KEY.B, 1, 60) end
    expect(hascontrol(), "out of the shop")
end)
