-- End-to-end playthrough, part 15: with INDIGO won and CELIO's RUBY and SAPPHIRE, back to the mainland
-- and down through Cerulean Cave to MEWTWO. Loads state 14, saves state 15.
MAX_FRAMES = 60 * 60 * 300

local function press1(n)
    for _ = 1, n do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(60)
end

-- From a harbor's sailor: page one is Vermilion, One, Two, Three, MORE; page two Four to Seven, MORE.
local function sail(harbor, dest, four, one, name)
    expect(ke2eTo(harbor, 8, 5), "walked to the sailor in " .. harbor .. " (" .. where() .. ")")
    face(KEY.DOWN); hold(KEY.A, 4); wait(240)
    if name then ke2eShot(name) end
    if four then press1(4); press1(four) else press1(one) end
    ksstRun("e2e_sail", 100)
    wait(60)
    expect(ke2eHere() == dest, "sailed to " .. dest .. " (" .. where() .. ")")
    repel()
end

test(function()
    ke2eLoad(14)
    repel(); ke2eHeal()
    expect(flag(C.FLAG_DITTO_SAPPHIRE_DELIVERED), "CELIO has the SAPPHIRE")
    sail("SevenIsland_Harbor", "VermilionCity", nil, 0)
    expect(ke2e2Fly(KE2E2_FLY.cerulean, C.MAP_CERULEAN_CITY), "flew to Cerulean (" .. where() .. ")")
    local function down(x, y, dest)
        repel()
        ke2eUseWarp(x, y)
        if not at(dest) then
            ke2e2Walk(x, y)
            for _, d in ipairs({{KEY.DOWN, KEY.UP}, {KEY.UP, KEY.DOWN}, {KEY.LEFT, KEY.RIGHT}, {KEY.RIGHT, KEY.LEFT}}) do
                if at(dest) then break end
                pushwarp(d[1], 60)
                if not at(dest) and step(d[1]) then step(d[2]) end
                wait(60)
            end
        end
        expect(at(dest), "through the warp at " .. x .. "," .. y .. " (" .. where() .. ")")
    end
    expect(ke2eTo("CeruleanCity", 1, 14), "surfed to the cave (" .. where() .. ")")
    expect(objat(1, 13) == nil, "the guard is gone")
    pushwarp(KEY.UP, 90); wait(60)
    expect(at(C.MAP_CERULEAN_CAVE_1F), "into Cerulean Cave (" .. where() .. ")")
    down(24, 11, C.MAP_CERULEAN_CAVE_2F)
    down(5, 6, C.MAP_CERULEAN_CAVE_1F)
    down(1, 7, C.MAP_CERULEAN_CAVE_B1F)
    repel()
    expect(ke2e2Walk(7, 13), "down through Cerulean Cave to MEWTWO (" .. where() .. ")")
    face(KEY.UP); hold(KEY.A, 4); wait(150)
    ke2eShot("15_mewtwo")
    for _ = 1, 100 do if ktrInBattle() then break end hold(KEY.A, 4); wait(16) end
    wait(300)
    local _, level = ktrEnemy(1)
    expect(level == 85, "MEWTWO at 85 (" .. tostring(level) .. ")")
    kretWin()
    kretAdvance()
    expect(flag(C.FLAG_KANTO_STORY_FOUGHT_MEWTWO) and objat(7, 12) == nil, "beaten and gone")
    ke2eSave(15)
end)
