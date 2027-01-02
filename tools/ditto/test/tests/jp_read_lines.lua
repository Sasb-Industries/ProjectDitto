-- The read-through of Johto's lines: the people whose news goes stale once TEAM ROCKET's base in
-- MAHOGANY is cleared say something new, and a few rewritten lines are there (screenshots).
-- Where the local object nearest (x, y) stands now (a wanderer leaves its tile).
local function jpreadWho(x, y)
    local bx, by, best = nil, nil, 5
    for i = 0, 15 do
        local o = sym("gObjectEvents") + i * 0x24
        if emu:read8(o) & 1 ~= 0 and emu:read8(o + 8) ~= 255 then
            local ox, oy = emu:read16(o + 0x10) - 7, emu:read16(o + 0x12) - 7
            local d = math.abs(ox - x) + math.abs(oy - y)
            if d < best then bx, by, best = ox, oy, d end
        end
    end
    return bx, by
end

local function hear(map, x, y, px, py, word, name)
    warp(map, px, py); wait(90)
    dismiss(900)                          -- Bill's scene, once, in ECRUTEAK's Center
    local talked = false
    for _ = 1, 6 do                       -- some of them wander
        talkto(x, y); wait(100)
        talked = not hascontrol()
        if talked then break end
        local ox, oy = jpreadWho(x, y)
        if ox then x, y = ox, oy end
    end
    expect(talked, "talked: " .. name)
    shot("jpread_" .. name)
    expect(keMessage():find(word, 1, true) ~= nil, name .. ": " .. word .. " (" .. keMessage() .. ")")
    dismiss(300)
end

test(function()
    newgame()
    kjtBeatAll()
    hear(C.MAP_ECRUTEAK_POKECENTER_1F, 7, 1, 7, 4, "conspiracy. I know", "gymguide_before")
    hear(C.MAP_LAKE_OF_RAGE, 36, 13, 36, 14, "connection", "lake_before")
    setflag(C.FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED)
    hear(C.MAP_ECRUTEAK_POKECENTER_1F, 7, 1, 7, 4, "just like I said", "gymguide_after")
    hear(C.MAP_LAKE_OF_RAGE, 36, 13, 36, 14, "in peace", "lake_after")
    hear(C.MAP_MAHOGANY_POKECENTER_1F, 7, 2, 7, 5, "never noticed", "mahogany_after")
end)
