-- The TRICK MASTER's last puzzle gives an EEVEE besides the tent.
test(function()
    kextStart()
    setvar(C.VAR_TRICK_HOUSE_LEVEL, 7)
    local n = ja1PartyCount()
    warp(C.MAP_ROUTE110_TRICK_HOUSE_END, 5, 5); wait(60); shot("kleg_trick_room")
    face(KEY.LEFT); interact()
    for _ = 1, 120 do
        if hascontrol() then break end
        hold(ja1PartyCount() > n and KEY.B or KEY.A, 4); wait(40)
        if ja1PartyCount() > n and not SHOWN then SHOWN = true; shot("kleg_trick_eevee") end
    end
    local sp, lv = ja1Mon(n + 1)
    expect(sp == C.SPECIES_EEVEE and lv == 80, "an EEVEE joined: " .. sp .. " Lv " .. lv)
    expect(var(C.VAR_TRICK_HOUSE_LEVEL) == 8 and hascontrol(), "the TRICK MASTER left; level " .. var(C.VAR_TRICK_HOUSE_LEVEL))
end)
