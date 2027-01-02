-- AREA 1: ELM's aide gives the EGG and walks out of the Pokemon Center, round a player who stands
-- between him and the door.
local sides = {
    {name = "below", x = 4, y = 4, key = KEY.UP},
    {name = "left", x = 3, y = 3, key = KEY.RIGHT},
    {name = "right", x = 5, y = 3, key = KEY.LEFT},
}
test(function()
    ja1Start()
    setflag(C.FLAG_BADGE_JOHTO_1_GET)
    for _, s in ipairs(sides) do
        clearflag(C.FLAG_JOHTO_A1_GOT_TOGEPI_EGG)
        warp(C.MAP_NEW_BARK_TOWN, 8, 10)
        warp(C.MAP_VIOLET_POKECENTER_1F, s.x, s.y)
        wait(30)
        local party = ja1PartyCount()
        face(s.key); interact()
        local n, shots = 0, 0
        while not hascontrol() and n < 120 do
            hold(KEY.A, 4)
            for i = 1, 4 do
                wait(6)
                local ax, ay = ka1Object(5)
                if ay and ay > 3 and shots < 4 then shots = shots + 1; shot("jp1_aide_" .. s.name .. "_" .. shots) end
            end
            n = n + 1
        end
        wait(20)
        expect(ja1PartyCount() == party + 1, s.name .. ": the EGG joined")
        expect(ka1Object(5) == nil, s.name .. ": the aide left")
        expect(flag(C.FLAG_JOHTO_HIDE_ELMS_AIDE_IN_VIOLET_POKEMON_CENTER), s.name .. ": hidden for good")
    end
    badsteps()
end)
