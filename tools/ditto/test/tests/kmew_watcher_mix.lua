-- Pacifidlog's watcher with one and with two glimpses: every combination names exactly the
-- sightings still to be seen, and only all three bring up the MOONLIGHT line.
-- Screenshots: kmew_mix_*.png.
local SEEN = { {"k", C.FLAG_DITTO_MEW_SEEN_KANTO}, {"j", C.FLAG_DITTO_MEW_SEEN_JOHTO}, {"h", C.FLAG_DITTO_MEW_SEEN_HOENN} }

-- The first characters of the message in the text buffer (letters and spaces only).
local function message()
    local s = ""
    for i = 0, 11 do
        local c = emu:read8(SYM.gStringVar4 + i)
        if c >= 0xBB and c <= 0xD4 then s = s .. string.char(65 + c - 0xBB)
        elseif c >= 0xD5 and c <= 0xEE then s = s .. string.char(97 + c - 0xD5)
        elseif c == 0 then s = s .. " "
        else s = s .. "." end
    end
    return s
end

local FIRST = { ["I can.t see "] = "mirage", ["They say som"] = "k", ["I heard tell"] = "j",
                ["Folks on MT."] = "h", ["You.ve seen "] = "moon" }

test(function()
    newgame()
    for mask = 1, 6 do
        local tag, want = "", "mirage"
        for i, s in ipairs(SEEN) do
            if mask & (1 << (i - 1)) ~= 0 then setflag(s[2]); tag = tag .. s[1]
            else clearflag(s[2]); want = want .. " " .. s[1] end
        end
        warp(C.MAP_PACIFIDLOG_TOWN_HOUSE5, 9, 5); face(KEY.UP); interact()
        local got, last = {}, nil
        for n = 1, 16 do
            if hascontrol() then break end
            wait(120)
            local m = message()
            if m ~= last then got[#got + 1] = FIRST[m] or ("?" .. m); last = m end
            shot("kmew_mix_" .. tag .. "_" .. n); hold(KEY.A, 4)
        end
        local said = table.concat(got, " ")
        expect(said == want, "seen " .. tag .. ": said '" .. said .. "', want '" .. want .. "'")
        expect(hascontrol(), "seen " .. tag .. ": control back")
    end
end)
