-- A Kanto Pokemon Center's escalator moves with its own steps, both ways, and the floor in
-- front of it stays floor (it used to turn into Hoenn's escalator tiles).
test(function()
    newgame()
    warp(C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F, 2, 6)
    local function around(x, y)
        local t = {}
        for j = -1, 1 do for i = -1, 1 do t[#t + 1] = string.format("%x", (tile(x + i, y + j))) end end
        return table.concat(t, " ")
    end
    local function ride(dir, name, x, y, to)
        wait(90); face(dir); wait(20)
        local m, seen, bad = map(), {}, nil
        hold(dir, 8)
        for i = 1, 90 do
            if map() ~= m then break end
            local a = around(x, y); seen[a] = true
            for id in a:gmatch("%x+") do
                local n = tonumber(id, 16)
                if n >= 0x282 and n <= 0x28D or n >= 0x2A0 and n <= 0x2AC then bad = a end
            end
            if i % 12 == 0 then shot("kfix_esc_" .. name .. "_" .. (i // 12)) end
            wait(1)
        end
        local n = 0; for _ in pairs(seen) do n = n + 1 end
        expect(n >= 3, name .. ": the steps move (" .. n .. " pictures)")
        expect(not bad, name .. ": no Hoenn tile appears " .. tostring(bad))
        for _ = 1, 60 do if hascontrol() then break end wait(10) end
        expect(at(to), name .. ": arrived (" .. where() .. ")")
        shot("kfix_esc_" .. name .. "_end")
    end
    ride(KEY.LEFT, "up", 1, 6, C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_2F)
    ride(KEY.LEFT, "down", 1, 6, C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F)
end)
