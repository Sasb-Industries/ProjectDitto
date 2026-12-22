-- Each Johto placeholder gym leader (not Falkner: a real battle since area 1), reached on foot from the gym door: talking gives the
-- badge once, and a second talk only says the player already has it.
-- The pit tiles (MB_LADDER) of Ecruteak Gym. Crystal also lists a warp at (6,7), but that
-- tile is floor there and here: it is the one way through.
local ECRUTEAK_PITS = {{2,4},{3,4},{4,4},{6,4},{7,4},{4,5},{2,6},{3,6},{4,6},{5,6},{7,6},{7,7},{2,8},{4,8},{5,8},
    {6,8},{7,8},{2,9},{2,10},{4,10},{5,10},{7,10},{2,11},{7,11},{2,12},{3,12},{4,12},{5,12},{7,12},{7,13}}

-- Slides (or steps) one move on ice: holds the key until the player starts moving, then
-- waits for them to stop. Returns the tile they stop on.
local function slide(dir)
    local x0, y0 = pos()
    emu:setKeys(dir)
    for _ = 1, 40 do
        wait(1)
        local x, y = pos()
        if x ~= x0 or y ~= y0 then break end
    end
    emu:setKeys(0)
    local lx, ly, still = -1, -1, 0
    while still < 20 do
        wait(1)
        local x, y = pos()
        if x == lx and y == ly then still = still + 1 else still = 0; lx, ly = x, y end
    end
    return pos()
end

-- `blocked`: Cianwood's Strength boulders stand in the way (the puzzle needs a Pokemon that
-- knows Strength and is not part of this test), so the walk is skipped and the player is placed
-- below the leader instead. The gyms' trainers are real now; every Johto trainer is marked
-- beaten up front, so walking past one does not start a battle (kjt_gym_trainer fights them).
local function simple(name, town, dx, dy, gym, lx, ly, badge, blocked)
    if not expect(enter(town, dx, dy, gym), name .. ": entered the gym (" .. where() .. ")") then return end
    if blocked then warp(gym, lx, ly + 1); wait(30) end
    local mx, my = pos()
    if not blocked then step(KEY.UP) end -- off the exit mat, so the path never presses south on it
    local ok = blocked or goavoid(lx, ly + 1, {{mx, my}, {mx + 1, my}, {mx - 1, my}})
    expect(ok, name .. ": walked from the door to below the leader at (" .. lx .. "," .. ly + 1 .. ") (" .. where() .. ")")
    if not ok then shot("johto_leader_" .. name .. "_stuck"); return end
    face(KEY.UP)
    badgetalk(name, badge)
end

test(function()
    newgame()
    kjtBeatAll()
    -- Falkner is a real battle now: kjt_gym_trainer and ja1_violet_falkner play it
    simple("bugsy", C.MAP_AZALEA_TOWN, 10, 15, C.MAP_AZALEA_GYM, 5, 7, C.FLAG_BADGE_JOHTO_2_GET)
    -- Whitney, Chuck and Jasmine are real battles now: see ja3_whitney.lua, ja5_cianwood.lua and ja5_spine.lua

    -- Ecruteak: invisible floor; the pits drop the player back at the entrance.
    -- area 4: Ecruteak Gym throws the player out until the Burned Tower beasts are released
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)
    enter(C.MAP_ECRUTEAK_CITY, 6, 27, C.MAP_ECRUTEAK_GYM)
    local ex, ey = pos()
    -- First fall into a pit on purpose.
    step(KEY.UP) -- (x,14)
    goavoid(5, 13, {})
    step(KEY.UP) -- (5,12) is a pit
    waitmap(C.MAP_ECRUTEAK_GYM, 10); wait(150)
    shot("johto_leader_morty_pit")
    local px, py = pos()
    expect(at(C.MAP_ECRUTEAK_GYM) and py >= 13 and incontrol(), "morty: a pit sends the player back near the entrance, in control (" .. where() .. ")")
    local ok = goavoid(5, 2, ECRUTEAK_PITS)
    expect(ok, "morty: walked the safe path to below MORTY (" .. where() .. ")")
    if not ok then shot("johto_leader_morty_stuck") end
    -- MORTY is a real battle now: see ja4_morty.lua

    -- Mahogany: ice. From the mat: up, up, right, up (slide to (5,10)), up (slide to (5,4), stopped by PRYCE).
    enter(C.MAP_MAHOGANY_TOWN, 6, 13, C.MAP_MAHOGANY_GYM)
    expect(at(C.MAP_MAHOGANY_GYM, 4, 17), "mahogany: arrives on the mat at (4,17) (" .. where() .. ")")
    -- BOARDER BRAD (beaten, but still standing) is at (5,9) and stops the slide up column 5 there,
    -- so the last two moves start from (5,10) as before.
    local moves = {{KEY.UP, 4, 16}, {KEY.UP, 4, 15}, {KEY.UP, 4, 14}, {KEY.RIGHT, 5, 14}, {KEY.UP, 5, 10}}
    for i, mv in ipairs(moves) do
        local x, y = slide(mv[1])
        if not expect(x == mv[2] and y == mv[3], "mahogany ice: move " .. i .. " stops on (" .. mv[2] .. "," .. mv[3] .. ") (" .. where() .. ")") then break end
        if i == 5 then shot("johto_leader_pryce_ice") end
    end
    shot("johto_leader_pryce_ice")
    warp(C.MAP_MAHOGANY_GYM, 5, 4); wait(30) -- BRAD (5,9) shuts column 5 for good; the rest of the ice maze is not solved here
    -- PRYCE is a real battle now (ja6_pryce); the badge is not handed over by a talk.
    face(KEY.UP); shot("johto_leader_pryce_front")

    -- Blackthorn: 1F ladder (1,7) -> 2F -> ladder (7,9) -> 1F beside CLAIR.
    enter(C.MAP_BLACKTHORN_CITY, 18, 11, C.MAP_BLACKTHORN_GYM_1F)
    ok = go(1, 8) and step(KEY.UP)
    ok = waitmap(C.MAP_BLACKTHORN_GYM_2F, 200); wait(100)
    expect(ok, "clair: 1F ladder (1,7) leads to 2F (" .. where() .. ")")
    shot("johto_leader_clair_2f")
    if ok then
        ok = goavoid(7, 9, {{2, 5}, {8, 7}, {8, 3}})
        ok = ok or waitmap(C.MAP_BLACKTHORN_GYM_1F, 200)
        waitmap(C.MAP_BLACKTHORN_GYM_1F, 200); wait(100)
        expect(at(C.MAP_BLACKTHORN_GYM_1F, 7, 9), "clair: 2F ladder (7,9) leads back to 1F (7,9) (" .. where() .. ")")
        ok = go(6, 7)
        expect(ok, "clair: walked to below CLAIR (" .. where() .. ")")
        if ok then face(KEY.UP); badgetalk("clair", C.FLAG_BADGE_JOHTO_8_GET) else shot("johto_leader_clair_stuck") end
    end
end)
