-- Elm's third starter before SILVER's EGG was fetched: Elm says where SILVER is.
test(function()
    kstrJohtoStart(C.SPECIES_CHIKORITA, 1)
    warp(C.MAP_ELMS_LAB, 5, 3); wait(30)
    face(KEY.UP); interact()
    local said = false
    for i = 1, 60 do
        wait(90)
        local t = ja3Text():gsub("\n", " ")
        if t:find("DEN") then said = true; wait(60); shot("kstr_j_hint"); break end
        if t:find("nickname") then hold(KEY.B, 4) else hold(KEY.A, 4) end
    end
    expect(said, "Elm names the DRAGON'S DEN")
    dismiss()
    expect(flag(C.FLAG_JOHTO_A8_GOT_THIRD_STARTER) and kstrMon(kstrCount()).species == C.SPECIES_CROCONAW, "third given")
end)
