-- The TOWN MAP: MOM hands it over at the end of the TV report that runs when the player first comes down after
-- setting the clock. It cannot be walked past and does not repeat.
test(function()
    newgame()
    setflag(C.FLAG_SET_WALL_CLOCK)
    setvar(C.VAR_LITTLEROOT_INTRO_STATE, 6)
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 8, 2)
    local seen = false
    for i = 1, 60 do
        hold(KEY.A, 4); wait(60)
        if i > 3 and hascontrol() and var(C.VAR_LITTLEROOT_INTRO_STATE) == 7 then seen = true break end
        if i % 3 == 0 then shot("kan3_townmap_" .. (i // 3)) end
    end
    expect(seen, "the report ran to the end (" .. where() .. ")")
    shot("kan3_townmap_done")
    expect(ka7Count(C.ITEM_TOWN_MAP) == 1, "one TOWN MAP")
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 4, 4)
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 8, 2)
    wait(120)
    expect(hascontrol() and ka7Count(C.ITEM_TOWN_MAP) == 1, "no second scene, still one")
end)
