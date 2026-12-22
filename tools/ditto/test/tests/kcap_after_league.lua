-- After the Hoenn league nothing disobeys, even a level 100 Pokemon with no badge flag but
-- the game-clear one. Before it, the last step (all eight Hoenn badges) has no cap either.
test(function()
    newgame()
    setflag(C.FLAG_SYS_GAME_CLEAR)
    expect(kcapOn() == 100, "no cap after the league")
    local d, n = kcapFight("kcap_after", 100, 25)
    expect(n >= 20 and d == 0, "level 100 obeys after the league (" .. d .. "/" .. n .. ")")
end)
