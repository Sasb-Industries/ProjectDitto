-- The great pillar of Sprout Tower and Tin Tower sways, as in Crystal: its tiles change every 16 frames
-- and come back to where they were after 128. Its picture is made by retile_johto.py (frames).
test(function()
    newgame()
    local function look(from, count)
        local s = {}
        for t = from, from + count - 1 do
            for i = 0, 7 do s[#s + 1] = emu:read32(0x06000000 + t * 32 + i * 4) end
        end
        return table.concat(s, ",")
    end
    for _, m in ipairs({ { C.MAP_SPROUT_TOWER_1F, 9, 10, "sprout" }, { C.MAP_TIN_TOWER_2F, 9, 10, "tin" } }) do
        warp(m[1], m[2], m[3]); wait(60)
        local seen, n, first = {}, 0, look(640, 200)
        for k = 1, 8 do
            local l = look(640, 200)
            if not seen[l] then seen[l] = true; n = n + 1 end
            shot("jp_sway_" .. m[4] .. k)
            wait(16)
        end
        expect(n >= 5, m[4] .. ": the pillar has " .. n .. " looks")
        expect(look(640, 200) == first, m[4] .. ": back where it was after a whole sway")
    end
end)
