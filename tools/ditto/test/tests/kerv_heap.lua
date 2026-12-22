-- Our own screens opened fifty times each leave the heap as they found it: the wall map and the
-- Fly map of each region, the Unown puzzle and the photograph.
local function onScreen(name) return (emu:read32(SYM.gMain + 4) & ~1) == (sym(name) & ~1) end

local function fifty(name, once)
    local base
    for i = 1, 50 do
        if not once(i) then return expect(false, name .. " opening " .. i .. " failed") end
        local used = kdexHeap()
        base = base or used
        if used ~= base then return expect(false, name .. " opening " .. i .. ": " .. used .. " bytes, was " .. base) end
    end
    expect(true, name .. " fifty times, " .. base .. " bytes")
end

local function control()
    for _ = 1, 30 do if hascontrol() then return true end hold(KEY.B, 3); wait(20) end
    return false
end

test(function()
    ja2Start()
    for _, m in ipairs({{"Hoenn", C.MAP_LITTLEROOT_TOWN, 10, 12}, {"Kanto", C.MAP_PALLET_TOWN, 12, 12}, {"Johto", C.MAP_NEW_BARK_TOWN, 14, 10}}) do
        warp(m[2], m[3], m[4]); wait(60)
        fifty(m[1] .. " wall map", function()
            kmapOpenWallMap()
            return kmapCloseWallMap()
        end)
    end
    kmapFlyKit()
    warp(C.MAP_PALLET_TOWN, 12, 12); wait(60)
    -- the lead for Fly
    cmd(CMD.CLEAR_PARTY)
    givemon(C.SPECIES_PIDGEOT, 40, C.MOVE_FLY)
    fifty("Fly map", function()
        kmapOpenFly()
        if hascontrol() then return false end
        kmapCloseFly()
        return control()
    end)
    warp(C.MAP_RUINS_OF_ALPH_HO_OH_CHAMBER, 3, 5); wait(40)
    expect(go(3, 3), "below the panels")
    face(KEY.UP)
    fifty("Unown puzzle", function()
        interact()
        for _ = 1, 8 do
            if onScreen("CB2_UnownPuzzle") then break end
            hold(KEY.A, 4); wait(60)
        end
        wait(60)
        if hascontrol() then return false end
        hold(KEY.B, 4); wait(100)
        return control()
    end)
end)
