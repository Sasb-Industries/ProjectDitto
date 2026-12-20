-- FireRed's townspeople in the ten Kanto towns (tools/ditto/import_frlg_events.py): a
-- screenshot of each town from outside its Pokemon Center or Mart, with checks that people
-- are there, none stands in a wall or in water, and their palettes fit the NPC pool.
-- Look at the screenshots: right sprites, right colours.
local TOWNS = {
    -- name, map, x, y (a walkable tile near the middle of town)
    {"pallet", C.MAP_PALLET_TOWN, 10, 12},
    {"viridian", C.MAP_VIRIDIAN_CITY, 26, 27},
    {"pewter", C.MAP_PEWTER_CITY, 17, 26},
    {"cerulean", C.MAP_CERULEAN_CITY, 22, 20},
    {"vermilion", C.MAP_VERMILION_CITY, 15, 7},
    {"lavender", C.MAP_LAVENDER_TOWN, 6, 6},
    {"celadon", C.MAP_CELADON_CITY, 48, 12},
    {"fuchsia", C.MAP_FUCHSIA_CITY, 37, 18},
    {"saffron", C.MAP_SAFFRON_CITY, 24, 39},
    {"cinnabar", C.MAP_CINNABAR_ISLAND, 14, 12},
}

-- Graphics that may stand on a blocked or water tile: map furniture and obstacles.
local KE_ANYWHERE = {CUTTABLE_TREE = true, BREAKABLE_ROCK = true, PUSHABLE_BOULDER = true}

test(function()
    newgame()
    local anywhere = {}
    for name in pairs(KE_ANYWHERE) do anywhere[keGfx(name)] = true end
    for _, t in ipairs(TOWNS) do
        local name, m, x, y = table.unpack(t)
        warp(m, x, y); wait(90)
        shot("kanto_events_town_" .. name)
        local objs = keObjects()
        local people = 0
        for _, o in ipairs(objs) do
            if not o.invisible and o.gid >= keGfx("KANTO_RS_BRENDAN") then people = people + 1 end
            local v = keTile(o.x, o.y)
            if not o.invisible and not anywhere[o.gid] and o.localId ~= 0xFF and v then
                expect((v >> 10) & 3 == 0 and v >> 12 ~= 1,
                    name .. ": object (gid " .. o.gid .. ") at (" .. o.x .. "," .. o.y .. ") stands on open ground (tile " .. string.format("%04x", v) .. ")")
            end
        end
        expect(people > 0, name .. ": FireRed people are on screen (" .. people .. " of " .. #objs .. " objects)")
        local n, ok = kePalettes()
        expect(ok and n <= 8, name .. ": the NPC palettes fit the pool (" .. n .. " palettes)")
        log(name .. ": " .. n .. " NPC palettes in use")
    end
end)
