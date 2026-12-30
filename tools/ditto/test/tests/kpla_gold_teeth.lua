-- The WARDEN's GOLD TEETH (Sasha, 2026-12-30): he mumbles until he has them, they are the SECRET HOUSE's
-- prize, and he gives HM04 for them. Then saves from before the quest: teeth picked up outside, the house's
-- old prize already taken, or STRENGTH already owned.
local function strength() return hmcount(C.ITEM_HM04) end
local function teeth() return ka1BagCount(C.ITEM_GOLD_TEETH) end
-- Reads a conversation to its end; returns every page, joined.
local function read(name)
    local all, last = "", ""
    for i = 1, 60 do
        wait(100)
        local m = keMessage():gsub("\n", " ")
        if m ~= last then all = all .. m .. " | "; last = m end
        if name then shot(name .. "_" .. i) end
        if hascontrol() then break end
        hold(KEY.B, 4)
    end
    expect(hascontrol(), "the conversation ends (" .. where() .. ")")
    return all
end
local function has(text, s, what) expect(text:find(s, 1, true) ~= nil, what .. " [" .. text .. "]") end
local function warden(name)
    warp(C.MAP_FUCHSIA_CITY_WARDENS_HOUSE, 6, 8)
    expect(keTalkToGfx(keGfx("KANTO_OLD_MAN_2")), "reached the WARDEN")
    return read(name)
end
local function woman(name)
    warp(C.MAP_FUCHSIA_CITY_HOUSE1, 4, 6)
    expect(keTalkToGfx(keGfx("KANTO_WOMAN_2")), "reached the neighbour")
    return read(name)
end
local function house(name)
    warp(C.MAP_SAFARI_ZONE_SECRET_HOUSE, 5, 6)
    expect(talkto(6, 5), "reached the attendant")
    return read(name)
end

test(function()
    newgame()
    has(woman("kpla_teeth_hint"), "golden smile", "the neighbour hints")
    has(warden("kpla_teeth_mumble"), "Mmf", "the WARDEN mumbles")
    expect(strength() == 0, "no STRENGTH without the teeth")
    has(house("kpla_teeth_prize"), "Aren't they gorgeous", "the attendant is proud of the prize")
    expect(teeth() == 1 and flag(C.FLAG_KANTO_GOT_HM03), "the prize is the GOLD TEETH")
    house(); expect(teeth() == 1, "only once")
    has(warden("kpla_teeth_return"), "MY TEETH", "the WARDEN can talk again")
    expect(teeth() == 0 and strength() == 1, "teeth handed over, STRENGTH given")
    has(warden(), "HM04 is STRENGTH", "then he explains STRENGTH")
    expect(strength() == 1, "and gives nothing more")
    house(); expect(teeth() == 0, "the SECRET HOUSE gives no second set")
    has(woman("kpla_teeth_after"), "never stops talking", "the neighbour's line changes")

    -- STRENGTH owned from before: the house still gives the teeth, the WARDEN takes them, no second HM
    clearflag(C.FLAG_KANTO_GOT_HM03)
    house(); expect(teeth() == 1, "old save with STRENGTH: the prize is still there")
    warden(); expect(teeth() == 0 and strength() == 1, "old save with STRENGTH: he takes the teeth, one HM04")
end)
