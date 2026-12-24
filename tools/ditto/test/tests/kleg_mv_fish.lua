-- Emerald Legacy's quicker fishing and eggs: the SUPER ROD never needs a second round of dots, and an
-- egg cycle is 192 steps.
test(function()
    kincReady(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F)
    kincEgg(C.SPECIES_PICHU, 9)
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F, 7, 7)
    local counter = emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestStepCounterOffset"))
    emu:write8(counter, 0)
    local n = 0
    while kincCycles(kincMon(kincParty())) == 9 and n < 300 do step(n % 2 == 0 and KEY.LEFT or KEY.RIGHT); n = n + 1 end
    expect(n >= 191 and n <= 193, "one egg cycle took " .. n .. " steps")

    giveitem(C.ITEM_SUPER_ROD)
    warp(C.MAP_ROUTE106, 30, 13); wait(60); shot("kleg_fish_spot")
    emu:write16(emu:read32(SYM.gSaveBlock1Ptr) + 0x496, C.ITEM_SUPER_ROD)
    local func, tasks = sym("Task_Fishing"), sym("gTasks")
    local bites, most = 0, 0
    for try = 1, 24 do
        face(KEY.UP); hold(KEY.SELECT, 4)
        for f = 1, 1500 do
            local t
            for i = 0, 15 do
                if emu:read8(tasks + i * 40 + 4) ~= 0 and emu:read32(tasks + i * 40) & ~1 == func & ~1 then t = tasks + i * 40 end
            end
            if t then
                local st = emu:read16(t + 8)
                most = math.max(most, emu:read16(t + 8 + 2 * 12))
                if st == 7 then bites = bites + 1; emu:setKeys(KEY.A); wait(2); emu:setKeys(0)
                elseif st >= 9 and f % 20 == 0 then emu:setKeys(KEY.A); wait(2); emu:setKeys(0) end
            elseif f > 30 then break end
            wait(1)
        end
        if not hascontrol() then fleebattle(); wait(60) end
    end
    log("fished 24 times: " .. bites .. " bites, most rounds " .. most)
    expect(bites > 3 and most == 1, "never a second round: " .. bites .. " bites, " .. most .. " rounds")
end)
