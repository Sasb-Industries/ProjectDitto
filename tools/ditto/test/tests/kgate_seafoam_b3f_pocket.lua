-- Seafoam Islands B3F: a one-way pocket. The gate checker's model (a reverse-reachability scan over the gate checker's model)
-- finds four tiles, (25..26,18) and (25..26,22), that the player can enter but never leave: from the south-east
-- chamber's water at (27,13), stepping west onto (26,13) puts the player on the fast current, which runs south down
-- x = 26 to (26,18), where the still water joins the waterfall chute (25..26,19..22). The waterfall pushes the
-- player south like a current; the way back north is the current. This test walks in with real inputs and then
-- tries every direction for a long time.
local function p() local x, y = pos(); return x .. "," .. y end

test(function()
    kseaStart()
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 28, 11)
    expect(surfon(KEY.DOWN), "started Surf from (28,11) " .. where())
    log("on water at " .. p())
    step(KEY.DOWN)
    log("after down: " .. p())
    step(KEY.LEFT)
    log("after left: " .. p())
    step(KEY.LEFT)
    log("after left 2: " .. p())
    wait(200)
    log("settled at " .. p() .. " map " .. map())
    shot("kgate_pocket_1_entered")
    local x, y = pos()
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B3F, "still on B3F " .. where())
    expect(x >= 25 and x <= 26 and y >= 18, "carried into the pocket at (" .. x .. "," .. y .. ")")
    -- try to get out: north, east, west, in turn, each held long enough to climb any current
    for round = 1, 6 do
        for _, d in ipairs({KEY.UP, KEY.LEFT, KEY.RIGHT, KEY.UP}) do
            hold(d, 90); wait(60)
        end
    end
    local x2, y2 = pos()
    log("after trying to leave: " .. p())
    shot("kgate_pocket_2_stuck")
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B3F and x2 >= 25 and x2 <= 26 and y2 >= 18, "still in the pocket (" .. x2 .. "," .. y2 .. ")")
end)
