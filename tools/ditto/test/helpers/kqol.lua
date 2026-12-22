-- Helpers for the quality-of-life tests (tests/kqol_*.lua).

-- Gives the party Pokemon in `slot` (0-based) the shiny value `value` by changing its
-- trainer ID, re-encrypting its data to match (the checksum is over the plain data).
function kqolSetShinyValue(slot, value)
    local mon = sym("gPlayerParty") + slot * 100
    local personality, old = emu:read32(mon), emu:read32(mon + 4)
    local new = (personality ~ value) & 0xFFFFFFFF
    for i = 0, 11 do
        local a = mon + 32 + i * 4
        emu:write32(a, emu:read32(a) ~ old ~ new)
    end
    emu:write32(mon + 4, new)
end

-- Opens the summary screen of the party Pokemon in `slot` (0-based).
function kqolSummary(slot)
    partymove(slot, -1)
    wait(120)
end

-- The first four move ids of a party slot (0-based), via test command 17.
function kqolMoves(slot) return kitmMoves(slot) end

-- Faces the object at (ox, oy) from an open tile beside it. Returns false if none.
function kqolFaceObject(mapConst, ox, oy)
    for _, s in ipairs({{0, 1, KEY.UP}, {0, -1, KEY.DOWN}, {-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}}) do
        warp(mapConst, ox + s[1], oy + s[2])
        local _, col, elev = tile(ox + s[1], oy + s[2])
        if col == 0 and elev == 3 then face(s[3]); return true end
    end
    return false
end

-- Talks to an NPC that wanders one tile about (hx, hy), wherever it is now. Its walk depends
-- on timing, so a test cannot count on finding it at home.
function kqolTalkWanderer(hx, hy)
    for _ = 1, 20 do
        for dy = -1, 1 do
            for dx = -1, 1 do
                if objat(hx + dx, hy + dy) then
                    if talkto(hx + dx, hy + dy) then
                        wait(20)
                        if not hascontrol() then return true end
                    end
                end
            end
        end
        wait(30)
    end
    return false
end
