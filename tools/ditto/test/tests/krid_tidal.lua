-- Emerald's S.S. TIDAL: board at Slateport, save and CONTINUE aboard and again on arrival, black
-- out after leaving the harbour.
MAX_FRAMES = 60 * 60 * 30
local function talkThrough(dest, n, tag)
    for i = 1, (n or 40) do
        if map() == dest and hascontrol() then return true end
        wait(90)
        if tag and i <= 4 then shot(tag .. "_" .. i) end
        hold(KEY.A, 4)
    end
    return map() == dest
end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_GAME_CLEAR)
    setflag(C.FLAG_RECEIVED_SS_TICKET)
    giveitem(C.ITEM_SS_TICKET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    setvar(C.VAR_SS_TIDAL_SCOTT_STATE, 1)
    repel(); ktrSetBattleStyle(); kclkSet(1, 12)

    warp(C.MAP_SLATEPORT_CITY_HARBOR, 8, 11)
    wait(60); face(KEY.UP); interact()
    expect(talkThrough(C.MAP_SS_TIDAL_CORRIDOR, 30, "krid_tidal_board"), "aboard (" .. where() .. ")")
    for _ = 1, 8 do if hascontrol() then break end; wait(60); hold(KEY.A, 4) end
    wait(60)
    kridSaveContinue("krid_tidal_aboard")

    warp(C.MAP_SS_TIDAL_ROOMS, 15, 13)
    for _ = 1, 3 do
        if var(C.VAR_SS_TIDAL_STATE) == 4 then break end
        go(15, 13); face(KEY.UP); interact()
        for _ = 1, 25 do
            wait(90)
            if hascontrol() then break end
            hold(KEY.A, 4)
        end
    end
    expect(var(C.VAR_SS_TIDAL_STATE) == 4, "made land (" .. var(C.VAR_SS_TIDAL_STATE) .. ")")
    kridSaveContinue("krid_tidal_landed_aboard")
    warp(C.MAP_SS_TIDAL_CORRIDOR, 1, 10)
    wait(60); face(KEY.DOWN); interact()
    expect(talkThrough(C.MAP_LILYCOVE_CITY_HARBOR, 30), "ashore (" .. where() .. ")")
    wait(60)
    kridSaveContinue("krid_tidal_harbor")
    kridWeakLead()
    kridLoseWild("krid_tidal_blackout")
    expect(map() == C.MAP_LILYCOVE_CITY or map() == C.MAP_LILYCOVE_CITY_POKEMON_CENTER_1F, "woke in Lilycove (" .. where() .. ")")
    kclkRelease()
end)
