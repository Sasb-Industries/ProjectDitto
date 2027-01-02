-- BILL in Cinnabar's POKéMON CENTER for saves made before he gave HM07, at every stage of the SEVII quest:
-- he gives it once, nobody gets it twice, and he is gone when there is nothing left to say. Then the YES
-- answer outside, and the walk back from the SEVII ISLANDS.
local CENTER = C.MAP_CINNABAR_ISLAND_POKEMON_CENTER_1F

local function hm() return kitmCount("tmhm", C.ITEM_HM07) end

local function billthere() return not flag(C.FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL) end

-- Talks to him from the north (11,4); answers every question NO (B).
local function talk(name)
    warp(CENTER, 11, 4)
    face(KEY.DOWN)
    hold(KEY.A, 4); wait(90)
    shot("kopt_saves_" .. name)
    local n = 0
    while not hascontrol() do
        hold(KEY.B, 4); wait(30)
        n = n + 1
        if n % 4 == 0 then shot(string.format("kopt_saves_%s_%02d", name, n // 4)) end
        if n > 150 then error(name .. ": text never closed; " .. where()) end
    end
end

-- A save that never had HM07 from him, at VAR_KANTO_SEVII = v.
local function oldsave(v)
    setvar(C.VAR_KANTO_SEVII, v)
    setflag(C.FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL)
end

test(function()
    ksstStart(7)
    -- Never invited (badge 7, var 0)
    oldsave(0)
    warp(CENTER, 7, 6)
    expect(billthere() and ksstSevii() == 1, "var 0: he is there, waiting (var " .. ksstSevii() .. ")")
    talk("var0")
    expect(hm() == 1, "var 0: HM07 given")
    expect(ksstSevii() == 1, "var 0: NO keeps him waiting")
    talk("var0_again")
    expect(hm() == 1 and ksstSevii() == 1 and billthere(), "var 0: asked again, no second HM07")

    -- Every later stage of the quest, as a game saved before this change would be
    for v = 1, 10 do
        local bag = kitmPocket("tmhm")
        for i = 0, 70 do
            if emu:read16(bag + i * 4) == C.ITEM_HM07 then emu:write32(bag + i * 4, 0) end
        end
        expect(hm() == 0, "var " .. v .. ": HM07 taken out of the bag for the test")
        oldsave(v)
        warp(CENTER, 7, 6)
        expect(billthere(), "var " .. v .. " without HM07: he is there")
        talk("var" .. v)
        expect(hm() == 1, "var " .. v .. ": HM07 given")
        expect(ksstSevii() == v, "var " .. v .. " unchanged (" .. ksstSevii() .. ")")
        warp(CENTER, 7, 6)
        if v == 1 then
            expect(billthere(), "var 1: still waiting to sail")
        else
            expect(not billthere(), "var " .. v .. " with HM07: he has gone")
            shot("kopt_saves_gone" .. v)
        end
    end

    -- A finished quest with HM07 held (the usual older save)
    oldsave(10)
    warp(CENTER, 7, 6)
    expect(not billthere() and hm() == 1, "quest done, HM07 held: not there")

    -- The way back from the islands
    setvar(C.VAR_KANTO_SEVII, 9)
    warp(C.MAP_CINNABAR_ISLAND, 21, 7)
    wait(60)
    shot("kopt_saves_return_1")
    ksstRun("ret", 3)
    expect(ksstSevii() == 10 and flag(C.FLAG_KANTO_STORY_SEVII_QUEST_DONE), "back on CINNABAR, quest done")
    shot("kopt_saves_return_done")
end)
