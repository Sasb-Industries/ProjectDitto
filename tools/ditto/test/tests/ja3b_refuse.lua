-- Entry refused: an EGG first, a fainted lead, every PC box full. Nothing is given and no contest starts.
test(function()
    ja3bReady()
    local function refused(tag, needle)
        warp(C.MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 4); wait(60)
        ja3bOffer(needle, tag)
        expect(at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE) and var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 0 and ja3bBalls() == 0,
               tag .. ": no contest (" .. where() .. ")")
    end
    local hp = emu:read16(ja3bMon(0) + 0x56)
    ja3bSetHP(0, 0)
    refused("ja3b_ref_fainted", "can't battle")
    ja3bSetHP(0, hp)

    local box = sym("gPokemonStoragePtr")
    local base = emu:read32(box) + 4
    local mon = {}
    for k = 0, 79 do mon[k] = emu:read8(ja3bMon(0) + k) end
    for s = 0, 419 do for k = 0, 79 do emu:write8(base + s * 80 + k, mon[k]) end end
    refused("ja3b_ref_boxes", "BOXES are full")
    for s = 0, 419 do for k = 0, 79 do emu:write8(base + s * 80 + k, 0) end end

    ja3bSetEgg(0)
    refused("ja3b_ref_egg", "EGG")
end)
