-- The Johto pass, Olivine and Cianwood: new words read in play, the Good Rod man to a player who
-- already has a rod (no "new angler"), and Sailor Huey's after-battle line.
local function read(snap) return ja5Read(snap) end

function ja5Read(snap)
    local seen, last = {}, nil
    for i = 1, 60 do
        local m = ja5Msg()
        if m ~= last and m ~= "" then seen[#seen + 1] = m; last = m end
        if hascontrol() then break end
        if i == 2 then shot(snap) end
        hold(KEY.A, 4); wait(45)
    end
    return table.concat(seen, " | ")
end

local function talk(gfx, snap)
    expect(keTalkToGfx(keGfx(gfx)), "talked to " .. gfx .. " for " .. snap)
    wait(30)
    local t = read(snap)
    log(snap .. ": " .. t)
    return t
end

test(function()
    ja5Ready()
    giveitem(C.ITEM_SUPER_ROD)
    warp(C.MAP_OLIVINE_GOOD_ROD_HOUSE, 2, 5); wait(30)
    local t = talk("KANTO_FISHER", "jp4_rod")
    expect(t:find("fine ROD", 1, true) ~= nil and t:find("new angler", 1, true) == nil, "a rod owner (" .. t .. ")")

    local huey = ktrFlag(kjtId("TRAINER_JOHTO_SAILOR_HUEY1"))
    setflag(huey)
    warp(C.MAP_OLIVINE_LIGHTHOUSE_2F, 10, 3); wait(30)
    face(KEY.LEFT); interact(); wait(30)
    t = read("jp4_huey")
    expect(t:find("sail the seas", 1, true) ~= nil, "Huey after (" .. t .. ")")

    warp(C.MAP_OLIVINE_CAFE, 4, 5); wait(30)
    t = talk("SAILOR", "jp4_cafe")
    expect(t:find("drink", 1, true) ~= nil, "the sailor (" .. t .. ")")

    warp(C.MAP_CIANWOOD_POKECENTER_1F, 5, 5); wait(30)
    talk("KANTO_GYM_GUY", "jp4_cian_guide")

    setflag(C.FLAG_BADGE_JOHTO_5_GET)
    warp(C.MAP_CIANWOOD_CITY, 10, 47); wait(30)
    t = talk("POKEFAN_F", "jp4_wife")
    expect(t:find("SCOPE LENS", 1, true) ~= nil and t:find("FLY already", 1, true) == nil, "Chuck's wife (" .. t .. ")")

    setflag(C.FLAG_JOHTO_STORY_AMPHY_CURED); clearflag(C.FLAG_JOHTO_HIDE_OLIVINE_GYM_JASMINE)
    warp(C.MAP_OLIVINE_GYM, 7, 12); wait(30)
    t = talk("KANTO_GYM_GUY", "jp4_olivine_guide")
    expect(t:find("fire", 1, true) ~= nil, "gym guide hint (" .. t .. ")")
end)
