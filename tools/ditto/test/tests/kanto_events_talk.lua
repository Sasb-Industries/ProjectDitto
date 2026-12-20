-- Kanto signs and townspeople speak FireRed's text, converted to this game's charmap:
-- four signs (with the player's and the Kanto rival's names) and five people in five towns. Checks that the
-- printed text is what FireRed says, has no stray characters and expands {PLAYER}.
-- Look at the screenshots: line breaks must fit the box.
local SIGNS = {
    -- name, map, stand x, stand y, words the message starts with
    {"pallet_town_sign", C.MAP_PALLET_TOWN, 9, 12, "PALLET TOWN\nShades of your journey await!"},
    {"pallet_players_house", C.MAP_PALLET_TOWN, 4, 8, "TEST's house"},
    {"pallet_rivals_house", C.MAP_PALLET_TOWN, 13, 8, "BLUE's house"}, -- {KANTO_RIVAL}, default name
    {"pewter_city_sign", C.MAP_PEWTER_CITY, 31, 26, "PEWTER CITY\nA Stone Gray City"},
}
local PEOPLE = {
    -- name, map, warp x, warp y, person x, person y, words the message starts with
    {"lavender_worker", C.MAP_LAVENDER_TOWN, 12, 14, 12, 12, "This town is known as the grave\nsite of POKéMON."},
    {"celadon_gambler", C.MAP_CELADON_CITY, 30, 26, 30, 24, "Moan…\nI blew it all at the slots!"},
    {"cerulean_youngster", C.MAP_CERULEAN_CITY, 34, 24, 34, 22, "You're a TRAINER, too?"},
    {"fuchsia_erik", C.MAP_FUCHSIA_CITY, 37, 19, 37, 17, "ERIK: Where's SARA?\nI said I'd meet her here."},
    {"vermilion_landowner", C.MAP_VERMILION_CITY, 36, 13, 36, 10, "I'm putting up a building on this\nplot of land."},
}

local function keSays(name, expected)
    local text = keMessage()
    shot("kanto_events_talk_" .. name)
    expect(keCleanText(text), name .. ": the text has no stray characters (" .. text:gsub("\n", "|") .. ")")
    expect(text:sub(1, #expected) == expected, name .. ": says FireRed's words (" .. text:sub(1, 60):gsub("\n", "|") .. ")")
    expect(dismiss() > 0 and hascontrol(), name .. ": the message closes")
end

test(function()
    newgame()
    for _, s in ipairs(SIGNS) do
        local name, m, x, y, expected = table.unpack(s)
        warp(m, x, y + 1)
        expect(keCheckFrom(x, y, KEY.UP), name .. ": reached the sign (" .. where() .. ")")
        keSays(name, expected)
    end
    for _, p in ipairs(PEOPLE) do
        local name, m, wx, wy, px, py, expected = table.unpack(p)
        warp(m, wx, wy)
        expect(talkto(px, py) and not hascontrol(), name .. ": talked to them (" .. where() .. ")")
        keSays(name, expected)
    end
end)
