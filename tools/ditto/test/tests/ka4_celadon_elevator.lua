-- Celadon Dept. Store elevator: from 1F, choose 5F and walk out on 5F; leaving without
-- choosing returns the player to the floor they came from.
local function useElevator(ups)
    expect(go(0, 3), "walked to the elevator panel (" .. where() .. ")")
    face(KEY.UP)
    interact()
    expect(untilmenu(), "the floor menu opens")
    if ups > 0 then press(KEY.UP, ups, 8) else press(KEY.DOWN, 1, 8) end -- DOWN from 1F: EXIT
    hold(KEY.A, 4)
    for _ = 1, 300 do if hascontrol() then break end wait(1) end
end

test(function()
    newgame()
    warp(C.MAP_CELADON_CITY_DEPARTMENT_STORE_1F, 6, 3)
    expect(go(6, 2), "1F: walked to the elevator door (" .. where() .. ")")
    pushwarp(KEY.UP)
    expect(at(C.MAP_CELADON_CITY_DEPARTMENT_STORE_ELEVATOR), "entered the elevator from 1F (" .. where() .. ")")
    useElevator(4)
    shot("ka4_celadon_elevator")
    expect(go(2, 5) or go(2, 6), "walked to the elevator doors (" .. where() .. ")")
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_CELADON_CITY_DEPARTMENT_STORE_5F), "came out on 5F (" .. where() .. ")")

    -- in again from 5F, out without choosing: still 5F
    expect(go(6, 2), "5F: walked to the elevator door (" .. where() .. ")")
    pushwarp(KEY.UP)
    expect(at(C.MAP_CELADON_CITY_DEPARTMENT_STORE_ELEVATOR), "entered the elevator from 5F")
    expect(go(2, 5) or go(2, 6), "walked to the elevator doors (" .. where() .. ")")
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_CELADON_CITY_DEPARTMENT_STORE_5F), "came back out on 5F (" .. where() .. ")")
end)
