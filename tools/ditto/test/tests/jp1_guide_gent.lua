-- AREA 1: the Guide Gent walks the player round Cherrygrove, from whichever side he is asked, and
-- ends at his door with a MAX REVIVE.
local sides = {
    {name = "below", x = 32, y = 7, key = KEY.UP},
    {name = "right", x = 33, y = 6, key = KEY.LEFT},
    {name = "left", x = 31, y = 6, key = KEY.RIGHT},
}
test(function()
    ja1Start()
    for i, s in ipairs(sides) do
        clearflag(C.FLAG_JOHTO_HIDE_GUIDE_GENT_IN_HIS_HOUSE)
        setflag(C.FLAG_JOHTO_HIDE_GUIDE_GENT_VISIBLE_IN_CHERRYGROVE)
        clearflag(C.FLAG_JOHTO_A1_GOT_MAP_CARD)
        warp(C.MAP_NEW_BARK_TOWN, 8, 10)
        warp(C.MAP_CHERRYGROVE_CITY, s.x, s.y)
        wait(30)
        local revives = ja1Count(C.ITEM_MAX_REVIVE)
        face(s.key); interact()
        ja1Mash("jp1_gg_" .. s.name, 300, i == 1 and 3 or 12)
        local x, y = pos()
        expect(x == 24 and y == 11, s.name .. ": the tour ends by his door: " .. where())
        expect(ka1Object(1) == nil, s.name .. ": the Gent went in")
        expect(flag(C.FLAG_JOHTO_HIDE_GUIDE_GENT_IN_HIS_HOUSE) and not flag(C.FLAG_JOHTO_HIDE_GUIDE_GENT_VISIBLE_IN_CHERRYGROVE),
               s.name .. ": he is at home now")
        expect(ja1Count(C.ITEM_MAX_REVIVE) == revives + 1, s.name .. ": one MAX REVIVE")
        shot("jp1_gg_" .. s.name .. "_done")
    end
    badsteps()
end)
