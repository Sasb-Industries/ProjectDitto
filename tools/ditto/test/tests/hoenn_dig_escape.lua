-- Dig used as an Escape Rope still works in caves, including Tidal Hollow from either end.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_RHYDON, 50, C.MOVE_DIG)

    local function digOut(label)
        partymove(0, 0)
        shot("hoenn_dig_" .. label .. "_prompt")
        -- "Escape from here and return to ...?" is the party menu's own yes/no box.
        local m = map()
        for _ = 1, 8 do
            if map() ~= m or overworld() then break end
            hold(KEY.A, 4); wait(40)
        end
        for _ = 1, 500 do if map() ~= m then break end wait(1) end
        wait(150); dismiss()
        shot("hoenn_dig_" .. label .. "_out")
    end

    -- Granite Cave, entered on foot from Route 106.
    warp(C.MAP_ROUTE106, 48, 17)
    local m = map()
    hold(KEY.UP, 20)
    expect(leftmap(m) and at(C.MAP_GRANITE_CAVE_1F), "into Granite Cave from Route 106 (" .. where() .. ")")
    digOut("granite")
    expect(at(C.MAP_ROUTE106) and control(), "Dig escapes Granite Cave to Route 106 (" .. where() .. ")")

    -- Tidal Hollow from the Hoenn end.
    warp(C.MAP_ROUTE135, 5, 15)
    m = map(); step(KEY.UP)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_EAST), "into Tidal Hollow from Route 135 (" .. where() .. ")")
    digOut("tidal_east")
    expect(at(C.MAP_ROUTE135, 5, 15) and control(), "Dig escapes to Route 135 in front of the cave (" .. where() .. ")")

    -- Tidal Hollow from the Kanto end.
    warp(C.MAP_ROUTE21_TIDAL_ISLE, 9, 13)
    m = map(); step(KEY.UP)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_WEST), "into Tidal Hollow from the Tidal Isle (" .. where() .. ")")
    digOut("tidal_west")
    expect(at(C.MAP_ROUTE21_TIDAL_ISLE, 9, 13) and control(), "Dig escapes to the Tidal Isle in front of the cave (" .. where() .. ")")
end)
