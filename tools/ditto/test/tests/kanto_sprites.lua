-- FireRed's overworld sprites on Kanto maps, on FireRed's own NPCs (placed by
-- tools/ditto/import_frlg_events.py): Pallet Town and Viridian City show FireRed people in
-- FireRed's colours beside Emerald's item ball, cut tree and Viridian gym guard. Also takes
-- screenshots of Hoenn and Johto towns, to compare with a build from before the change.
--
-- Checks, besides the screenshots that must be looked at:
-- - FireRed's NPCs are on screen with their 16-bit graphics ids, and Oak (hidden at new
--   game, as in FireRed) is not;
-- - the NPC palette pool gives each palette tag one slot and no two tags the same slot;
-- - the wanderers wander.

local KS_FIRST_KANTO = 239

-- Waits until the object with graphics id `gid` has moved from where it is now (up to 12 s).
local function ksWanders(gid)
    local o = keFindGfx(gid)
    local before = o and (o.x .. "," .. o.y)
    for _ = 1, 12 do
        wait(60)
        local now = keFindGfx(gid)
        if now and (now.x .. "," .. now.y) ~= before then return true, before end
    end
    return false, before
end

test(function()
    newgame()

    -- Hoenn and Johto, for comparing with a build from before the change.
    for _, v in ipairs({
        {"hoenn_slateport_north", C.MAP_SLATEPORT_CITY, 21, 13},
        {"hoenn_slateport_market", C.MAP_SLATEPORT_CITY, 27, 31},
        {"hoenn_lilycove", C.MAP_LILYCOVE_CITY, 17, 20},
        {"johto_victory_road_gate", C.MAP_VICTORY_ROAD_GATE, 7, 8},
        {"johto_lake_of_rage", C.MAP_LAKE_OF_RAGE, 12, 10},
    }) do
        warp(v[2], v[3], v[4]); wait(60)
        shot("kanto_sprites_" .. v[1])
        local n, ok = kePalettes()
        expect(ok and n <= 8, v[1] .. ": the NPC palettes fit the pool (" .. n .. ")")
    end

    -- Pallet Town: the sign lady and the fat man; Oak only appears in FireRed's opening scene.
    warp(C.MAP_PALLET_TOWN, 10, 11); wait(60)
    shot("kanto_sprites_pallet")
    for _, name in ipairs({"KANTO_WOMAN_1", "KANTO_FAT_MAN"}) do
        expect(keFindGfx(keGfx(name)) ~= nil, "Pallet Town: " .. name .. " is there")
    end
    expect(keFindGfx(keGfx("KANTO_PROF_OAK")) == nil, "Pallet Town: Oak starts hidden")
    expect(keGfx("KANTO_WOMAN_1") >= KS_FIRST_KANTO, "Kanto graphics ids come after Emerald's")
    local n, ok = kePalettes()
    expect(ok and n >= 1 and n <= 8, "Pallet Town: palettes fit the pool (" .. n .. ")")
    local moved, from = ksWanders(keGfx("KANTO_WOMAN_1"))
    shot("kanto_sprites_pallet_moved")
    expect(moved, "Pallet Town: the sign lady wanders (from " .. tostring(from) .. ")")
    n, ok = kePalettes()
    expect(ok, "Pallet Town: palettes unchanged after moving")

    -- Viridian City north: FireRed's townsfolk, Emerald's item ball and cut tree.
    warp(C.MAP_VIRIDIAN_CITY, 20, 9); wait(60)
    shot("kanto_sprites_viridian")
    for _, name in ipairs({"KANTO_OLD_MAN_LYING_DOWN", "KANTO_WOMAN_3", "ITEM_BALL", "CUTTABLE_TREE"}) do
        expect(keFindGfx(keGfx(name)) ~= nil, "Viridian City: " .. name .. " is there")
    end
    n, ok = kePalettes()
    expect(ok and n <= 8, "Viridian City: palettes fit the pool (" .. n .. ")")

    -- Viridian City south: the wandering boy and the tutor beside the cut tree.
    warp(C.MAP_VIRIDIAN_CITY, 16, 25); wait(60)
    shot("kanto_sprites_viridian_south")
    expect(keFindGfx(keGfx("KANTO_FAT_MAN")) ~= nil, "Viridian City south: the tutor is there")
    moved, from = ksWanders(keGfx("KANTO_BOY"))
    shot("kanto_sprites_viridian_south_moved")
    expect(moved, "Viridian City: the boy wanders (from " .. tostring(from) .. ")")
    n, ok = kePalettes()
    expect(ok and n <= 8, "Viridian City south: palettes fit the pool (" .. n .. ")")

    -- The gym: FireRed's old man beside Emerald's guard sprite.
    warp(C.MAP_VIRIDIAN_CITY, 33, 13); wait(60)
    shot("kanto_sprites_viridian_gym")
    expect(keObjectAt(36, 11) ~= nil and keObjectAt(34, 11) ~= nil, "Viridian City: the guard and the old man by the gym")
    n, ok = kePalettes()
    expect(ok, "Viridian City gym: palettes fit the pool (" .. n .. ")")
end)
