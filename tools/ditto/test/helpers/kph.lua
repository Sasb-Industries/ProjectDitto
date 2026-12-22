-- Helpers for the player's Kanto home and the blackout respawn: tests/kph_*.lua.
-- Names start with "kph" so they cannot clash with the other helper files.

-- Arrives in Kanto the way the sea link does: through the cave mouth on Tidal Isle.
function kphArrive()
    warp(C.MAP_ROUTE21_TIDAL_ISLE, 9, 13)
    wait(30)
end

-- Faints the lead and starts the blackout as the field poison / battle loss does
-- (special SetCB2WhiteOut), then waits for the screen to come back.
function kphBlackout(frames)
    keSetHp(1, 0)
    local id = sym("SPECIAL_SetCB2WhiteOut")
    krvRunScript({0x25, id & 0xFF, id >> 8, 0x02})
    wait(frames or 400)
end
