-- RAIKOU on Navel Rock's summit and ENTEI at its bottom (they were in Mt. Mortar and the Burned Tower's
-- basement until 2026-12-22): only after SUICUNE's battle at the Tin Tower, Lv 75, gone once met (however it
-- ends) until the Hoenn league, then back until caught. The two old places are empty throughout.
local function atRaikou() warp(C.MAP_NAVEL_ROCK_SUMMIT, 9, 16) end
local function atEntei() warp(C.MAP_NAVEL_ROCK_BASE, 10, 19) end

local function noScene(label)
    for _ = 1, 6 do step(KEY.UP) end
    expect(hascontrol(), label .. " (" .. where() .. ")")
end

local function oldPlacesEmpty(when)
    warp(C.MAP_MOUNT_MORTAR_B1F, 35, 26)
    expect(keObjectAt(35, 25) == nil, "no RAIKOU in Mt. Mortar " .. when)
    warp(C.MAP_BURNED_TOWER_B1F, 10, 5)
    expect(keObjectAt(10, 4) == nil, "no ENTEI in the Burned Tower " .. when)
end

test(function()
    ja9Ready()
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)

    atRaikou(); noScene("no RAIKOU before SUICUNE's battle")
    atEntei(); noScene("no ENTEI before SUICUNE's battle")
    oldPlacesEmpty("before SUICUNE's battle")

    setflag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE)
    oldPlacesEmpty("after it")
    atRaikou()
    knavScene(C.SPECIES_RAIKOU, "jans_raikou")
    expect(ja9Run(), "ran")
    expect(ja9BackToField(), "back")
    wait(30)
    expect(keObjectAt(9, 13) == nil and flag(C.FLAG_JOHTO_STORY_FOUGHT_RAIKOU), "gone")
    atRaikou(); noScene("stays gone before the league")

    atEntei()
    knavScene(C.SPECIES_ENTEI, "jans_entei")
    expect(ja9Run(), "ran from ENTEI")
    expect(ja9BackToField(), "back")
    atEntei(); noScene("ENTEI gone before the league")

    setflag(C.FLAG_SYS_GAME_CLEAR)
    atRaikou(); knavScene(C.SPECIES_RAIKOU, "jans_raikou")
    expect(ja9Run(), "ran again")
    expect(ja9BackToField(), "back")
    giveitem(C.ITEM_MASTER_BALL, 2)
    atRaikou(); knavScene(C.SPECIES_RAIKOU, "jans_raikou") -- and again
    ja9Catch()
    expect(ja9BackToField(), "back after catch")
    expect(flag(C.FLAG_JOHTO_STORY_CAUGHT_RAIKOU), "RAIKOU caught")
    atRaikou(); noScene("RAIKOU gone for good")

    atEntei(); knavScene(C.SPECIES_ENTEI, "jans_entei")
    ja9Catch()
    expect(ja9BackToField(), "back after catch")
    expect(flag(C.FLAG_JOHTO_STORY_CAUGHT_ENTEI), "ENTEI caught")
    atEntei(); noScene("ENTEI gone for good")
end)
