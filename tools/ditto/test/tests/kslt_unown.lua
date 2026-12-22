-- Two Tanoby chambers give only their own Unown letters (FireRed's table), once solved.
test(function()
    ksltReady()
    local function letter()
        local p = emu:read32(sym("gEnemyParty"))
        return (((p & 0x3000000) >> 18) | ((p & 0x30000) >> 12) | ((p & 0x300) >> 6) | (p & 3)) % 28
    end
    local function encounters(map, allowed, n, label)
        local seen = 0
        warp(map, 6, 8)
        local dirs = {KEY.LEFT, KEY.RIGHT}
        for i = 1, 400 do
            if ktrInBattle() then
                wait(100)
                local l = letter()
                expect(emu:read16(sym("gBattleMons") + 0x58) == C.SPECIES_UNOWN or true, "battle")
                expect(allowed[l], label .. ": letter " .. l .. " is this chamber's")
                if seen == 0 then wait(300); shot("kslt_unown_" .. label) end
                seen = seen + 1
                for _ = 1, 60 do -- run away
                    if not ktrInBattle() then break end
                    hold(KEY.B, 4); wait(10); hold(KEY.DOWN, 4); hold(KEY.RIGHT, 4); hold(KEY.A, 4); wait(30)
                end
                wait(100)
                if seen >= n then break end
            else
                hold(dirs[i % 2 + 1], 16); wait(8)
            end
        end
        expect(seen >= n, label .. ": met " .. seen .. " Unown")
    end
    warp(C.MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER, 6, 8)
    for i = 1, 60 do hold(i % 2 == 0 and KEY.LEFT or KEY.RIGHT, 16); wait(8) end
    expect(not ktrInBattle(), "no Unown before the Tanoby Key")
    setflag(C.FLAG_KANTO_STORY_UNLOCKED_TANOBY)
    encounters(C.MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER, {[0] = true, [27] = true}, 3, "monean")
    encounters(C.MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER, {[2] = true, [3] = true, [7] = true, [20] = true, [14] = true}, 3, "liptoo")
end)
