-- FIGY, WIKI, MAGO, AGUAV and IAPAPA heal a quarter of max HP (they healed an eighth).
MAX_FRAMES = 60 * 60 * 40

test(function()
    newgame()
    local berries = {C.ITEM_FIGY_BERRY, C.ITEM_WIKI_BERRY, C.ITEM_MAGO_BERRY, C.ITEM_AGUAV_BERRY, C.ITEM_IAPAPA_BERRY}
    local BMON = 0x58
    for i, berry in ipairs(berries) do
        kbaiStart({{species = C.SPECIES_MAGIKARP, level = 50, moves = {C.MOVE_SPLASH, C.MOVE_SPLASH, C.MOVE_SPLASH, C.MOVE_SPLASH}}},
            {{species = C.SPECIES_WAILORD, level = 100, moves = {C.MOVE_SPLASH}}}, 5)
        kbaiMenu()
        local mon = sym("gBattleMons")
        local max = kbaiMon(0, "maxHP")
        local before = max // 3
        emu:write16(mon + 0x28, before)
        emu:write16(mon + 0x2E, berry)
        kbaiTurn(1, 5)
        kbaiMenu()
        local healed = kbaiMon(0, "hp") - before
        log(string.format("berry %d: max %d, healed %d", i, max, healed))
        expect(healed == max // 4, "berry " .. i .. " healed " .. healed .. " of " .. max)
        expect(emu:read16(mon + 0x2E) == 0, "berry " .. i .. " was eaten")
        kbaiEnd()
    end
end)
