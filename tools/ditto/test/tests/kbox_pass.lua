-- The Frontier Pass without the battle record: opens from the start menu, every area is reachable,
-- and it closes again.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_FRONTIER_PASS)
    givemon(C.SPECIES_PIKACHU, 20)
    hold(KEY.START, 4); wait(40)
    for _ = 1, 2 do press(KEY.DOWN, 1, 12) end    -- POKEMON, BAG, TEST
    hold(KEY.A, 4); wait(200)
    shot("kbox_pass_1_open")
    local n = 1
    for _, k in ipairs({KEY.RIGHT, KEY.RIGHT, KEY.DOWN, KEY.DOWN, KEY.LEFT, KEY.LEFT, KEY.UP}) do
        hold(k, 40); wait(30); n = n + 1
        shot("kbox_pass_" .. n .. "_cursor")
    end
    for _ = 1, 3 do hold(KEY.B, 4); wait(90) end
    dismiss()
    expect(hascontrol(), "closed again, back in control")
end)
