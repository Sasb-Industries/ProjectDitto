-- Where the category shows: the battle move box, the summary's move page and the relearner.
-- Look at the screenshots.
MAX_FRAMES = 60 * 60 * 30

test(function()
    newgame()
    givemon(C.SPECIES_GENGAR, 50, C.MOVE_SHADOW_BALL, C.MOVE_FIRE_PUNCH, C.MOVE_HYPNOSIS, C.MOVE_PSYCHIC)

    setflag(C.FLAG_SYS_POKEMON_GET)
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(120)          -- POKEMON
    hold(KEY.A, 4); wait(30)
    hold(KEY.A, 4); wait(150)          -- SUMMARY
    press(KEY.RIGHT, 2, 60)
    hold(KEY.A, 4); wait(90); shot("kspl_summary_special")
    press(KEY.DOWN, 1, 30); shot("kspl_summary_physical")
    press(KEY.DOWN, 1, 30); shot("kspl_summary_status")
    for _ = 1, 9 do hold(KEY.B, 4); wait(50) end
    expect(hascontrol(), "back in the field")

    kbaiStart({{species = C.SPECIES_MEW, level = 50, moves = {C.MOVE_SPLASH}}},
        {{species = C.SPECIES_GENGAR, level = 50, moves = {C.MOVE_SHADOW_BALL, C.MOVE_FIRE_PUNCH, C.MOVE_HYPNOSIS}}}, 31)
    kbaiMenu()
    hold(KEY.A, 4); wait(40); shot("kspl_box_special")
    press(KEY.RIGHT, 1, 20); shot("kspl_box_physical")
    press(KEY.DOWN, 1, 20); press(KEY.LEFT, 1, 20); shot("kspl_box_status")
    hold(KEY.B, 4); wait(30)
    kbaiEnd()
end)
