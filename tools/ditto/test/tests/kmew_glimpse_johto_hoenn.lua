-- Mew glimpsed at the Lake of Rage and on Mt. Pyre's summit, walking up with real steps; once each.
-- Screenshots: kmew_lake_*.png, kmew_pyre_*.png.
local function watch(tag)
    for i = 1, 14 do shot(tag .. "_" .. string.format("%02d", i)); wait(20) end
    for _ = 1, 40 do if hascontrol() then break end wait(20) end
end

test(function()
    kmewReady(false, 12)
    warp(C.MAP_LAKE_OF_RAGE, 20, 31)
    expect(not flag(C.FLAG_DITTO_MEW_SEEN_JOHTO), "not seen yet")
    step(KEY.UP); step(KEY.UP)
    watch("kmew_lake")
    local x, y = pos()
    expect(hascontrol() and flag(C.FLAG_DITTO_MEW_SEEN_JOHTO) and y == 29, "seen at the lake (" .. x .. "," .. y .. ")")
    step(KEY.DOWN); step(KEY.UP); wait(60)
    expect(hascontrol(), "not again")

    warp(C.MAP_MT_PYRE_SUMMIT, 23, 30)
    expect(not flag(C.FLAG_DITTO_MEW_SEEN_HOENN), "not seen yet")
    step(KEY.UP); step(KEY.UP); step(KEY.UP)
    watch("kmew_pyre")
    x, y = pos()
    expect(hascontrol() and flag(C.FLAG_DITTO_MEW_SEEN_HOENN) and y == 27, "seen on the summit (" .. x .. "," .. y .. ")")
    step(KEY.DOWN); step(KEY.UP); wait(60)
    expect(hascontrol(), "not again")
    shot("kmew_pyre_after")
end)
