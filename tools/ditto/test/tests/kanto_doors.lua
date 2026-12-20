-- Kanto doors and exits on the story spine: each building is entered through its real
-- door from the town map and left by its exit mat, and the player has control both ways.
local DOORS = {
    {"pallet_rivals_house", C.MAP_PALLET_TOWN, 15, 7, C.MAP_PALLET_TOWN_RIVALS_HOUSE},
    {"pallet_oaks_lab", C.MAP_PALLET_TOWN, 16, 13, C.MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB},
    {"viridian_center", C.MAP_VIRIDIAN_CITY, 26, 26, C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F},
    {"viridian_mart", C.MAP_VIRIDIAN_CITY, 36, 19, C.MAP_VIRIDIAN_CITY_MART},
    {"pewter_gym", C.MAP_PEWTER_CITY, 15, 16, C.MAP_PEWTER_CITY_GYM},
    {"cerulean_gym", C.MAP_CERULEAN_CITY, 31, 21, C.MAP_CERULEAN_CITY_GYM},
    {"vermilion_gym", C.MAP_VERMILION_CITY, 14, 25, C.MAP_VERMILION_CITY_GYM},
    {"celadon_gym", C.MAP_CELADON_CITY, 11, 30, C.MAP_CELADON_CITY_GYM},
    {"fuchsia_gym", C.MAP_FUCHSIA_CITY, 9, 32, C.MAP_FUCHSIA_CITY_GYM},
    {"saffron_gym", C.MAP_SAFFRON_CITY, 46, 12, C.MAP_SAFFRON_CITY_GYM},
    {"cinnabar_gym", C.MAP_CINNABAR_ISLAND, 20, 4, C.MAP_CINNABAR_ISLAND_GYM},
    {"route2_east_building", C.MAP_ROUTE2, 18, 46, C.MAP_ROUTE2_EAST_BUILDING},
    {"route16_house", C.MAP_ROUTE16, 10, 5, C.MAP_ROUTE16_HOUSE},
    {"fuchsia_wardens_house", C.MAP_FUCHSIA_CITY, 33, 31, C.MAP_FUCHSIA_CITY_WARDENS_HOUSE},
    {"cinnabar_lab", C.MAP_CINNABAR_ISLAND, 8, 9, C.MAP_CINNABAR_ISLAND_POKEMON_LAB_ENTRANCE},
}

test(function()
    newgame()
    -- past Oak's arrival scene, which takes control on entering the lab (ka1_oaks_lab.lua)
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 7)
    for _, d in ipairs(DOORS) do
        local name, city, x, y, interior = d[1], d[2], d[3], d[4], d[5]
        local inside = enterdoor(city, x, y, interior)
        expect(inside, name .. ": the door at (" .. x .. "," .. y .. ") leads inside in control (" .. where() .. ")")
        shot("kanto_door_" .. name .. "_in")
        if inside then
            local out = leavesouth()
            expect(out and at(city, x, y + 1) and hascontrol(),
                name .. ": the exit mat leads back out, one step below the door (" .. where() .. ")")
            wait(30)
            shot("kanto_door_" .. name .. "_out")
        end
    end
end)
