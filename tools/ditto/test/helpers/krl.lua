-- Helpers for the "lose the early rival battles" tests: tests/krl_*.lua.
-- Names start with "krl" so they cannot clash with the other helper files.

-- A new game whose only Pokemon is a level 2 Magikarp with Splash, so every battle is lost.
-- HOENN POKéDEX, no badges, standing wherever newgame() leaves the player.
function krlStart()
    newgame()
    givemon(C.SPECIES_MAGIKARP, 2, C.MOVE_SPLASH)
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_POKEDEX_GET)
    ktrSetBattleStyle()
    repel()
end

-- Presses A until a battle starts (screenshotting nothing), or fails after `limit` presses.
function krlUntilBattle(limit, shotName)
    for _ = 1, limit or 300 do
        if ktrInBattle() then
            if shotName then shot(shotName) end
            return true
        end
        hold(KEY.A, 4); wait(16)
    end
    return false
end

-- Plays out a battle and its aftermath with A until the player has control, screenshotting
-- every 12th press as <prefix>_<n>. Returns the number of presses.
function krlPlayOut(prefix, limit)
    local n = 0
    -- hascontrol() can answer yes during a battle, so also wait until the battle code is gone
    while ktrInBattle() or not hascontrol() do
        hold(KEY.A, 4); wait(16)
        n = n + 1
        if prefix and n % 6 == 0 then shot(prefix .. "_" .. n) end
        if n > (limit or 600) then error("never got control back; " .. where()) end
    end
    wait(30)
    return n
end
