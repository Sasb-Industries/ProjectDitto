-- Helpers for Jirachi's seven wishes (tests/kwish_*.lua). Names start with "kwish".

-- A new game with a strong lead and the quest begun (the STAR CHART in the bag).
function kwishReady()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_DRAGON_CLAW)
    ktrSetBattleStyle()
    setflag(C.FLAG_JOHTO_WISH_STARTED)
    giveitem(C.ITEM_STAR_CHART)
end

-- Faces the direction and talks, pressing A through the text (YES to any question).
function kwishSay(dir, tag)
    face(dir); interact(); wait(120)
    if tag then shot(tag) end
    return advance(60)
end

-- Sets all seven granted.
function kwishAllDone()
    for _, f in ipairs({C.FLAG_JOHTO_WISH_DONE_TREE, C.FLAG_JOHTO_WISH_DONE_LETTER,
        C.FLAG_JOHTO_WISH_DONE_FLOWERS, C.FLAG_JOHTO_WISH_DONE_BATTLE, C.FLAG_JOHTO_WISH_DONE_BELL,
        C.FLAG_JOHTO_WISH_DONE_SONG, C.FLAG_JOHTO_WISH_DONE_SKIES}) do setflag(f) end
end
