-- Johto caves and dungeons have encounters on any floor (Crystal); ice, houses and floors with no land table stay quiet.
-- Walks back and forth between two tiles with Repel off.
local function pace(a, b, tries)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    for i = 1, tries do
        walk(i % 2 == 1 and a or b, 1)
        if not hascontrol() then return true end
    end
    return false
end

local function positive(name, m, x, y)
    repel()
    warp(m, x, y); wait(30)
    local x0 = pos()
    expect(pace(KEY.RIGHT, KEY.LEFT, 300), name .. ": an encounter on plain floor (" .. where() .. ")")
    wait(300); shot("ja2_13_" .. name)
    expect(fleebattle(), name .. ": ran away (" .. where() .. ")")
    repel()
end

test(function()
    ja2Start()
    ja2BeatMost()
    positive("darkcave", C.MAP_DARK_CAVE_VIOLET_ENTRANCE, 0, 23)
    positive("sprout2f", C.MAP_SPROUT_TOWER_2F, 2, 9)
    positive("ilex", C.MAP_ILEX_FOREST, 20, 22)

    -- ice: slide between the two walls of Ice Path 1F's row 2
    warp(C.MAP_ICE_PATH_1F, 2, 2); wait(30)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    local quiet, moved = true, 0
    for i = 1, 60 do
        hold(i % 2 == 1 and KEY.RIGHT or KEY.LEFT, 6); wait(70)
        local x = pos()
        if x == 6 or x == 2 then moved = moved + 1 end
        if not hascontrol() then quiet = false; break end
    end
    expect(moved >= 40, "slid along the ice (" .. moved .. " slides, " .. where() .. ")")
    expect(quiet, "ice: no encounter (" .. where() .. ")")
    shot("ja2_13_ice")

    repel()
    warp(C.MAP_SPROUT_TOWER_1F, 2, 9); wait(30)
    expect(not pace(KEY.RIGHT, KEY.LEFT, 200), "Sprout Tower 1F has no table: quiet (" .. where() .. ")")
    repel()
    warp(C.MAP_CHARCOAL_KILN, 5, 4); wait(30)
    expect(not pace(KEY.RIGHT, KEY.LEFT, 100), "a house: quiet (" .. where() .. ")")
end)
