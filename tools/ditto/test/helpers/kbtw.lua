-- Helpers for Johto's Battle Tower (tests/kbtw_*.lua). Names start with "kbtw".

function kbtwReady(champion, weak)
    newgame()
    ktrSetBattleStyle()
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_B_DASH)
    if champion then setflag(C.FLAG_SYS_GAME_CLEAR) end
    clearparty()
    local moves = weak and C.MOVE_SPLASH or C.MOVE_TACKLE
    givemon(C.SPECIES_MAGIKARP, 50, moves)
    givemon(C.SPECIES_FEEBAS, 50, moves)
    givemon(C.SPECIES_CATERPIE, 50, moves)
    repel()
end

-- Reads text with A until a yes/no box or control. Returns everything said.
function kbtwRead(prefix)
    local seen, last = {}, ""
    for i = 1, 60 do
        wait(150)
        local msg = keMessage():gsub("\n", " ")
        if msg ~= last then
            last = msg; seen[#seen + 1] = msg
            if prefix then shot(prefix .. "_" .. #seen) end
        end
        if menuopen() or incontrol() then break end
        hold(KEY.A, 4)
    end
    return table.concat(seen, " / ")
end

function kbtwSaid(all, what) return expect(all:find(what, 1, true) ~= nil, "said '" .. what .. "' (" .. all .. ")") end

-- The last heal location (SaveBlock1: map group, map num, warp, x, y at 0x1C).
function kbtwHeal()
    local sb = emu:read32(SYM.gSaveBlock1Ptr)
    return emu:read8(sb + 0x1C) * 256 + emu:read8(sb + 0x1D)
end

-- Talks to the 1F receptionist and says yes; rides until the player is in the Frontier's lobby
-- with control again. Returns everything said.
function kbtwRideUp(prefix)
    warp(C.MAP_BATTLE_TOWER_1F, 7, 7)
    face(KEY.UP); interact()
    local said = kbtwRead(prefix)
    wait(60)
    hold(KEY.A, 4) -- YES
    local shotElevator = false
    for i = 1, 900 do
        wait(8)
        if map() == C.MAP_BATTLE_TOWER_ELEVATOR and not shotElevator then
            wait(60); if prefix then shot(prefix .. "_elevator") end; shotElevator = true
        end
        if map() == C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY then break end
        if map() == C.MAP_BATTLE_TOWER_1F and i % 4 == 0 then hold(KEY.A, 2) end
    end
    expect(shotElevator, "rode the elevator")
    wait(150)
    return said
end
