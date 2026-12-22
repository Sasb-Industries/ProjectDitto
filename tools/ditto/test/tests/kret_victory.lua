-- Kanto return: Victory Road's rock barriers stay shut until a Strength boulder is pushed onto their
-- switch, each pushed with real inputs; 3F's boulder falls onto 2F; entering Route 23 resets them.
local function open(x, y)
    local w = emu:read32(SYM.gBackupMapLayout)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    return (emu:read16(grid + 2 * ((y + 7) * w + x + 7)) >> 10) & 3 == 0
end

local function solve(mapConst, start, keys, flagc, bx, by, name, sx, sy)
    warp(mapConst, start[1], start[2])
    keBeatKantoTrainers()
    setflag(C.FLAG_SYS_USE_STRENGTH)
    expect(not flag(flagc) and not open(bx, by), name .. ": barrier shut")
    shot("kret_vr_" .. name .. "_shut")
    expect(kretPush(keys), name .. ": pushed the boulder (" .. where() .. ")")
    kretAdvance(30)
    expect(flag(flagc), name .. ": switch pressed, boulder at switch: " .. tostring(kretBoulder(sx, sy)))
    expect(open(bx, by) and open(bx, by + 1), name .. ": barrier open")
    shot("kret_vr_" .. name .. "_open")
end

test(function()
    kretStart(8)
    warp(C.MAP_ROUTE23, 5, 30)
    solve(C.MAP_KANTO_VICTORY_ROAD_1F, {11, 20}, "ULLLLLUURDDLDRRRRRRRRRDRRUUUULURRRRRRRRRRRRRDRRUUULLUURRURRD",
        C.FLAG_KANTO_STORY_VR_SWITCH_1F, 12, 14, "1f", 20, 16)
    solve(C.MAP_VICTORY_ROAD_2F, {1, 9}, "DRDDDDRDDRRRDDRDLLLULLDDRDLLL",
        C.FLAG_KANTO_STORY_VR_SWITCH_2F_A, 13, 10, "2f_a", 2, 19)
    solve(C.MAP_VICTORY_ROAD_3F, {34, 9}, "UUULLUUUURULLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLULLDDRDLLLLLLLLLLULDDDDDDLDR",
        C.FLAG_KANTO_STORY_VR_SWITCH_3F, 12, 12, "3f", 7, 7)
    -- 3F's boulder by the hole falls onto 2F
    warp(C.MAP_VICTORY_ROAD_3F, 32, 18)
    setflag(C.FLAG_SYS_USE_STRENGTH)
    expect(kretBoulder(33, 18), "3F boulder by the hole")
    expect(kretPush("R"), "pushed into the hole")
    wait(60)
    expect(flag(C.FLAG_KANTO_HIDE_VICTORY_ROAD_3F_BOULDER) and not flag(C.FLAG_KANTO_HIDE_VICTORY_ROAD_2F_BOULDER),
        "it fell: gone on 3F, revealed on 2F")
    solve(C.MAP_VICTORY_ROAD_2F, {34, 19}, "LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL",
        C.FLAG_KANTO_STORY_VR_SWITCH_2F_B, 33, 16, "2f_b", 14, 19)
    warp(C.MAP_VICTORY_ROAD_2F, 1, 9)
    expect(open(13, 10) and open(33, 16), "barriers stay open on re-entry")
    warp(C.MAP_ROUTE23, 5, 30)
    expect(not flag(C.FLAG_KANTO_STORY_VR_SWITCH_1F) and not flag(C.FLAG_KANTO_STORY_VR_SWITCH_2F_A)
        and not flag(C.FLAG_KANTO_HIDE_VICTORY_ROAD_3F_BOULDER) and flag(C.FLAG_KANTO_HIDE_VICTORY_ROAD_2F_BOULDER),
        "entering Route 23 resets the switches and boulders")
end)
