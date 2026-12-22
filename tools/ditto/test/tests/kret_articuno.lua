-- Kanto return: ARTICUNO on Seafoam B4F's ice ledge, reached from the water only with ROCK CLIMB;
-- running from it brings it back next time, beating it removes it for good.
local function climb(name)
    face(KEY.UP); interact(); wait(170); press(KEY.A, 1, 10)
    local n = 0
    for _ = 1, 120 do
        hold(KEY.B, 2); wait(4)
        n = n + 1
        if name then shot("kret_articuno_climbing_" .. name .. "_" .. n) end
        if hascontrol() then break end
    end
    wait(20)
end

local function meet(name)
    expect(go(9, 3), "walked to ARTICUNO (" .. where() .. ")")
    face(KEY.UP)
    hold(KEY.A, 4); wait(150)
    shot("kret_articuno_" .. name)
end

test(function()
    kretStart(8)
    setflag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT)
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 14, 8)
    expect(not go(10, 5, {replans = 3}), "no way to the shelf on foot (" .. where() .. ")")
    expect(goany(10, 5), "surfed to the water under the rocks (" .. where() .. ")")
    shot("kret_articuno_shelf")
    expect(walk(KEY.UP, 1) == 0, "the rock face cannot be walked up (" .. where() .. ")")
    expect(surfing(), "still surfing under the rocks")
    climb("up")
    expect(not surfing(), "on foot after climbing")
    expect(at(C.MAP_SEAFOAM_ISLANDS_B4F, 10, 3), "climbed up (" .. where() .. ")")
    shot("kret_articuno_ledge")
    meet("meet")
    for _ = 1, 20 do if ktrEnemy(1) then break end; press(KEY.A, 1, 30) end
    local sp, lv = ktrEnemy(1)
    expect(sp == C.SPECIES_ARTICUNO and lv == 75, "ARTICUNO at 75 (" .. tostring(sp) .. ", " .. tostring(lv) .. ")")
    expect(kretRun(), "ran from it (" .. where() .. ")")
    expect(not flag(C.FLAG_KANTO_STORY_FOUGHT_ARTICUNO) and objat(9, 2) == nil, "it flew away, not fought")
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 10, 3)
    expect(objat(9, 2) ~= nil, "and is back next time")
    meet("again")
    expect(kretFight("kret_articuno_battle"), "battled it")
    kretAdvance()
    shot("kret_articuno_gone")
    expect(flag(C.FLAG_KANTO_STORY_FOUGHT_ARTICUNO) and objat(9, 2) == nil, "beaten and gone")
    warp(C.MAP_SEAFOAM_ISLANDS_B4F, 10, 3)
    expect(objat(9, 2) == nil, "for good")
    -- climbing down is the same face, back into the water
    expect(go(10, 3), "back to the edge")
    face(KEY.DOWN); interact(); wait(170); press(KEY.A, 1, 10)
    for i = 1, 30 do hold(KEY.B, 4); wait(16); if hascontrol() then break end end
    wait(40)
    expect(at(C.MAP_SEAFOAM_ISLANDS_B4F, 10, 5), "and down again (" .. where() .. ")")
    expect(surfing(), "surfing again")
    shot("kret_articuno_down")
    expect(walk(KEY.RIGHT, 1) == 1, "and can surf on (" .. where() .. ")")
end)
