-- AREA 1: EARL walks the player to his Academy, from whichever side he was asked.
local sides = {
    {name = "below", x = 13, y = 17, key = KEY.UP},
    {name = "left", x = 12, y = 16, key = KEY.RIGHT},
    {name = "right", x = 14, y = 16, key = KEY.LEFT},
    {name = "above", x = 13, y = 15, key = KEY.DOWN},
}
test(function()
    ja1Start()
    for i, s in ipairs(sides) do
        clearflag(C.FLAG_JOHTO_HIDE_VIOLET_CITY_EARL)
        setflag(C.FLAG_JOHTO_HIDE_EARLS_ACADEMY_EARL)
        warp(C.MAP_NEW_BARK_TOWN, 8, 10)
        warp(C.MAP_VIOLET_CITY, s.x, s.y)
        wait(30)
        face(s.key); interact()
        local n = 0
        while not hascontrol() and n < 200 do
            hold(KEY.B, 4) -- B answers NO: he takes the player along
            wait(20)
            n = n + 1
            if n % (i == 1 and 4 or 14) == 2 then shot("jp1_earl_" .. s.name .. "_" .. n) end
        end
        wait(30)
        local x, y = pos()
        expect(x == 30 and y == 19, s.name .. ": the player stands at the Academy: " .. where())
        expect(flag(C.FLAG_JOHTO_HIDE_VIOLET_CITY_EARL) and not flag(C.FLAG_JOHTO_HIDE_EARLS_ACADEMY_EARL), s.name .. ": EARL is inside")
        shot("jp1_earl_" .. s.name .. "_done")
    end
    badsteps()
end)
