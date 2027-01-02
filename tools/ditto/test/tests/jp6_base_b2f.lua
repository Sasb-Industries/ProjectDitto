-- Rocket base B2F as the player walks it: Lance heals from either trigger, the executive from either
-- side of the door (the player follows Lance up to the machine), the Electrodes from their real side
-- (x 8), each walking the player back as Crystal does, and no scripted step into a wall or anybody.
local function bad() return emu:read16(SYM.gDittoBadStepCount) end
local function scene(chunks)
    local b = 0
    for k = 1, chunks do b = b + ja6Mash(25) end
    return b
end
test(function()
    newgame()
    kjtBeatAll()
    ja6Army()
    -- Lance heals, from the left (4,13)
    warp(C.MAP_TEAM_ROCKET_BASE_B2F, 3, 13)
    local before = bad()
    emu:setKeys(KEY.RIGHT); wait(40); emu:setKeys(0)
    scene(2); shot("jp6_b2f_heal_left"); scene(3)
    dismiss()
    expect(var(C.VAR_JOHTO_A6_B2F_SCENE) == 1, "Lance healed (left trigger)")
    -- and from below (5,14)
    setvar(C.VAR_JOHTO_A6_B2F_SCENE, 0)
    clearflag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_LANCE)
    warp(C.MAP_TEAM_ROCKET_BASE_B2F, 5, 15)
    emu:setKeys(KEY.UP); wait(40); emu:setKeys(0)
    scene(4); dismiss()
    expect(var(C.VAR_JOHTO_A6_B2F_SCENE) == 1, "Lance healed (lower trigger)")
    expect(bad() == before, "heal scenes: no bad step")
    -- the executive, from each side of the open door; the first is saved as a retry by losing nothing
    setflag(C.FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN)
    warp(C.MAP_TEAM_ROCKET_BASE_B2F, 15, 13)
    walk(KEY.UP, 1)
    before = bad()
    emu:setKeys(KEY.UP); wait(40); emu:setKeys(0)
    local b = 0
    for k = 1, 14 do
        b = b + ja6Mash(12)
        shot("jp6_b2f_boss_right" .. k)
    end
    b = b + scene(2); dismiss(200)
    expect(b == 1 and var(C.VAR_JOHTO_A6_B2F_SCENE) == 2, "right-hand trigger: one battle (" .. b .. ")")
    local x, y = pos()
    expect(x == 15 and y == 11, "the player followed Lance up (" .. where() .. ")")
    shot("jp6_b2f_boss_right_end")
    expect(bad() == before, "right-hand trigger: no bad step")
    setvar(C.VAR_JOHTO_A6_B2F_SCENE, 1)
    warp(C.MAP_TEAM_ROCKET_BASE_B2F, 14, 13)
    walk(KEY.UP, 1)
    before = bad()
    emu:setKeys(KEY.UP); wait(40); emu:setKeys(0)
    b = 0
    for k = 1, 14 do
        b = b + ja6Mash(12)
        shot("jp6_b2f_boss_left" .. k)
    end
    b = b + scene(2); dismiss(200)
    expect(b == 1 and var(C.VAR_JOHTO_A6_B2F_SCENE) == 2, "left-hand trigger: one battle (" .. b .. ")")
    x, y = pos()
    expect(x == 14 and y == 11, "the player followed Lance up (" .. where() .. ")")
    expect(bad() == before, "left-hand trigger: no bad step")
    -- the Electrodes, 7 then 5 then 9, each from (8,y) facing it
    before = bad()
    for i, ey in ipairs({7, 5, 9}) do
        warp(C.MAP_TEAM_ROCKET_BASE_B2F, 8, ey)
        face(KEY.LEFT)
        hold(KEY.A, 4); wait(60)
        local bb = ja6Mash(30)
        expect(bb == 1, "electrode at y " .. ey .. " fought (" .. bb .. ")")
        if i < 3 then dismiss() end
    end
    for k = 1, 10 do ja6Mash(6); shot("jp6_b2f_electrodes_end" .. k) end
    scene(6); dismiss(200)
    shot("jp6_b2f_cleared")
    x, y = pos()
    expect(x == 14 and y == 11, "the player was walked back to the door (" .. where() .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED) and flag(C.FLAG_DITTO_RECEIVED_HM09), "cleared, HM09")
    expect(bad() == before, "Electrodes: no bad step")
end)
