-- Saves from before the GOLD TEETH quest without STRENGTH (kpla_gold_teeth has the rest).
test(function()
    newgame()
    local function house()
        warp(C.MAP_SAFARI_ZONE_SECRET_HOUSE, 5, 6)
        talkto(6, 5); wait(60); dismiss(200)
    end
    -- the old prize (3 PP UPs) was taken: the teeth are still to be had
    setflag(C.FLAG_KANTO_GOT_HM03)
    house()
    expect(ka1BagCount(C.ITEM_GOLD_TEETH) == 1, "old prize taken: the teeth are given")
    -- the teeth were picked up outside: 3 PP UPs, and no second set
    clearflag(C.FLAG_KANTO_GOT_HM03)
    house()
    expect(ka1BagCount(C.ITEM_GOLD_TEETH) == 1 and ka1BagCount(C.ITEM_PP_UP) == 3, "teeth from outside: 3 PP UPs instead")
    house()
    expect(ka1BagCount(C.ITEM_GOLD_TEETH) == 1 and ka1BagCount(C.ITEM_PP_UP) == 3, "and only once")
end)
