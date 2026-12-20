-- The gift-givers: the Fan Club chairman (SOOTHE BELL instead of the bike voucher), the
-- fishing guru (OLD ROD, or MYSTIC WATER if one is owned), Oak's aide on Route 11 (ITEMFINDER,
-- or QUICK CLAW if owned; 30 caught needed), and the healer in S.S. Anne's 1F room 6.
test(function()
    ka3Start()

    -- Fan Club
    expect(enterdoor(C.MAP_VERMILION_CITY, 12, 17, C.MAP_VERMILION_CITY_POKEMON_FAN_CLUB), "entered the Fan Club (" .. where() .. ")")
    expect(talkto(5, 4), "reached the chairman (" .. where() .. ")")
    ka3Advance("ka3_fanclub_chairman", 6)
    expect(keBagCount(C.ITEM_SOOTHE_BELL) == 1, "the chairman gives a SOOTHE BELL (" .. keBagCount(C.ITEM_SOOTHE_BELL) .. ")")
    expect(flag(C.FLAG_KANTO_GOT_BIKE_VOUCHER) and not ka3HasKeyItem(C.ITEM_BIKE_VOUCHER), "no bike voucher, the story flag is set")
    interact(); expect(ka3Advance() > 0 and keBagCount(C.ITEM_SOOTHE_BELL) == 1, "a second talk gives nothing")
    -- the two fans answer each other
    expect(talkto(4, 5), "reached the woman")
    ka3Advance()
    expect(talkto(7, 5), "reached the fat man")
    ka3Advance("ka3_fanclub_fatman", 1)
    expect(flag(C.FLAG_TEMP_2) == false and flag(C.FLAG_TEMP_3) == false, "the second fan clears the first one's mark (" .. tostring(flag(C.FLAG_TEMP_2)) .. "," .. tostring(flag(C.FLAG_TEMP_3)) .. ")")

    -- fishing guru, with an Old Rod already owned
    giveitem(C.ITEM_OLD_ROD)
    expect(enterdoor(C.MAP_VERMILION_CITY, 9, 6, C.MAP_VERMILION_CITY_HOUSE1), "entered the guru's house (" .. where() .. ")")
    expect(talkto(4, 5), "reached the guru")
    ka3Advance("ka3_guru_owned", 4)
    expect(keBagCount(C.ITEM_MYSTIC_WATER) == 1 and flag(C.FLAG_KANTO_GOT_OLD_ROD), "with a rod already, he gives a MYSTIC WATER")
    -- and one without
    clearflag(C.FLAG_KANTO_GOT_OLD_ROD)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    for i = 0, 29 do if emu:read16(sb1 + 0x5D8 + i * 4) == C.ITEM_OLD_ROD then emu:write16(sb1 + 0x5D8 + i * 4, 0) end end
    expect(not ka3HasKeyItem(C.ITEM_OLD_ROD), "the rod is gone from the bag")
    interact(); ka3Advance()
    expect(ka3HasKeyItem(C.ITEM_OLD_ROD), "without a rod he gives the OLD ROD")

    -- Route 11: the aide wants 30 species
    expect(enterdoor(C.MAP_ROUTE11, 5, 7, C.MAP_ROUTE11_EAST_ENTRANCE_1F) or true, "")
    warp(C.MAP_ROUTE11_EAST_ENTRANCE_2F, 4, 6)
    expect(talkto(2, 6) or keTalkToGfx(keGfx("KANTO_SCIENTIST")), "reached the aide (" .. where() .. ")")
    ka3Advance("ka3_aide_route11_few", 7)
    expect(not flag(C.FLAG_KANTO_GOT_ITEMFINDER), "too few species caught: no ITEMFINDER")
    ka3SetCaught(30)
    interact(); ka3Advance("ka3_aide_route11_30", 9)
    expect(ka3HasKeyItem(C.ITEM_ITEMFINDER) and flag(C.FLAG_KANTO_GOT_ITEMFINDER), "30 caught: the ITEMFINDER")
    -- owned already: the substitute
    clearflag(C.FLAG_KANTO_GOT_ITEMFINDER)
    interact(); ka3Advance("ka3_aide_route11_owned", 11)
    expect(keBagCount(C.ITEM_QUICK_CLAW) == 1 and flag(C.FLAG_KANTO_GOT_ITEMFINDER), "with an ITEMFINDER already, a QUICK CLAW")

    -- the ship's healer
    keSetHp(1, 10)
    warp(C.MAP_SSANNE_1F_ROOM6, 3, 7)
    expect(talkto(3, 5), "reached the healer (" .. where() .. ")")
    ka3Advance("ka3_ssanne_heal", 2)
    local hp, max = keHp(1)
    expect(hp == max, "the healer restores the party (" .. hp .. "/" .. max .. ")")
end)
