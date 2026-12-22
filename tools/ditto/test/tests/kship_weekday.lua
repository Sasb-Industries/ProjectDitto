-- After the first voyage: Olivine sails Mondays and Fridays, Vermilion Wednesdays and Sundays.
test(function()
    kshipReady(true)
    setflag(C.FLAG_JOHTO_SHIP_FIRST_TIME)

    kclkSet(2, 12) -- Tuesday
    warp(C.MAP_OLIVINE_PORT, 9, 15)
    walk(KEY.LEFT, 2)
    kshipSaid(kshipRead("kship_day_olivine"), "next Friday")
    dismiss(); kshipSettle()
    expect(at(C.MAP_OLIVINE_PORT, 8, 15), "turned back; " .. where())

    kclkSet(0, 12) -- Sunday
    walk(KEY.LEFT, 1)
    kshipSaid(kshipRead(), "next Monday")
    dismiss(); kshipSettle()

    kclkSet(1, 12) -- Monday
    warp(C.MAP_VERMILION_CITY, 23, 32)
    step(KEY.DOWN)
    local said = kshipRead("kship_day_vermilion")
    expect(not said:find("FAST SHIP", 1, true), "straight to the SEAGALLOP: " .. said)
    kshipSaid(said, "Where do you want to sail")
    hold(KEY.B, 4); dismiss()
    expect(at(C.MAP_VERMILION_CITY), "still in Vermilion; " .. where())

    kclkSet(5, 12) -- Friday: Olivine sails; saying no goes nowhere
    warp(C.MAP_OLIVINE_PORT, 9, 15)
    walk(KEY.LEFT, 2)
    kshipSaid(kshipRead(), "boarding today")
    hold(KEY.B, 4); wait(60); dismiss(); kshipSettle()
    expect(at(C.MAP_OLIVINE_PORT, 8, 15), "said no; " .. where())
    kclkRelease()
end)
