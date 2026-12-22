-- TM62 and TM63 teach through the real bag, are refused by Magikarp, and the type icons show on
-- the summary screen (screenshots kfry_*).
MAX_FRAMES = 60 * 60 * 30

test(function()
    newgame()
    giveitem(C.ITEM_TM62); giveitem(C.ITEM_TM63)
    for _, c in ipairs({{"gleam", C.ITEM_TM62, C.SPECIES_CLEFAIRY, C.MOVE_DAZZLING_GLEAM},
                        {"rough", C.ITEM_TM63, C.SPECIES_SNUBBULL, C.MOVE_PLAY_ROUGH}}) do
        local name, tm, species, move = table.unpack(c)
        cmd(7)
        givemon(C.SPECIES_MAGIKARP, 5)
        kitmUseTM(tm, 1, "kfry_refused_" .. name)
        dismiss()
        expect(not kitmHasMove(0, move), name .. ": Magikarp does not learn it")
        expect(kitmCount("tmhm", tm) == 1, name .. ": the TM stays")
        kitmCloseBag()
        cmd(7)
        givemon(species, 5)
        kitmUseTM(tm, 1, "kfry_" .. name)
        dismiss()
        expect(kitmHasMove(0, move), name .. ": learned")
        expect(kitmCount("tmhm", tm) == 0, name .. ": used up")
        kitmCloseBag()
    end
    -- summary: a Fairy species with each new move
    cmd(7)
    givemon(C.SPECIES_CLEFABLE, 50, C.MOVE_MOONBLAST, C.MOVE_DAZZLING_GLEAM, C.MOVE_PLAY_ROUGH, C.MOVE_FAIRY_WIND)
    givemon(C.SPECIES_GARDEVOIR, 60, C.MOVE_DRAINING_KISS, C.MOVE_MOONBLAST)
    setflag(C.FLAG_SYS_POKEMON_GET)
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(120)
    hold(KEY.A, 4); wait(30)
    hold(KEY.A, 4); wait(150); shot("kfry_summary_info")
    press(KEY.RIGHT, 2, 60); shot("kfry_summary_moves")
    hold(KEY.A, 4); wait(90); shot("kfry_summary_move_detail")
    press(KEY.DOWN, 1, 30); shot("kfry_summary_move_detail_2")
    press(KEY.DOWN, 1, 30); shot("kfry_summary_move_detail_3")
    press(KEY.DOWN, 1, 30); shot("kfry_summary_move_detail_4")
end)
