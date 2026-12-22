-- The Pokedex: the Fairy moves on the MOVES page and the Fairy type in the search screen
-- (screenshots kfry_dex_*).
MAX_FRAMES = 60 * 60 * 20

test(function()
    newgame()
    kmenNationalDex()
    for _, n in ipairs({35, 36, 282, 303}) do kdexSet(n, true) end
    kdexOpen(282, 35) -- Gardevoir
    local st = kdexState()
    local moonblast = false
    for i = 1, st.count do if st.moves[i] == C.MOVE_MOONBLAST then moonblast = i end end
    expect(moonblast, "Gardevoir's level list has Moonblast")
    for _ = 1, st.count - 1 do press(KEY.DOWN, 1, 6) end
    wait(40); shot("kfry_dex_gardevoir_moves")
    press(KEY.A, 1, 40); shot("kfry_dex_gardevoir_tms")
    for _ = 1, kdexState().count - 1 do press(KEY.DOWN, 1, 6) end
    wait(40); shot("kfry_dex_gardevoir_tms_end")
    kdexClose()
    -- search: START, Pokedex, SELECT, SEARCH, TYPE, then up to the last type
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(150)
    press(KEY.SELECT, 1, 90); shot("kfry_dex_search_1")
    hold(KEY.A, 4); wait(60)           -- SEARCH
    press(KEY.DOWN, 2, 20); hold(KEY.A, 4); wait(40); shot("kfry_dex_search_types")
    press(KEY.DOWN, 30, 8); wait(40); shot("kfry_dex_search_types_end")
    for i = 1, 4 do
        press(KEY.UP, 1, 20); shot("kfry_dex_search_types_up" .. i)
    end
end)
