-- Johto's own battle pictures (tools/ditto/make_johto_trainer_pics.py): a battle with each gym
-- leader and with SILVER, young and older, with a picture of each as it opens. Look at them.
MAX_FRAMES = 60 * 60 * 20

local function opens(tag)
    expect(kjtToBattle(900), tag .. ": the battle started (" .. where() .. ")")
    wait(170); shot("kjf_" .. tag)
end

local function leader(tag, trainer, mapConst, x, y, setup)
    emu:reset(); newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    if setup then setup() end
    warp(mapConst, x, y + 1)
    face(KEY.UP)
    interact()
    opens(tag)
    expect(emu:read16(sym("gTrainerBattleOpponent_A")) == kjtId(trainer), tag .. ": against " .. trainer)
end

test(function()
    leader("falkner", "TRAINER_JOHTO_FALKNER1", C.MAP_VIOLET_GYM, 5, 1)
    leader("bugsy", "TRAINER_JOHTO_BUGSY1", C.MAP_AZALEA_GYM, 5, 7)
    leader("whitney", "TRAINER_JOHTO_WHITNEY1", C.MAP_GOLDENROD_GYM, 8, 3)
    leader("morty", "TRAINER_JOHTO_MORTY1", C.MAP_ECRUTEAK_GYM, 5, 1,
           function() setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED) end)
    leader("chuck", "TRAINER_JOHTO_CHUCK1", C.MAP_CIANWOOD_GYM, 4, 1)
    leader("jasmine", "TRAINER_JOHTO_JASMINE1", C.MAP_OLIVINE_GYM, 5, 3,
           function() setflag(C.FLAG_JOHTO_STORY_AMPHY_CURED) end)
    leader("pryce", "TRAINER_JOHTO_PRYCE1", C.MAP_MAHOGANY_GYM, 5, 3)
    leader("clair", "TRAINER_JOHTO_CLAIR1", C.MAP_BLACKTHORN_GYM_1F, 5, 3)

    -- young SILVER at Azalea's west edge (tests/ja2_2_azalea_rival.lua)
    emu:reset(); newgame()
    ja2Start(C.SPECIES_TOTODILE)
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED)
    setvar(C.VAR_JOHTO_A2_AZALEA_SCENE, 1)
    warp(C.MAP_AZALEA_TOWN, 7, 11)
    step(KEY.LEFT); step(KEY.LEFT)
    opens("silver_young")

    -- older SILVER in the Dragon's Den, a Saturday after his egg is taken
    emu:reset(); newgame()
    kstrJohtoStart(C.SPECIES_CHIKORITA, 6)
    setflag(C.FLAG_JOHTO_STORY_GOT_RIVAL_EGG)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    kclkSet(6, 12)
    warp(C.MAP_DRAGONS_DEN_B1F, 20, 25); wait(30)
    kstrFindSilver()
    interact()
    opens("silver_older")
end)
