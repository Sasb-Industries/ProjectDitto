-- Mt. Chimney's METEORITE carried out of Hoenn: Sevii's quest hands over a second one, the
-- Game Corner takes only that one, and PROF. COZMO still trades the first for RETURN's TM.
test(function()
    ksstStart(6)
    giveitem(C.ITEM_METEORITE) -- Mt. Chimney's
    giveitem(C.ITEM_METEORITE) -- BILL's
    expect(kitmCount("key", C.ITEM_METEORITE) == 2, "both are held (" .. kitmCount("key", C.ITEM_METEORITE) .. ")")
    setvar(C.VAR_KANTO_SEVII, 7)
    warp(C.MAP_TWO_ISLAND_JOYFUL_GAME_CORNER, 5, 8)
    expect(talkto(5, 5), "reached LOSTELLE's daddy")
    ksstRun("two_meteorites", 3)
    expect(ksstSevii() == 8 and kitmCount("key", C.ITEM_METEORITE) == 1, "he took one (" .. kitmCount("key", C.ITEM_METEORITE) .. " left)")
    clearflag(C.FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO) -- home since Mt. Chimney
    warp(C.MAP_FALLARBOR_TOWN_COZMOS_HOUSE, 6, 7)
    expect(talkto(6, 4), "reached COZMO")
    for _ = 1, 60 do
        wait(60); hold(KEY.A, 4)
        if kitmCount("key", C.ITEM_METEORITE) == 0 then break end
    end
    dismiss()
    expect(flag(C.FLAG_RECEIVED_TM_RETURN) and hmcount(C.ITEM_TM27) == 1, "COZMO gave TM27")
    expect(kitmCount("key", C.ITEM_METEORITE) == 0, "and has the last one")
end)
