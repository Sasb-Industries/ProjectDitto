-- The TM/HM pocket holds every TM (TM01-TM63) and HM (HM01-HM12) at once, 74 in all, and the
-- bag sorts them TM01..TM50, TM51..TM63, HM01..HM12 even though TM51-63 have ids after HM11 and
-- HM12 (SECRET POWER) has TM43's id. There is no TM43.
test(function()
    newgame()
    local want = {}
    for i = 0, 49 do if i ~= 42 then want[#want + 1] = C.ITEM_TM01 + i end end
    for _, t in ipairs(KITM_TMS) do want[#want + 1] = t[2] end
    for i = 0, 10 do want[#want + 1] = C.ITEM_HM01 + i end
    want[#want + 1] = C.ITEM_TM01 + 42 -- HM12
    expect(#want == 74, "74 TMs and HMs in all (" .. #want .. ")")
    -- Give them in reverse, so only sorting can put them in order.
    for i = #want, 1, -1 do giveitem(want[i]) end
    local slots = kitmSlots("tmhm")
    expect(#slots == 74, "all 74 fit in the pocket (" .. #slots .. " held)")
    for i, id in ipairs(want) do
        if kitmCount("tmhm", id) ~= 1 then expect(false, "item " .. id .. " is held once") end
    end

    kitmOpenBag(false)
    kitmGoPocket(2)
    shot("kitm_full_tmhm_top")
    local sorted = true
    slots = kitmSlots("tmhm")
    for i, id in ipairs(want) do
        if not slots[i] or slots[i][1] ~= id then sorted = false; log("slot " .. i .. " holds " .. tostring(slots[i] and slots[i][1]) .. ", expected " .. id) end
    end
    expect(sorted, "opening the bag sorts the pocket TM01..TM63 then HM01..HM12")
    kitmDown(50)
    shot("kitm_full_tmhm_tm50_tm51")
    kitmDown(10)
    shot("kitm_full_tmhm_tm60")
    kitmDown(10)
    shot("kitm_full_tmhm_hm")
    kitmDown(1)
    shot("kitm_full_tmhm_end")
    kitmCloseBag()
end)
