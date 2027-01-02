-- The SEVII ISLANDS skipped until after both leagues: BILL is still in CINNABAR's POKéMON CENTER, takes
-- the player to ONE ISLAND, CELIO greets a CHAMPION, and the quest's end still runs and sets its flag.
local function hm() return kitmCount("tmhm", C.ITEM_HM07) end

test(function()
    ksstStart(6)
    kantobadges(8)
    giveitem(C.ITEM_HM07)
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    setflag(C.FLAG_SYS_GAME_CLEAR)
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)
    setvar(C.VAR_KANTO_SEVII, 1)
    clearflag(C.FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL)
    warp(C.MAP_CINNABAR_ISLAND_POKEMON_CENTER_1F, 11, 4)
    face(KEY.DOWN)
    interact()
    ksstRun("late_there", 2)
    expect(at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F), "on ONE ISLAND (" .. where() .. ")")
    expect(ksstSevii() == 4 and ksstKey(C.ITEM_TRI_PASS) == 1, "CELIO met, Tri-Pass (" .. ksstSevii() .. ")")
    expect(hm() == 1, "no second HM07")
    shot("kopt_late_one_island")

    -- The quest's end (its middle is ksst_quest's): leaving after the delivery.
    setvar(C.VAR_KANTO_SEVII, 8)
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 9, 9)
    go(11, 8)
    step(KEY.RIGHT)
    ksstRun("late_leave", 3)
    expect(at(C.MAP_CINNABAR_ISLAND), "sailed home (" .. where() .. ")")
    expect(ksstSevii() == 10 and flag(C.FLAG_KANTO_STORY_SEVII_QUEST_DONE), "the quest is done (" .. ksstSevii() .. ")")
    expect(hm() == 1 and keBagCount(C.ITEM_CHOICE_BAND) == 1, "CHOICE BAND, no second HM07")
    shot("kopt_late_home")
end)
