-- End-to-end playthrough, part 4: Vermilion to Lavender through Rock Tunnel.
-- Starts from part 3's end state; ends with ke2eSave(4).
local SAFFRON_GATES = {
    SaffronCity = true, Route5_SouthEntrance = true, Route6_NorthEntrance = true,
    Route7_EastEntrance = true, Route8_WestEntrance = true, DiglettsCave_NorthEntrance = true,
    DiglettsCave_SouthEntrance = true, DiglettsCave_B1F = true,
}
test(function()
    ke2eLoad(3)
    expect(at(C.MAP_VERMILION_CITY), "part 3 ended in Vermilion (" .. where() .. ")")
    repel(); ke2eHeal()
    ke2eAvoid = SAFFRON_GATES

    -- Beat: Cerulean, Route 9, Rock Tunnel, Route 10, Lavender
    expect(ke2eTo("Route9"), "to Route 9 (" .. where() .. ")")
    ke2eShot("4_01_route9")
    expect(ke2eTo("RockTunnel_1F"), "into Rock Tunnel (" .. where() .. ")")
    ke2eShot("4_02_rock_tunnel")
    expect(ke2eTo("Route10"), "out of Rock Tunnel onto Route 10 (" .. where() .. ")")
    expect(ke2eTo("LavenderTown"), "to Lavender Town (" .. where() .. ")")
    ke2eShot("4_03_lavender")
    ke2eSave(4)
end)
