-- Rocket base B3F: LANCE is beside whichever stairs the player comes down, the rival shoves past and
-- leaves, and the executive (from either side of the door) jumps back and goes out by the stairs.
-- No scripted step into a wall or anybody.
local function mash(n) local b = 0; for _ = 1, n do b = b + ja6Mash(10) end; return b end
test(function()
    newgame()
    kjtBeatAll()
    ja6Army()
    setvar(C.VAR_JOHTO_A6_B2F_SCENE, 3)
    for i, s in ipairs({{27, 14}, {27, 2}, {3, 2}, {3, 6}}) do
        warp(C.MAP_TEAM_ROCKET_BASE_B2F, 3, 14)
        setvar(C.VAR_JOHTO_A6_B3F_SCENE, 0)
        clearflag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B3F_LANCE_PASSWORDS)
        local before = jp6Bad()
        warp(C.MAP_TEAM_ROCKET_BASE_B3F, s[1], s[2])
        wait(120); shot("jp6_b3f_lance" .. i)
        mash(8); dismiss(100)
        expect(var(C.VAR_JOHTO_A6_B3F_SCENE) == 1, "stairs " .. s[1] .. "," .. s[2] .. ": LANCE's scene ran")
        expect(jp6Bad() == before, "stairs " .. s[1] .. "," .. s[2] .. ": no bad step")
    end
    -- the rival, walked into from the east
    local before = jp6Bad()
    warp(C.MAP_TEAM_ROCKET_BASE_B3F, 9, 10)
    emu:setKeys(KEY.LEFT); wait(40); emu:setKeys(0)
    for k = 1, 12 do ja6Mash(6); shot("jp6_b3f_rival" .. k) end
    mash(4); dismiss(100)
    expect(var(C.VAR_JOHTO_A6_B3F_SCENE) == 2, "the rival scene ran")
    expect(jp6Bad() == before, "rival: no bad step")
    -- the executive, from both tiles of the door
    setflag(C.FLAG_JOHTO_A6_OFFICE_DOOR_OPEN)
    for i, x in ipairs({10, 11}) do
        setvar(C.VAR_JOHTO_A6_B3F_SCENE, 2)
        clearflag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B3F_EXECUTIVE)
        warp(C.MAP_TEAM_ROCKET_BASE_B3F, x, 10)
        before = jp6Bad()
        emu:setKeys(KEY.UP); wait(60); emu:setKeys(0)
        local b = 0
        for k = 1, 16 do b = b + ja6Mash(8); shot("jp6_b3f_boss" .. i .. "_" .. k) end
        b = b + mash(6); dismiss(100)
        expect(var(C.VAR_JOHTO_A6_B3F_SCENE) == 3, "door tile " .. x .. ": the executive retreated")
        expect(jp6Bad() == before, "door tile " .. x .. ": no bad step")
    end
end)
