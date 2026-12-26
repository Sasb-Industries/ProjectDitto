-- The nurse asks nothing: one press of A in front of her heals the party, in all three regions.
-- With four stars on the TRAINER CARD she remarks on it once and then heals just the same.
local function heal(name, m, x, y)
    warp(m, x, y); ksevHurt(); face(KEY.UP)
    local hp, max = ksevHP()
    expect(hp < max, name .. ": hurt (" .. hp .. "/" .. max .. ")")
    hold(KEY.A, 4)
    for i = 1, 60 do
        if i == 5 then shot("kpla_nurse_" .. name) end
        wait(10); hp, max = ksevHP()
        if hp == max then break end
    end
    expect(hp == max, name .. ": healed without another key (" .. hp .. "/" .. max .. ")")
    wait(120); shot("kpla_nurse_" .. name .. "_after")
    dismiss()
    expect(hascontrol(), name .. ": and lets go")
end
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 80, C.MOVE_SURF)
    heal("hoenn", C.MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 7, 4)
    heal("kanto", C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F, 7, 4)
    heal("johto", C.MAP_CHERRYGROVE_POKECENTER_1F, 3, 3)
end)
