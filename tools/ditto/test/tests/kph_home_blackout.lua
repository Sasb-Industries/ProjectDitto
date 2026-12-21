-- Arriving in Kanto by the sea link makes the Pallet Town house the respawn point; a
-- blackout before any Kanto POKéMON CENTER is used wakes the player at home, in front of
-- the player's aunt, who says her own line and heals the party.
test(function()
    krlStart()
    kphArrive()
    expect(at(C.MAP_ROUTE21_TIDAL_ISLE), "arrived on Tidal Isle (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_SEA_LINK_VISITED), "sea link flag set")
    local money0 = ktrMoney()
    kphBlackout(300)
    shot("kph_home_1_wake")
    expect(map() == C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F, "woke in the Pallet house (" .. where() .. ")")
    local x, y = pos()
    expect(x == 8 and y == 5, "at (8, 5) in front of the aunt (" .. where() .. ")")
    local mx, my = ka1Object(1)
    expect(mx == 8 and my == 4, "the stand-in is at (8, 4) (" .. tostring(mx) .. "," .. tostring(my) .. ")")
    -- the aunt's scene: her line, the heal, her goodbye
    wait(120)
    local msg = keMessage()
    expect(msg:find("AUNT") and not msg:find("MOM"), "the aunt speaks (not Mom): " .. msg)
    for i = 1, 40 do
        if hascontrol() then break end
        if i % 4 == 1 then shot("kph_home_2_mom_" .. i) end
        hold(KEY.A, 4); wait(30)
    end
    expect(hascontrol(), "the player has control again")
    expect(map() == C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F, "still at home")
    expect(keHp(1) > 0, "the party is healed")
    expect(ktrMoney() <= money0, "money not gained")
    shot("kph_home_3_after")
    -- walking in by the front door does not replay the scene
    warp(C.MAP_PALLET_TOWN, 6, 8)
    wait(20)
    expect(pushwarp(KEY.UP), "entered the house by the door (" .. where() .. ")")
    wait(40)
    expect(hascontrol(), "no scene when walking in")
    shot("kph_home_4_door")
end)
