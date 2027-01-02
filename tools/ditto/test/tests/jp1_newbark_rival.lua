-- AREA 1: SILVER at ELM's window in New Bark, as in Crystal: the player is pushed down a step, he
-- follows into their place, then shoves them two tiles while stepping back to his own. He must end
-- on his own tile, not inside the lab's wall.
test(function()
    ja1Start()
    warp(C.MAP_NEW_BARK_TOWN, 2, 2)
    wait(30)
    face(KEY.RIGHT)
    interact()
    shot("jp1_nb_0")
    local n = 0
    while not hascontrol() and n < 60 do
        hold(KEY.A, 4)
        for i = 1, 4 do wait(5); local x, y = pos(); if y ~= 2 then shot("jp1_nb_move_" .. n .. "_" .. i) end end
        n = n + 1
    end
    wait(30)
    local x, y = pos()
    expect(x == 2 and y == 5, "player shoved to (2,5): " .. where())
    local rx, ry = ka1Object(3)
    expect(rx == 3 and ry == 2, "SILVER back on his tile (" .. tostring(rx) .. "," .. tostring(ry) .. ")")
    shot("jp1_nb_done")
end)
