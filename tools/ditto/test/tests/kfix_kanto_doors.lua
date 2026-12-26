-- Kanto doors whose tile number is also a Hoenn door's: walking in must not play Hoenn's door
-- over the wall (Oak's lab turned black). The animation copies itself to the last 8 tiles of
-- the map's tile memory, so those must not change.
test(function()
    newgame()
    local function vram()
        local t = {}
        for i = 0, 8 * 32 - 4, 4 do t[#t + 1] = emu:read32(0x06000000 + 1016 * 32 + i) end
        return table.concat(t, ",")
    end
    local function enter(m, x, y, name, hoenn)
        warp(m, x, y + 1); wait(20)
        local before, changed = vram(), false
        hold(KEY.UP, 6)
        for i = 1, 24 do
            if map() ~= m then break end
            if vram() ~= before then changed = true end
            if i == 8 then shot("kfix_door_" .. name) end
            wait(1)
        end
        expect(changed == (hoenn == true), name .. (hoenn and ": a Hoenn door opens (the test sees it)" or ": no Hoenn door is drawn"))
        wait(120)
        expect(map() ~= m, name .. ": and the player goes in (" .. where() .. ")")
    end
    enter(C.MAP_PETALBURG_CITY, 7, 5, "petalburg", true)
    enter(C.MAP_ONE_ISLAND, 19, 9, "one_island")
    enter(C.MAP_ONE_ISLAND, 8, 11, "one_island_2")
    enter(C.MAP_SEVEN_ISLAND, 11, 9, "seven_island")
    enter(C.MAP_PALLET_TOWN, 16, 13, "oaks_lab") -- last: a scene starts inside
end)
