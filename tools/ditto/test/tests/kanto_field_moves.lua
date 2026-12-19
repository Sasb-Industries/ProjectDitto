-- Kanto field moves in the field: Flash lights Rock Tunnel, Fly opens the fly map from
-- Kanto without trouble. (Kanto has no boulder objects yet, so Strength is untested here.)
local function partymove(slot, movepos)
    press(KEY.START, 1, 30); press(KEY.A, 1, 60)
    for _ = 2, slot do press(KEY.DOWN, 1, 20) end
    press(KEY.A, 1, 30)
    for _ = 1, movepos do press(KEY.DOWN, 1, 20) end
end

local function flashlevel() return emu:read8(emu:read32(SYM.gSaveBlock1Ptr) + 0x30) end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_PIKACHU, 40, C.MOVE_FLASH)
    givemon(C.SPECIES_PIDGEOT, 40, C.MOVE_FLY)
    giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM02)
    setflag(C.FLAG_BADGE_KANTO_1_GET); setflag(C.FLAG_BADGE_KANTO_3_GET)

    -- Rock Tunnel is dark until Flash is used.
    expect(enterdoor(C.MAP_ROUTE10, 8, 19, C.MAP_ROCK_TUNNEL_1F), "entered Rock Tunnel from Route 10 (" .. where() .. ")")
    shot("kanto_rock_tunnel_dark")
    expect(flashlevel() > 0, "Rock Tunnel is dark (flash level " .. flashlevel() .. ")")
    partymove(1, 1)
    shot("kanto_flash_menu")
    press(KEY.A, 1, 60)
    for _ = 1, 20 do if hascontrol() then break end hold(KEY.B, 4); wait(30) end
    wait(60)
    shot("kanto_rock_tunnel_lit")
    -- Emerald's Flash widens the light to level 1, not 0
    expect(flashlevel() <= 1 and flag(C.FLAG_SYS_USE_FLASH) and at(C.MAP_ROCK_TUNNEL_1F) and hascontrol(), "Flash lights it (flash level " .. flashlevel() .. ", " .. where() .. ")")

    -- Fly from Kanto opens the fly map; cancelling returns to the field.
    warp(C.MAP_PALLET_TOWN, 10, 10)
    partymove(2, 1)
    shot("kanto_fly_menu")
    press(KEY.A, 1, 120)
    shot("kanto_fly_map")
    press(KEY.B, 1, 120)
    press(KEY.B, 1, 60)
    press(KEY.B, 1, 60)
    wait(60)
    expect(at(C.MAP_PALLET_TOWN, 10, 10) and hascontrol(), "the fly map opens and closes from Kanto (" .. where() .. ")")
    shot("kanto_fly_cancelled")
    -- The cursor starts on PALLET TOWN, drawn over the Hoenn map (known: there is no Kanto
    -- fly map yet). A there does nothing; B still leaves.
    partymove(2, 1)
    press(KEY.A, 1, 120)
    press(KEY.A, 1, 60)
    shot("kanto_fly_chosen")
    press(KEY.B, 1, 120); press(KEY.B, 1, 60); press(KEY.B, 1, 60)
    wait(60)
    expect(at(C.MAP_PALLET_TOWN, 10, 10) and hascontrol(), "pressing A on Pallet Town on the fly map does nothing and B leaves (" .. where() .. ")")
end)
