-- Every new Johto item (TM51-56, 12 key items, 7 Apricorns, 7 balls) can be given, lands in
-- the right pocket, and shows in the bag with a name, icon and number. Screenshots of each
-- pocket scrolled to the new items are in build/ditto-test/kitm_*.png: look at them.
test(function()
    newgame()
    for _, n in ipairs(KITM_TMS) do giveitem(n[2]) end
    for _, n in ipairs(KITM_KEYS) do giveitem(n[2]) end
    for _, n in ipairs(KITM_APRICORNS) do giveitem(n[2]) end
    for _, n in ipairs(KITM_BALLS) do giveitem(n[2]) end
    -- A few old items around them, so the new ones sit among real ones.
    giveitem(C.ITEM_TM01); giveitem(C.ITEM_TM50); giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM11)
    giveitem(C.ITEM_POKE_BALL, 5); giveitem(C.ITEM_PREMIER_BALL); giveitem(C.ITEM_POTION)
    giveitem(C.ITEM_ITEMFINDER); giveitem(C.ITEM_BASEMENT_KEY)

    for _, n in ipairs(KITM_TMS) do expect(kitmCount("tmhm", n[2]) == 1, n[1] .. " is in the TM/HM pocket") end
    for _, n in ipairs(KITM_KEYS) do expect(kitmCount("key", n[2]) == 1, n[1] .. " is in the key item pocket") end
    for _, n in ipairs(KITM_APRICORNS) do expect(kitmCount("items", n[2]) == 1, n[1] .. " is in the items pocket") end
    for _, n in ipairs(KITM_BALLS) do expect(kitmCount("balls", n[2]) == 1, n[1] .. " is in the Poke Balls pocket") end

    kitmOpenBag(false)
    shot("kitm_bag_items_top")
    kitmDown(3)
    shot("kitm_bag_items_apricorns_a")
    kitmDown(4)
    shot("kitm_bag_items_apricorns_b")
    kitmDown(4)
    shot("kitm_bag_items_apricorns_c")

    kitmGoPocket(1)
    shot("kitm_bag_balls_top")
    kitmDown(5)
    shot("kitm_bag_balls_mid")
    kitmDown(8)
    shot("kitm_bag_balls_end")

    kitmGoPocket(1)
    shot("kitm_bag_tmhm_top")
    kitmDown(1)
    shot("kitm_bag_tmhm_2")
    kitmDown(2)
    shot("kitm_bag_tmhm_tm51")
    kitmDown(4)
    shot("kitm_bag_tmhm_tm55")
    kitmDown(3)
    shot("kitm_bag_tmhm_hm")

    kitmGoPocket(2)
    shot("kitm_bag_key_top")
    kitmDown(4)
    shot("kitm_bag_key_a")
    kitmDown(5)
    shot("kitm_bag_key_b")
    kitmDown(5)
    shot("kitm_bag_key_c")
    kitmDown(4)
    shot("kitm_bag_key_d")
    kitmCloseBag()
end)
