-- Eastern Hoenn is shut at the top of Route 118 until FLAG_DITTO_EAST_HOENN_OPEN.
test(function()
    newgame()
    for _, x in ipairs({57, 58, 59}) do
        warp(C.MAP_ROUTE118, x, 6)
        walk(KEY.UP, 8)
        local px, py = pos()
        expect(at(C.MAP_ROUTE118) and py == 2, "column " .. x .. " is stopped by the debris at y=2 (" .. where() .. ")")
    end
    warp(C.MAP_ROUTE118, 58, 2)
    face(KEY.UP); interact()
    shot("storm_blocker_message")
    expect(dismiss() > 0, "the debris shows a message")

    -- Once the flag is set the way is clear.
    setflag(C.FLAG_DITTO_EAST_HOENN_OPEN)
    warp(C.MAP_ROUTE118, 58, 6)
    walk(KEY.UP, 9)
    expect(at(C.MAP_ROUTE119), "with the flag set the player walks through to Route 119 (" .. where() .. ")")
    shot("storm_blocker_open")
end)
