-- GRANDMA in the New Bark house (greeting, stove and sink) and the Cianwood seer's one line.
local function read(tag)
    hold(KEY.A, 4); wait(150)
    shot("jans_" .. tag)
    for _ = 1, 8 do if hascontrol() then break end; hold(KEY.A, 4); wait(120) end
    dismiss()
end

test(function()
    ja9Ready()
    warp(C.MAP_POKE_SEERS_HOUSE, 2, 4)
    face(KEY.UP); read("seer")
    expect(hascontrol(), "seer done")
    warp(C.MAP_PLAYERS_HOUSE_1F, 8, 4)
    wait(60); shot("jans_house")
    warp(C.MAP_PLAYERS_HOUSE_1F, 7, 5)
    wait(60)
    face(KEY.UP); interact(); wait(150); shot("jans_grandma")
    for _ = 1, 12 do if hascontrol() then break end; hold(KEY.A, 4); wait(150) end
    dismiss()
    warp(C.MAP_PLAYERS_HOUSE_1F, 1, 2)
    face(KEY.UP); interact(); wait(150); shot("jans_sink"); dismiss()
end)
