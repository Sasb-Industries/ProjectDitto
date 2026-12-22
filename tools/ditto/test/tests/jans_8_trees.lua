-- The fruit tree sprite on several maps by day and by night.
local JANS_TREES = {
    {C.MAP_ROUTE_29, 12, 3, "r29"},
    {C.MAP_ROUTE_37, 13, 6, "r37"},
    {C.MAP_VIOLET_CITY, 14, 30, "violet"},
    {C.MAP_ROUTE_42, 27, 17, "r42"},
    {C.MAP_AZALEA_TOWN, 8, 3, "azalea"},
}

local function look(map, x, y, tag)
    warp(map, x, y)
    wait(90)
    shot("jans_tree_" .. tag)
end

test(function()
    ja9Ready()
    for _, h in ipairs({{12, "day"}, {23, "night"}}) do
        kclkSet(1, h[1])
        for _, t in ipairs(JANS_TREES) do
            look(t[1], t[2], t[3], t[4] .. "_" .. h[2])
        end
    end
    kclkRelease()
end)
