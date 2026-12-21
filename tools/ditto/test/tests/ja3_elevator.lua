-- Goldenrod Dept. Store elevator: leaving unchosen returns to the same floor; choosing a floor (6F, then
-- B1F) from the scrolling list lands on that floor's elevator doors.
test(function()
    ja3Ready()
    warp(C.MAP_GOLDENROD_DEPT_STORE_1F, 2, 1); wait(30)
    pushwarp(KEY.UP)
    expect(at(C.MAP_GOLDENROD_DEPT_STORE_ELEVATOR), "entered the elevator from 1F (" .. where() .. ")")
    expect(go(2, 2), "walked to the doors (" .. where() .. ")")
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_GOLDENROD_DEPT_STORE_1F), "left unchosen: back on 1F (" .. where() .. ")")
    local function ride(downs, map, tag)
        pushwarp(KEY.UP)
        expect(at(C.MAP_GOLDENROD_DEPT_STORE_ELEVATOR), "in the elevator")
        expect(go(3, 1), "walked to the panel (" .. where() .. ")")
        face(KEY.UP); interact(); wait(120)
        shot("ja3_elev_menu_" .. tag)
        for _ = 1, downs do hold(KEY.DOWN, 4); wait(12) end
        hold(KEY.A, 4)
        for _ = 1, 400 do if hascontrol() then break end wait(1) end
        expect(go(2, 2), "walked to the doors (" .. where() .. ")")
        pushwarp(KEY.DOWN)
        expect(at(map), "arrived on the chosen floor " .. tag .. " (" .. where() .. ")")
        shot("ja3_elev_arrive_" .. tag)
    end
    ride(0, C.MAP_GOLDENROD_DEPT_STORE_6F, "6F")
    ride(6, C.MAP_GOLDENROD_DEPT_STORE_B1F, "B1F")
    -- the button beside the door: a sign that plays a sound and goes nowhere
    warp(C.MAP_GOLDENROD_DEPT_STORE_3F, 3, 1); wait(30)
    face(KEY.UP); interact(); wait(60)
    expect(at(C.MAP_GOLDENROD_DEPT_STORE_3F) and hascontrol(), "button pressed without a menu")
end)
