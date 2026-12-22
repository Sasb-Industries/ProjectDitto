-- After the Hoenn league the TV asks the Lati's colour (Emerald's own); BLUE sets LATIOS roaming at Lv 90.
test(function()
    kmytReady()
    setvar(C.VAR_LITTLEROOT_HOUSES_STATE_MAY, 3)
    setvar(C.VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 3)
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 8, 8)
    local asked = false
    for _ = 1, 300 do
        wait(30)
        if keMessage():find("What color", 1, true) then asked = true; break end
        hold(KEY.A, 4)
    end
    expect(asked, "MOM asks what colour the POKéMON was")
    wait(150); hold(KEY.A, 4); wait(200)    -- the second page of the question
    shot("kmyt_lati_colour")
    hold(KEY.A, 4); wait(60); shot("kmyt_lati_choice")
    press(KEY.DOWN, 1, 15); press(KEY.A, 1, 60)
    for _ = 1, 30 do if hascontrol() then break end; hold(KEY.B, 4); wait(30) end
    local r = kmytRoamer()
    expect(r.active and r.species == C.SPECIES_LATIOS, "LATIOS roams (" .. r.species .. ")")
    expect(r.level == 90, "at level 90 (" .. r.level .. ")")
    expect(flag(C.FLAG_LATIOS_OR_LATIAS_ROAMING), "the roaming flag is set")
end)
