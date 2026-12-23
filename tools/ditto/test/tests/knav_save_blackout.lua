-- Saving on the summit and continuing: the scene still plays.
test(function()
    knavReady(); knavOpen()
    warp(C.MAP_NAVEL_ROCK_SUMMIT, 9, 16)
    ja9bSaveContinue()
    expect(at(C.MAP_NAVEL_ROCK_SUMMIT, 9, 16), "continued on the summit (" .. where() .. ")")
    shot("knav_save_continued")
    knavScene(C.SPECIES_RAIKOU, "save_raikou")
    expect(ja9Run(), "ran"); expect(ja9BackToField(), "back")

end)
