-- 16 boxes through the PC with real inputs: deposit into boxes 1, 14, 15 and 16, rename and
-- re-wallpaper box 16, move a Pokemon between boxes, save, reset and continue (byte for byte),
-- save again into the other copy, then damage the newest copy's flash and load the older one.
local function tap(k, w) hold(k, 4); wait(w or 60) end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    local sp = {C.SPECIES_PIKACHU, C.SPECIES_EEVEE, C.SPECIES_ABRA, C.SPECIES_GASTLY, C.SPECIES_DRATINI, C.SPECIES_SNORLAX}
    for _, s in ipairs(sp) do givemon(s, 20) end
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 10, 2)
    face(KEY.UP)
    tap(KEY.A, 150); tap(KEY.A, 150); tap(KEY.A, 150); tap(KEY.A, 150); tap(KEY.A, 200)
    press(KEY.DOWN, 1, 30)
    tap(KEY.A, 200)                              -- DEPOSIT
    -- Party slot 1 goes to the box `rights` to the right of the chooser's box.
    local function deposit(rights, tag)
        tap(KEY.A, 60); tap(KEY.A, 90)           -- the Pokemon, STORE
        for _ = 1, math.abs(rights) do press(rights > 0 and KEY.RIGHT or KEY.LEFT, 1, 30) end
        shot(tag)
        tap(KEY.A, 150)
    end
    local want = {{1, C.SPECIES_PIKACHU}, {14, C.SPECIES_EEVEE}, {15, C.SPECIES_ABRA}, {16, C.SPECIES_GASTLY}}
    deposit(0, "kbox_pc_1_box1")
    deposit(-3, "kbox_pc_2_box14")
    deposit(1, "kbox_pc_3_box15")
    deposit(1, "kbox_pc_4_box16")
    for _, w in ipairs(want) do
        local m = kboxAt(w[1], 0)
        -- the chooser may remember a box; report where everything went
        if not (m and m.species == w[2]) then
            for b = 1, 16 do local x = kboxAt(b, 0); if x then log("box " .. b .. " has " .. x.species) end end
        end
        expect(m and m.species == w[2] and m.level == nil, "box " .. w[1] .. " holds species " .. w[2])
    end
    tap(KEY.B, 90); tap(KEY.B, 150)              -- "continue box operations?"
    press(KEY.DOWN, 1, 30)
    tap(KEY.A, 200)                              -- MOVE POKEMON
    expect(kstrCount() == 2, "two Pokemon left in the party")
    shot("kbox_pc_5_move")
    press(KEY.UP, 1, 30); press(KEY.LEFT, 1, 90) -- the box title, then left of box 1
    shot("kbox_pc_6_box16")
    local oldName, oldPaper = kboxName(16), kboxPaper(16)
    tap(KEY.A, 60); shot("kbox_pc_7_titlemenu")
    press(KEY.DOWN, 2, 20); tap(KEY.A, 200)      -- NAME
    shot("kbox_pc_8_naming")
    for _ = 1, 8 do tap(KEY.B, 20) end
    tap(KEY.A, 30); press(KEY.RIGHT, 1, 20); tap(KEY.A, 30); press(KEY.RIGHT, 1, 20); tap(KEY.A, 30)
    hold(KEY.START, 4); wait(40); tap(KEY.A, 200)
    shot("kbox_pc_9_renamed")
    expect(kboxName(16) ~= oldName, "box 16 has a new name " .. kboxName(16))
    tap(KEY.A, 60); press(KEY.DOWN, 1, 20); tap(KEY.A, 60)  -- WALLPAPER
    shot("kbox_pc_10_wallpaper")
    press(KEY.DOWN, 1, 20); tap(KEY.A, 60)       -- the second set
    shot("kbox_pc_11_set")
    press(KEY.DOWN, 1, 20); tap(KEY.A, 200)
    shot("kbox_pc_12_papered")
    expect(kboxPaper(16) ~= oldPaper, "box 16 has a new wallpaper " .. oldPaper .. " -> " .. kboxPaper(16))

    -- Move Gastly from box 16 (slot 0) to box 15 (slot 3). DOWN from the title lands on column 3.
    press(KEY.DOWN, 1, 30); press(KEY.LEFT, 2, 30)
    tap(KEY.A, 60); tap(KEY.A, 90)               -- MOVE
    press(KEY.UP, 1, 30); press(KEY.LEFT, 1, 150)
    press(KEY.DOWN, 1, 60); press(KEY.RIGHT, 1, 60)
    shot("kbox_pc_13_holding")
    tap(KEY.A, 60); tap(KEY.A, 90)               -- PLACE
    shot("kbox_pc_14_placed")
    local m = kboxAt(15, 3)
    expect(m and m.species == C.SPECIES_GASTLY and not kboxAt(16, 0), "Gastly moved from box 16 to box 15")
    for _ = 1, 6 do tap(KEY.B, 120) end
    dismiss()
    expect(hascontrol(), "out of the PC")

    local first = kboxImage()
    kboxSave("kbox_pc_15_save1")
    local c0, c1 = kboxCounter(0), kboxCounter(1)
    log("counters after one save: " .. tostring(c0) .. " / " .. tostring(c1))
    kboxReload("kbox_pc_16_reload")
    expect(not kboxDiff(kboxImage(), first), "after a reset PC storage is byte for byte the same (" .. tostring(kboxDiff(kboxImage(), first)) .. ")")
    expect(kboxAt(14, 0).species == C.SPECIES_EEVEE and kboxAt(15, 3).species == C.SPECIES_GASTLY, "boxes 14 and 15 came back")
    shot("kbox_pc_17_continued")

    -- A second, different save goes into the other copy.
    emu:write8(kboxStorage() + 0x9694 + 13, 7)    -- box 14's wallpaper, so the two copies differ
    local second = kboxImage()
    kboxSave("kbox_pc_18_save2")
    local d0, d1 = kboxCounter(0), kboxCounter(1)
    log("counters after two saves: " .. tostring(d0) .. " / " .. tostring(d1))
    expect(d0 and d1 and math.abs(d0 - d1) == 1, "both save copies are in use, one save apart")
    kboxReload()
    expect(not kboxDiff(kboxImage(), second), "the newest copy loads")

    -- Damage a storage sector of the newest copy: the older one must load.
    local newest = d0 > d1 and 0 or 1
    local sector = kboxFind(newest, 14)          -- the last storage chunk (box 16 and the names)
    local off = 0
    local data = kboxFlashRead(sector, 0, 0xF80)
    while data:byte(off + 1) == 0 do off = off + 1 end
    log("damaging sector " .. sector .. " offset " .. off)
    kboxFlashProgram(sector, off, 0)
    expect(kboxFlashByte(sector, off) == 0, "the flash byte is damaged")
    kboxReload("kbox_pc_19_damaged", true)
    expect(not kboxDiff(kboxImage(), first), "the older copy loads (" .. tostring(kboxDiff(kboxImage(), first)) .. ")")
    shot("kbox_pc_20_older")
end)
