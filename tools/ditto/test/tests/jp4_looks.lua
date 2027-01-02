-- The Johto pass: sprites that were stand-ins: the twins of Route 37 (drawn as SUDOWOODO), SILVER in
-- OLIVINE (drawn as a swimmer in the water), MOOMOO's herd (DODUO) and AMPHY (ZIGZAGOON).
local function look(name, mapConst, x, y)
    warp(mapConst, x, y); wait(60); shot("jp4_look_" .. name)
end

test(function()
    ja4Ready()
    look("twins", C.MAP_ROUTE_37, 6, 15)
    look("olivine_silver", C.MAP_OLIVINE_CITY, 12, 11)
    look("miltank_route", C.MAP_ROUTE_39, 5, 13)
    look("miltank_barn", C.MAP_ROUTE_39_BARN, 3, 5)
    look("amphy", C.MAP_OLIVINE_LIGHTHOUSE_6F, 9, 10)
end)
