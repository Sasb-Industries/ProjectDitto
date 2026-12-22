-- A flat clock battery: the chip reports a power failure. The status word is written by hand
-- after boot, since the emulator's clock never fails.
test(function()
    wait(30)
    emu:write16(SYM.sErrorStatus, 0x20)
    toRoom("flat battery")
    setClock()
    local lt = SYM.gLocalTime
    wait(600); settle()
    shot("lowbatt_room")
    save()
    softReset()
    wait(30); emu:write16(SYM.sErrorStatus, 0x20)
    mash(function() return cbis("CB2_MainMenu") end, 80); wait(120); shot("lowbatt_menu")
    continueGame()
    expect(map() == C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, "continued with a flat battery (" .. where() .. ")")
    shot("lowbatt_continued")
end)
