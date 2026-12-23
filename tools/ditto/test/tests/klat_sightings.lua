-- Three people tell of the Lati while it roams, in the chosen colour; before and after they say
-- their usual lines.
local function talk(mapConst, x, y, dir, tag)
    warp(mapConst, x, y)
    face(dir); interact(); wait(200)
    local first = keMessage()
    if tag then shot(tag) end
    dismiss()
    return first
end

local PEOPLE = {
    {"slateport", C.MAP_SLATEPORT_CITY, 37, 41},
    {"fortree", C.MAP_FORTREE_CITY, 11, 14},
    {"mossdeep", C.MAP_MOSSDEEP_CITY, 56, 21},
}

-- Stands beside the person (west, east, south or north of their start tile) and talks to them.
local function visit(p, tag)
    for _, s in ipairs({{-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}, {0, 1, KEY.UP}, {0, -1, KEY.DOWN}}) do
        local t = talk(p[2], p[3] + s[1], p[4] + s[2], s[3], tag)
        if t ~= "" then return t end
    end
    return ""
end

local function all(colour, tag)
    local out = {}
    for _, p in ipairs(PEOPLE) do
        clearflag(C.FLAG_HIDE_PLAYERS_HOUSE_DAD)
        setvar(0x8000, 0)
        local t = visit(p, tag and (tag .. p[1]))
        log(p[1] .. ": " .. t)
        if colour then expect(t:find(colour, 1, true), p[1] .. " saw something " .. colour)
        else expect(t ~= "" and not t:find(" red", 1, true) and not t:find(" blue", 1, true), p[1] .. " says the usual") end
    end
end

test(function()
    klatReady(false, false)
    all(nil)
    kmytInitRoamer(0)
    all("red", "klat_see_")
    kmytInitRoamer(1)
    all("blue")
    kmytCaughtRoamer()
    all(nil)
end)
