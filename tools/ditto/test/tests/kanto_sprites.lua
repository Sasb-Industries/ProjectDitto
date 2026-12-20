-- FireRed's overworld sprites on Kanto maps: the gallery of ported NPCs on Pallet Town
-- and Viridian City (placeholder objects, see their scripts.inc) shows FireRed people in
-- FireRed's colours beside Emerald's item ball and cut tree and the player. Also takes
-- screenshots of Hoenn and Johto towns, to compare with a build from before the change.
--
-- Checks, besides the screenshots that must be looked at:
-- - every gallery object is on screen with its 16-bit graphics id;
-- - the NPC palette pool gives each palette tag one slot and no two tags the same slot;
-- - the wanderers wander; talking to one shows its text.

local KS_FIRST_KANTO = 239

-- Active objects on the current map: {gid, x, y, slot}.
local function ksObjects()
    local out = {}
    local base = sym("gObjectEvents")
    for i = 0, 15 do
        local o = base + i * 0x24
        if emu:read8(o) & 1 == 1 then
            local spriteId = emu:read8(o + 0x23)
            -- gSprites[spriteId].oam attr2 bits 12-15 hold the palette number (struct Sprite is 0x44 bytes).
            local attr2 = emu:read16(sym("gSprites") + spriteId * 0x44 + 4)
            table.insert(out, {gid = emu:read16(o + 4), x = emu:read16(o + 0x10) - 7, y = emu:read16(o + 0x12) - 7,
                               slot = attr2 >> 12, invisible = emu:read8(o + 1) & 0x20 ~= 0})
        end
    end
    return out
end

-- The palette tag a graphics id's graphics info asks for.
local function ksPalTag(gid)
    local info = emu:read32(sym("gObjectEventGraphicsInfoPointers") + gid * 4)
    return emu:read16(info + 2)
end

-- Every object with a palette in the NPC pool (slots 2-9) must share its slot only with
-- objects of the same palette tag. Returns the number of distinct pool tags on screen.
local function ksCheckPalettes(where)
    local slotOfTag, tagOfSlot, n = {}, {}, 0
    for _, o in ipairs(ksObjects()) do
        if o.slot >= 2 and o.slot <= 9 and not o.invisible then
            local tag = ksPalTag(o.gid)
            if slotOfTag[tag] == nil then n = n + 1 end
            expect(slotOfTag[tag] == nil or slotOfTag[tag] == o.slot,
                string.format("%s: palette tag %#x is in one slot (gid %d at %d,%d uses %d, earlier %s)", where, tag, o.gid, o.x, o.y, o.slot, tostring(slotOfTag[tag])))
            expect(tagOfSlot[o.slot] == nil or tagOfSlot[o.slot] == tag,
                string.format("%s: slot %d holds one palette (gid %d at %d,%d wants %#x, slot has %#x)", where, o.slot, o.gid, o.x, o.y, tag, tagOfSlot[o.slot] or 0))
            slotOfTag[tag], tagOfSlot[o.slot] = o.slot, tag
        end
    end
    return n
end

local function ksFind(gid)
    for _, o in ipairs(ksObjects()) do
        if o.gid == gid then return o end
    end
    return nil
end

local function ksGfx(name) return hconst("constants/event_objects.h", "OBJ_EVENT_GFX_" .. name) end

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
        expect(ksCheckPalettes(v[1]) <= 8, v[1] .. ": the NPC palettes fit the pool")
    end

    -- Pallet Town: four FireRed palettes plus Emerald's item ball.
    warp(C.MAP_PALLET_TOWN, 10, 11); wait(60)
    shot("kanto_sprites_pallet_still")
    local pallet = {"KANTO_WOMAN_1", "KANTO_FAT_MAN", "KANTO_PROF_OAK", "KANTO_SNORLAX", "KANTO_MISTY", "KANTO_NURSE", "ITEM_BALL"}
    for _, name in ipairs(pallet) do
        expect(ksFind(ksGfx(name)) ~= nil, "Pallet Town: " .. name .. " is there")
    end
    expect(ksGfx("KANTO_SNORLAX") >= KS_FIRST_KANTO and ksGfx("KANTO_SNORLAX") > 255, "Kanto graphics ids go past 255")
    expect(ksCheckPalettes("Pallet Town") == 5, "Pallet Town: four FireRed palettes and Emerald's NPC 3 in the pool")
    local ball, oak = ksFind(ksGfx("ITEM_BALL")), ksFind(ksGfx("KANTO_PROF_OAK"))
    expect(ball and oak and ball.slot ~= oak.slot, "Pallet Town: the Emerald item ball and Oak use different palettes")

    local lady = ksFind(ksGfx("KANTO_WOMAN_1"))
    local before = lady and (lady.x .. "," .. lady.y)
    local moved = false
    for _ = 1, 12 do
        wait(60)
        local now = ksFind(ksGfx("KANTO_WOMAN_1"))
        if now and (now.x .. "," .. now.y) ~= before then moved = true; break end
    end
    shot("kanto_sprites_pallet_moved")
    expect(moved, "Pallet Town: the sign lady wanders (from " .. tostring(before) .. ")")
    expect(ksCheckPalettes("Pallet Town after moving") == 5, "Pallet Town: palettes unchanged after moving")

    -- Talk to Misty at (8,10) from (9,10).
    warp(C.MAP_PALLET_TOWN, 9, 10); wait(30)
    face(KEY.LEFT); interact()
    shot("kanto_sprites_pallet_misty_talk")
    expect(dismiss() > 0, "Pallet Town: Misty talks")
    face(KEY.DOWN); wait(10)
    shot("kanto_sprites_pallet_misty_after")

    -- Viridian City: the Rocket, Giovanni and Blue beside FireRed townsfolk and Emerald's
    -- item ball and Emerald's guard.
    warp(C.MAP_VIRIDIAN_CITY, 20, 9); wait(60)
    shot("kanto_sprites_viridian_still")
    for _, name in ipairs({"KANTO_OLD_MAN_1", "KANTO_WOMAN_3", "KANTO_ROCKET_M", "KANTO_BLUE", "ITEM_BALL"}) do
        expect(ksFind(ksGfx(name)) ~= nil, "Viridian City: " .. name .. " is there")
    end
    expect(ksCheckPalettes("Viridian City") >= 3, "Viridian City: palettes fit the pool")
    warp(C.MAP_VIRIDIAN_CITY, 16, 25); wait(60)
    shot("kanto_sprites_viridian_south_still")
    local boy = ksFind(ksGfx("KANTO_BOY"))
    before = boy and (boy.x .. "," .. boy.y)
    moved = false
    for _ = 1, 12 do
        wait(60)
        local now = ksFind(ksGfx("KANTO_BOY"))
        if now and (now.x .. "," .. now.y) ~= before then moved = true; break end
    end
    shot("kanto_sprites_viridian_south_moved")
    expect(moved, "Viridian City: the boy wanders (from " .. tostring(before) .. ")")
    expect(ksFind(ksGfx("CUTTABLE_TREE")) ~= nil, "Viridian City: Emerald's cut tree is there")
    expect(ksCheckPalettes("Viridian City south") <= 8, "Viridian City south: palettes fit the pool")
    warp(C.MAP_VIRIDIAN_CITY, 33, 13); wait(60)
    shot("kanto_sprites_viridian_gym")
end)
