-- RAIKOU and ENTEI: fled, gone until the HOENN league, knocked out, back again, caught for good.
local function summit() warp(C.MAP_NAVEL_ROCK_SUMMIT, 9, 16) end
local function base() warp(C.MAP_NAVEL_ROCK_BASE, 10, 19) end

local function quiet(label)
    for _ = 1, 6 do step(KEY.UP) end
    expect(hascontrol() and keObjectAt(9, 11) == nil and keObjectAt(10, 14) == nil, label .. ": no scene (" .. where() .. ")")
end

local function knockout(name)
    for _ = 1, 200 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(40)
    end
    expect(not ktrInBattle(), name .. " knocked out")
    expect(ja9BackToField(), "back")
end

test(function()
    knavReady(); knavOpen()
    for _, b in ipairs({
        {summit, C.SPECIES_RAIKOU, "raikou", C.FLAG_JOHTO_STORY_FOUGHT_RAIKOU, C.FLAG_JOHTO_STORY_CAUGHT_RAIKOU},
        {base, C.SPECIES_ENTEI, "entei", C.FLAG_JOHTO_STORY_FOUGHT_ENTEI, C.FLAG_JOHTO_STORY_CAUGHT_ENTEI},
    }) do
        local arrive, species, name, fought, caught = b[1], b[2], b[3], b[4], b[5]
        clearflag(C.FLAG_SYS_GAME_CLEAR)
        arrive(); wait(60); shot("knav_" .. name .. "_weather")
        knavScene(species, name)
        expect(ja9Run(), "ran from " .. name)
        expect(ja9BackToField(), "back")
        wait(90); shot("knav_" .. name .. "_fled")
        expect(flag(fought) and not flag(caught), "fought, not caught")
        arrive(); quiet(name .. " before the league")

        setflag(C.FLAG_SYS_GAME_CLEAR)
        arrive(); knavScene(species, name)
        knockout(name)
        wait(60)
        expect(flag(fought) and not flag(caught), "knocked out is not caught")
        wait(240); shot("knav_" .. name .. "_afterko")
        giveitem(C.ITEM_MASTER_BALL)
        arrive(); knavScene(species, name) -- after the league it is back every visit
        ja9Catch()
        expect(ja9BackToField(), "back after catch")
        expect(flag(caught), name .. " caught")
        wait(90); shot("knav_" .. name .. "_caught")
        arrive(); quiet(name .. " caught")
    end
end)
