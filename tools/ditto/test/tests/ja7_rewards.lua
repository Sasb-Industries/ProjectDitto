-- After clearing: the SUN STONE, DJ MARY's SILK SCARF, the gym guide and BUENA's plain lines.
test(function()
    ja3Ready()
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)
    setflag(C.FLAG_JOHTO_A7_USED_CARD_KEY)
    warp(C.MAP_RADIO_TOWER_3F, 9, 3)
    -- the woman wanders: find her and talk to her
    local function talkTo(mapConst, x, y, dir) ja7Talk(mapConst, x, y, dir); ja7Mash(14); wait(40) end
    for _, p in ipairs({{11, 4, KEY.UP}, {10, 3, KEY.RIGHT}, {12, 3, KEY.LEFT}, {11, 2, KEY.DOWN}}) do
        if not flag(C.FLAG_JOHTO_A7_GOT_SUNNY_DAY) then talkTo(C.MAP_RADIO_TOWER_3F, p[1], p[2], p[3]) end
    end
    shot("ja7_sunny")
    expect(flag(C.FLAG_JOHTO_A7_GOT_SUNNY_DAY) and ka1BagCount(C.ITEM_SUN_STONE) == 1, "SUN STONE")
    talkTo(C.MAP_RADIO_TOWER_4F, 14, 7, KEY.UP)
    shot("ja7_mary")
    expect(flag(C.FLAG_JOHTO_A7_GOT_PINK_BOW) and ka1BagCount(C.ITEM_SILK_SCARF) == 1, "SILK SCARF")
    talkTo(C.MAP_RADIO_TOWER_4F, 14, 7, KEY.UP)
    expect(ka1BagCount(C.ITEM_SILK_SCARF) == 1, "once")
    ja7Talk(C.MAP_RADIO_TOWER_2F, 15, 5, KEY.LEFT); shot("ja7_buena"); ja7Mash(5)
    ja7Talk(C.MAP_RADIO_TOWER_2F, 13, 7, KEY.LEFT); shot("ja7_prizes"); ja7Mash(5)
    ja7Talk(C.MAP_RADIO_TOWER_3F, 3, 5, KEY.UP); shot("ja7_guide"); ja7Mash(5)
end)
