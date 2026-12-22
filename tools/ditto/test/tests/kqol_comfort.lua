-- Run indoors, offer another Repel, name a received HM's move.
local function tilesIn(frames, dir, run)
    local x0, y0 = pos()
    emu:setKeys(run and (dir | KEY.B) or dir); wait(frames); emu:setKeys(0); wait(30)
    local x, y = pos()
    return math.abs(x - x0) + math.abs(y - y0)
end

test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 50)

    setflag(C.FLAG_SYS_B_DASH)
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 2, 6)
    face(KEY.RIGHT)
    local walked = tilesIn(48, KEY.RIGHT, false)
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 2, 6)
    face(KEY.RIGHT)
    local ran = tilesIn(48, KEY.RIGHT, true)
    log("indoors: walked " .. walked .. ", ran " .. ran)
    expect(ran >= walked + 2, "B runs indoors")

    giveitem(C.ITEM_SUPER_REPEL, 2)
    setvar(C.VAR_REPEL_STEP_COUNT, 1)
    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    expect(step(KEY.DOWN) or step(KEY.LEFT), "took a step")
    wait(60); shot("kqol_repel_ask")
    expect(inscript("EventScript_RepelWoreOff"), "the wear-off offers another")
    expect(untilmenu(), "yes/no")
    hold(KEY.A, 4); wait(120)
    shot("kqol_repel_used")
    advance()
    expect(var(C.VAR_REPEL_STEP_COUNT) >= 199, "a Super Repel was used (" .. var(C.VAR_REPEL_STEP_COUNT) .. ")")
    expect(kitmCount("items", C.ITEM_SUPER_REPEL) == 1, "one was taken from the bag")

    -- NO keeps it; with none left, only the old message.
    setvar(C.VAR_REPEL_STEP_COUNT, 1)
    step(KEY.UP); wait(60); untilmenu(); hold(KEY.B, 4); wait(40)
    dismiss()
    expect(var(C.VAR_REPEL_STEP_COUNT) == 0 and kitmCount("items", C.ITEM_SUPER_REPEL) == 1, "NO uses nothing")

    -- The Cutter gives HM01: the message names the move.
    warp(C.MAP_RUSTBORO_CITY_CUTTERS_HOUSE, 7, 6)
    face(KEY.UP); interact()
    local seen = false
    for _ = 1, 40 do
        if inscript("EventScript_ObtainedItem") then seen = true; break end
        wait(60)
        if not inscript("EventScript_ObtainedItem") then hold(KEY.A, 4) end
    end
    expect(seen, "the obtained message shows")
    wait(200); shot("kqol_hm_received")
    advance()
    expect(flag(C.FLAG_RECEIVED_HM_CUT), "HM01 was received")
end)
