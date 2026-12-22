-- Story thread rows 12 and 21: OAK's news on the way into the lab, by what the player has done.
local LAB = C.MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB
local function enter(name)
    kthrForget("phone"); kthrForget("road"); kthrForget("man"); kthrForget("silver")
    warp(C.MAP_PALLET_TOWN, 16, 14)
    warp(LAB, 6, 12); wait(60)
    if not hascontrol() then dismiss() end
    if name then shot("kthr_oaklab_" .. name) end
end
test(function()
    newgame(); repel()
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 6)
    setflag(C.FLAG_KANTO_HIDE_RIVAL_IN_LAB)
    kthrWatch({phone = "storms are worse", road = "still buried", man = "DIGLETT'S CAVE", home = "He wants you home",
               silver = "MT. SILVER"})
    enter(); expect(kthrSaw("phone") == 0, "before Indigo: nothing")
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    enter("phone")
    expect(kthrSaw("phone") > 0 and kthrSaw("road") > 0 and kthrSaw("man") > 0, "first visit after Indigo: the whole message")
    expect(at(LAB, 6, 4), "walked up to OAK (" .. where() .. ")")
    enter(); expect(kthrSaw("phone") == 0 and at(LAB, 6, 12), "said once")

    local function again() clearflag(C.FLAG_DITTO_SAID_OAK_PHONE); kthrForget("home") end
    again(); setflag(C.FLAG_DITTO_RECEIVED_HM11)
    enter(); expect(kthrSaw("road") > 0 and kthrSaw("man") == 0, "with HM11: no errand to DIGLETT'S CAVE")
    again(); setflag(C.FLAG_DITTO_EAST_HOENN_OPEN)
    enter("open"); expect(kthrSaw("phone") > 0 and kthrSaw("home") > 0 and kthrSaw("road") == 0, "road open: not called buried")
    again(); setflag(C.FLAG_DITTO_RETURNED_TO_HOENN)
    enter(); expect(kthrSaw("phone") == 0, "already home once: no phone message")
    clearflag(C.FLAG_DITTO_RETURNED_TO_HOENN); setflag(C.FLAG_BADGE08_GET)
    enter(); expect(kthrSaw("phone") == 0, "crisis over: no phone message")

    -- through the real door
    clearflag(C.FLAG_BADGE08_GET); again(); kthrForget("phone")
    enterdoor(C.MAP_PALLET_TOWN, 16, 13, LAB)
    expect(at(LAB), "walked in through the door (" .. where() .. ")")
    wait(60); if not hascontrol() then dismiss() end
    expect(kthrSaw("phone") > 0 and at(LAB, 6, 4), "the message plays on a real entry (" .. where() .. ")")

    setflag(C.FLAG_SYS_GAME_CLEAR)
    enter("silver"); expect(kthrSaw("silver") > 0, "after HOENN's league: MT. SILVER")
    enter(); expect(kthrSaw("silver") == 0, "said once")
    expect(flag(C.FLAG_DITTO_SAID_OAK_SILVER), "flag")
end)
