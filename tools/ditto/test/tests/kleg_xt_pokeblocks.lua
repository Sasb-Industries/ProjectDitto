-- A Pokemon goes on eating Pokeblocks past full sheen, and each still raises a condition; it only
-- refuses once all five conditions are full. And the TRICK HOUSE's last prize brings an EEVEE.
local COOL, SHEEN = 22, 48
test(function()
    kextStart(); clearparty(); givemon(C.SPECIES_ZIGZAGOON, 20)
    giveitem(C.ITEM_POKEBLOCK_CASE)
    local p = sym("gBagPockets") + 8 * 3 -- the berries' pocket: pokeblocks follow it in the save
    local base = emu:read32(p) + emu:read8(p + 4) * 4
    for i = 0, 9 do
        for k, v in ipairs({1, 40, 0, 0, 0, 0, 90}) do emu:write8(base + i * 8 + k - 1, v) end
    end
    warp(C.MAP_OLDALE_TOWN, 9, 10); wait(30)
    emu:write16(emu:read32(SYM.gSaveBlock1Ptr) + 0x496, C.ITEM_POKEBLOCK_CASE)
    -- 40 cool and 90 sheen a block: 40, 80 at full strength, then less and less
    local cool0, sheen0, full = 0, 0, 0
    for i = 1, 5 do
        hold(KEY.SELECT, 4); wait(150)
        for k = 1, 5 do hold(KEY.A, 4); wait(100); if i == 1 then shot("kleg_pb_" .. k) end end
        wait(300); if i == 5 then shot("kleg_pb_fed") end
        for _ = 1, 30 do hold(KEY.B, 4); wait(50); if hascontrol() and (emu:read32(sym("gMain") + 4) & ~1) == (sym("CB2_Overworld") & ~1) then break end end
        wait(60)
        local cool, sheen = klegData(0, COOL), klegData(0, SHEEN)
        log("visit " .. i .. ": cool " .. cool0 .. " -> " .. cool .. ", sheen " .. sheen0 .. " -> " .. sheen)
        if sheen0 == 255 and cool > cool0 then full = full + 1 end
        cool0, sheen0 = cool, sheen
    end
    expect(full >= 2, "it ate past full sheen and gained each time")
end)
