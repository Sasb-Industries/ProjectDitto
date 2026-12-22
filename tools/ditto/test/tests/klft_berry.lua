-- Berry trees do not die out: a tree at its ninth regrowth, left for 100 days, is still there.
test(function()
    newgame()
    setflag(C.FLAG_SYS_CLOCK_SET)
    warp(C.MAP_PETALBURG_CITY, 15, 12); wait(60)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    local tree = sb1 + emu:read32(sym("gDittoTestBerryTreesOffset")) + 8 * 100
    emu:write8(tree, 1)            -- CHERI
    emu:write8(tree + 1, 5)        -- stage: berries
    emu:write16(tree + 2, 5)
    emu:write8(tree + 4, 3)
    emu:write8(tree + 5, 9)        -- regrown 9 times
    local days = emu:read16(sb2 + 0xA0)
    emu:write16(sb2 + 0xA0, (days - 100) & 0xFFFF)
    for _ = 1, 6 do walk(KEY.LEFT, 1); walk(KEY.RIGHT, 1); wait(30) end
    warp(C.MAP_LITTLEROOT_TOWN, 10, 10); wait(60)
    sb1 = emu:read32(SYM.gSaveBlock1Ptr) -- the save blocks move on a map load
    sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    tree = sb1 + emu:read32(sym("gDittoTestBerryTreesOffset")) + 8 * 100
    local now = emu:read16(sb2 + 0xA0)
    expect(now == days, "time based events ran (" .. now .. ", " .. days .. ")")
    log("tree " .. emu:read8(tree) .. " stage " .. (emu:read8(tree + 1) & 0x7F) .. " regrowth " .. (emu:read8(tree + 5) & 15))
    expect(emu:read8(tree) == 1 and (emu:read8(tree + 1) & 0x7F) > 0, "the tree is still there")
    expect((emu:read8(tree + 5) & 15) <= 9, "regrowth count capped")
end)
