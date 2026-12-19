-- HM11 Dig tunnels from the Route 118 soft-ground spot to Route 119 and opens eastern Hoenn.
test(function()
    newgame()
    givemon(C.SPECIES_RHYDON, 50)

    -- Without the HM and badge the spot only hints.
    warp(C.MAP_ROUTE118, 58, 3)
    face(KEY.UP); interact()
    shot("dig_gate_hint")
    expect(dismiss() > 0, "the soft ground shows a hint without HM11")
    expect(at(C.MAP_ROUTE118, 58, 3), "and the player has not moved (" .. where() .. ")")
    expect(not flag(C.FLAG_DITTO_EAST_HOENN_OPEN), "and eastern Hoenn is still shut")

    -- With HM11, the badge and a Pokemon that can learn Dig, it tunnels through.
    giveitem(C.ITEM_HM11)
    setflag(C.FLAG_BADGE_KANTO_8_GET)
    interact() -- still facing north on the spot
    shot("dig_gate_prompt")
    for _ = 1, 12 do
        if not at(C.MAP_ROUTE118) then break end
        hold(KEY.A, 4); wait(50)
    end
    wait(200); dismiss()
    shot("dig_gate_arrived")
    expect(at(C.MAP_ROUTE119, 18, 136), "Dig brings the player up on Route 119 at (18,136) (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_EAST_HOENN_OPEN), "and sets FLAG_DITTO_EAST_HOENN_OPEN")

    -- Walking back south, the debris is gone.
    walk(KEY.DOWN, 12)
    expect(at(C.MAP_ROUTE118), "the road south into Route 118 is open (" .. where() .. ")")
    shot("dig_gate_road_open")
end)
