-- Seafoam Islands B3F, west current row: the same one-way pocket as kgate_seafoam_b3f_pocket, entered another way.
-- `check_kanto_gates.py --trapped` (from silph on, both HM modes) lists (19..22,13) with the chute (25..26,18/22):
-- from the land at (20,10) the player surfs south onto the still water (20,11), steps down onto the south
-- current at (20,12), which carries them to (20,13) where row 14's wall stops it. Pressing north steps onto the
-- current and is pushed straight back; east leads along row 13 to the east current (23..25,13), which runs into the
-- same x = 26 current and the waterfall chute. There is no way back up.
-- THIS TEST PASSES WHILE THE TRAP EXISTS. When the trap is fixed (a map edit, or a way back), INVERT it: expect the
-- player to be able to return to (20,10) (and drop this header's first sentence).
local function p() local x, y = pos(); return x .. "," .. y end
local function inPocket(x, y) return (y == 13 and x >= 19 and x <= 22) or (x >= 25 and x <= 26 and y >= 18) end

test(function()
    kseaStart()
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 20, 10)
    expect(surfon(KEY.DOWN), "started Surf from (20,10) " .. where())
    log("on water at " .. p())
    step(KEY.DOWN)
    wait(120)
    local x, y = pos()
    log("settled at " .. p())
    shot("ktrap_west_1_entered")
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B3F and inPocket(x, y), "carried into the pocket at (" .. x .. "," .. y .. ")")
    for round = 1, 6 do
        for _, d in ipairs({KEY.UP, KEY.LEFT, KEY.UP, KEY.RIGHT}) do
            hold(d, 90); wait(60)
        end
    end
    local x2, y2 = pos()
    log("after trying to leave: " .. p())
    shot("ktrap_west_2_stuck")
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B3F and inPocket(x2, y2), "still in the pocket (" .. x2 .. "," .. y2 .. ")")
end)
