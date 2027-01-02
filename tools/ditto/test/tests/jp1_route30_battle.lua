-- AREA 1: the battle in progress on Route 30: each RATTATA tackles in turn, and both go back.
test(function()
    ja1Start()
    warp(C.MAP_ROUTE_30, 5, 27)
    wait(30)
    face(KEY.UP); interact()
    local n, up, down = 0, false, false
    while not hascontrol() and n < 60 do
        hold(KEY.A, 4)
        for i = 1, 12 do
            wait(2)
            local _, a = ka1Object(7)
            local _, b = ka1Object(6)
            if a == 24 and not up then up = true; shot("jp1_r30_tackle_up") end
            if b == 25 and not down then down = true; shot("jp1_r30_tackle_down") end
        end
        n = n + 1
    end
    wait(30)
    expect(up and down, "both tackled")
    local _, a = ka1Object(7)
    local _, b = ka1Object(6)
    expect(a == 25 and b == 24, "both back: " .. tostring(a) .. " " .. tostring(b))
    shot("jp1_r30_done")
end)
