-- Other orders on the first voyage: the grandfather first, the girl from above, STANLY from
-- above; no room for the METAL COAT, so he stays aboard. And Vermilion's strolling sailor.
test(function()
    kshipReady(true)
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_SAILOR_STANLY")))
    clearflag(C.FLAG_JOHTO_HIDE_FAST_SHIP_CABINS_NNW_NNE_NE_SAILOR)

    warp(C.MAP_FAST_SHIP_CABINS_NNW_NNE_NE, 4, 25)
    face(KEY.DOWN); interact()
    kshipRead()
    expect(ka2ToBattle(200), "STANLY fights")
    expect(ktrWinBattle(600), "won")
    kshipRead(); dismiss(); kshipSettle()
    expect(flag(C.FLAG_JOHTO_SHIP_LAZY_SAILOR), "lazy sailor found")
    shot("kship_order_stanly")

    setvar(C.VAR_JOHTO_SHIP_SCENE, 2)
    warp(C.MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 2, 18)
    face(KEY.UP); interact()
    kshipSaid(kshipRead("kship_order_grandpa"), "still can't find")
    dismiss(); kshipSettle()
    expect(var(C.VAR_JOHTO_SHIP_SCENE) == 0, "he will not run into the player now")

    kbagFillItems(); kbagFillPC(C.ITEM_HP_UP)
    warp(C.MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 2, 24)
    face(KEY.DOWN); interact()
    kshipSaid(kshipRead("kship_order_girl", 60), "arrived in VERMILION")
    dismiss(); kshipSettle()
    expect(at(C.MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 2, 19), "by the grandfather; " .. where())
    expect(not flag(C.FLAG_JOHTO_SHIP_GOT_METAL_COAT), "no room")
    shot("kship_order_cabin")

    -- ashore at Vermilion: he is still aboard for the next voyage
    setflag(C.FLAG_JOHTO_SHIP_HAS_ARRIVED)
    warp(C.MAP_FAST_SHIP_1F, 25, 3)
    face(KEY.UP); interact(); kshipRead()
    waitmap(C.MAP_VERMILION_CITY, 900); kshipSettle()
    expect(flag(C.FLAG_JOHTO_SHIP_FIRST_TIME), "landed")
    expect(not flag(C.FLAG_JOHTO_HIDE_FAST_SHIP_CABINS_SE_SSE_GENTLEMAN), "he stays aboard")
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    emu:write16(sb1 + 0x498, 0); emu:write16(sb1 + 0x49A, 0)
    warp(C.MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 2, 18)
    face(KEY.UP); interact(); kshipRead("kship_order_later"); dismiss()
    expect(flag(C.FLAG_JOHTO_SHIP_GOT_METAL_COAT), "given on a later voyage")

    -- the strolling sailor gives the sailing days
    warp(C.MAP_VERMILION_CITY, 31, 30)
    local x, y
    for _, o in ipairs({{31, 31, KEY.UP}, {31, 29, KEY.DOWN}}) do
        warp(C.MAP_VERMILION_CITY, o[1], o[2]); face(o[3]); interact()
        if not incontrol() then break end
    end
    kshipSaid(kshipRead("kship_order_sailor"), "Wednesdays and Sundays")
    dismiss()
end)
