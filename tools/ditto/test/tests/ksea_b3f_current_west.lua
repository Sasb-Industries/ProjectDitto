-- Seafoam Islands B3F, west way onto the fast current: a departure from FireRed (decided 2026-12-20).
-- From the land at (20,10) the player surfs south onto the still water (20,11), steps down onto the south
-- current at (20,12), which carries them to (20,13); east along row 13 the current runs into the x = 25..26
-- current and, in FireRed, the inescapable pocket below it. Here, while the current runs, it carries the player
-- on down to B4F, where a player who fell in at (23,9) lands (B4F (27,21), ridden up onto the east lake).
local function p() local x, y = pos(); return x .. "," .. y end

test(function()
    local ref = kseaFallInEnd()
    expect(ref.map == C.MAP_SEAFOAM_ISLANDS_B4F and ref.control, "the reference fall-in ends on B4F in control")

    kseaStart()
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 20, 10)
    expect(surfon(KEY.DOWN), "started Surf from (20,10) " .. where())
    step(KEY.DOWN)
    wait(60)
    local m0 = map()
    emu:setKeys(KEY.RIGHT) -- along row 13 to the x = 25..26 current
    local left = false
    for _ = 1, 900 do
        if map() ~= m0 then left = true; break end
        wait(1)
    end
    emu:setKeys(0) -- released as soon as the map changes, so the held key cannot move the player on B4F
    wait(90)
    expect(left and map() == C.MAP_SEAFOAM_ISLANDS_B4F, "the current carried the player down to B4F " .. where())
    shot("ksea_current_west_1_b4f")
    wait(200)
    local e = kseaCurrentEnd()
    log("ended at " .. e.map .. " " .. e.x .. "," .. e.y .. " surfing " .. tostring(e.surfing))
    expect(e.control, "the player has control again " .. where())
    expect(e.map == ref.map and e.x == ref.x and e.y == ref.y, "same place as after falling in (" .. e.x .. "," .. e.y .. " vs " .. ref.x .. "," .. ref.y .. ")")
    expect(e.surfing == ref.surfing, "same surf state as after falling in")
    expect(not flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT), "B3F's current is not marked stopped")
    expect(var(C.VAR_KANTO_STORY_SEAFOAM_B4F_SCENE) == 0, "B4F's scene var is back at 0")
    local ok = goany(30, 5)
    log("went on to " .. p() .. " " .. tostring(ok))
    shot("ksea_current_west_2_onward")
    local x2, y2 = pos()
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B4F and ok and x2 == 30 and y2 == 5 and not surfing(), "the player can go on from the landing: got ashore at (30,5), above the stairs (now at " .. p() .. ")")
end)
