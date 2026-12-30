-- The Kanto HM givers (Waterfall is the Sevii quest's reward: ksst_quest): each is reached through its building's real door, gives its HM
-- once, and only talks on a second visit. Dig's digger waits for Viridian's badge.
-- The givers are FireRed's NPCs and some wander, so each is found by its sprite.
local GIVERS = {
    -- name, outside map, door x, door y, building, giver's sprite, HM
    {"flash", C.MAP_ROUTE2, 18, 46, C.MAP_ROUTE2_EAST_BUILDING, "KANTO_SCIENTIST", C.ITEM_HM05},
    {"fly", C.MAP_ROUTE16, 10, 5, C.MAP_ROUTE16_HOUSE, "KANTO_WOMAN_1", C.ITEM_HM02},
    {"strength", C.MAP_FUCHSIA_CITY, 33, 31, C.MAP_FUCHSIA_CITY_WARDENS_HOUSE, "KANTO_OLD_MAN_2", C.ITEM_HM04},
}

test(function()
    newgame()
    giveitem(C.ITEM_HM01)
    expect(hmcount(C.ITEM_HM01) == 1, "the bag reader sees HM01 once (" .. hmcount(C.ITEM_HM01) .. ")")
    giveitem(C.ITEM_GOLD_TEETH) -- the warden's price; the quest itself is kpla_gold_teeth
    for _, g in ipairs(GIVERS) do
        local name, outside, dx, dy, inside, sprite, hm = table.unpack(g)
        expect(enterdoor(outside, dx, dy, inside), name .. ": entered through the door (" .. where() .. ")")
        expect(keTalkToGfx(keGfx(sprite)), name .. ": reached the giver (" .. where() .. ")")
        local first = dismiss()
        shot("kanto_hm_" .. name)
        expect(hmcount(hm) == 1, name .. ": the HM is given (" .. hmcount(hm) .. ")")
        interact()
        local second = dismiss()
        expect(second > 0 and second < first and hmcount(hm) == 1, name .. ": a second talk gives nothing (" .. first .. " then " .. second .. " presses, " .. hmcount(hm) .. " held)")
    end

    -- Dig: only after FLAG_BADGE_KANTO_8_GET. The cave is reached from Route 11.
    expect(enterdoor(C.MAP_ROUTE11, 6, 7, C.MAP_DIGLETTS_CAVE_SOUTH_ENTRANCE), "dig: entered Diglett's Cave from Route 11 (" .. where() .. ")")
    shot("kanto_hm_dig_cave")
    expect(talkto(3, 3), "dig: reached the digger (" .. where() .. ")")
    expect(dismiss() > 0 and hmcount(C.ITEM_HM11) == 0, "dig: no HM11 before Viridian's badge")
    setflag(C.FLAG_BADGE_KANTO_8_GET)
    interact()
    local first = dismiss()
    shot("kanto_hm_dig")
    expect(hmcount(C.ITEM_HM11) == 1, "dig: with the badge he gives HM11 (" .. hmcount(C.ITEM_HM11) .. ")")
    interact()
    local second = dismiss()
    expect(second > 0 and second < first and hmcount(C.ITEM_HM11) == 1, "dig: a second talk gives nothing (" .. first .. " then " .. second .. ")")
end)
