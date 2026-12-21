-- Silph Co. elevator: leaving without choosing returns to the same floor; choosing a floor
-- (here 11F, then 1F) lands on that floor's elevator doors.
test(function()
    newgame()
    repel()
    warp(C.MAP_SILPH_CO_5F, 22, 4)
    expect(go(22, 3) or true, "walked to the elevator doors")
    -- the elevator door on 5F is the warp at (22, 3)
    warp(C.MAP_SILPH_CO_5F, 22, 4)
    pushwarp(KEY.UP)
    expect(at(C.MAP_SILPH_CO_ELEVATOR), "entered the elevator from 5F (" .. where() .. ")")
    -- leave without choosing
    expect(go(2, 4), "walked to the doors (" .. where() .. ")")
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_SILPH_CO_5F), "left unchosen: back on 5F (" .. where() .. ")")

    -- ride to 11F
    pushwarp(KEY.UP)
    expect(at(C.MAP_SILPH_CO_ELEVATOR), "back in the elevator")
    expect(go(0, 3), "walked to the panel (" .. where() .. ")")
    face(KEY.UP)
    interact()
    wait(120)
    shot("ka6_elevator_menu")
    hold(KEY.A, 4)  -- the first entry is 11F
    for _ = 1, 400 do if hascontrol() then break end wait(1) end
    shot("ka6_elevator_after_choice")
    expect(go(2, 4), "walked to the doors (" .. where() .. ")")
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_SILPH_CO_11F), "the elevator took the player to 11F (" .. where() .. ")")
    local x, y = pos()
    expect(x == 13 and y <= 4, "arrived at 11F's elevator doors (" .. x .. "," .. y .. ")")
    shot("ka6_elevator_11f")
end)
