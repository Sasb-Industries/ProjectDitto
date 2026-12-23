-- The three pale stones reached on foot from each map's entrances, then used.
-- Screenshots: kmoon_walk_*.png.
local function reach(tag, m, ex, ey, x, y, dir, tree)
    warp(m, ex, ey)
    if tree then
        expect(go(8, 26), tag .. ": to the CUT tree; " .. where())
        face(KEY.UP); expect(keCut(), tag .. ": the tree is cut")
    end
    for _ = 1, 4 do if go(x, y, {replans = 80}) then break end wait(60) end
    expect(go(x, y), tag .. ": walked from " .. ex .. "," .. ey .. " to the stone; " .. where())
    face(dir); shot("kmoon_walk_" .. tag); kmewTalk()
    expect(not hascontrol(), tag .. ": the stone answers")
    shot("kmoon_walk_" .. tag .. "_text"); dismiss()
end

test(function()
    kmewReady(true, 23)
    for _, t in ipairs({C.TRAINER_KANTO_BUG_CATCHER_KENT, C.TRAINER_KANTO_BUG_CATCHER_ROBBY, C.TRAINER_KANTO_HIKER_MARCOS,
            C.TRAINER_KANTO_LASS_IRIS, C.TRAINER_KANTO_LASS_MIRIAM, C.TRAINER_KANTO_SUPER_NERD_JOVAN,
            C.TRAINER_KANTO_YOUNGSTER_JOSH, C.TRAINER_JAMES_1, C.TRAINER_LYLE, C.TRAINER_JOHTO_BUG_CATCHER_WAYNE}) do
        setflag(ktrFlag(t))
    end
    setflag(C.FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT); setflag(C.FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE)
    givemon(C.SPECIES_RHYDON, 100, C.MOVE_CUT)
    setflag(C.FLAG_BADGE01_GET); giveitem(C.ITEM_HM01)
    setflag(C.FLAG_JOHTO_A2_HERDED_FARFETCHD)      -- the path from AZALEA is shut until then
    setflag(C.FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD)
    setvar(C.VAR_PETALBURG_WOODS_STATE, 1)          -- the TEAM AQUA scene is done
    reach("mtmoon", C.MAP_MT_MOON_1F, 18, 37, 45, 3, KEY.UP)
    reach("ilex_north", C.MAP_ILEX_FOREST, 1, 5, 2, 18, KEY.RIGHT)
    reach("ilex_south", C.MAP_ILEX_FOREST, 3, 42, 2, 18, KEY.RIGHT, true)
    reach("petalburg_south", C.MAP_PETALBURG_WOODS, 16, 38, 5, 15, KEY.LEFT)
    reach("petalburg_north", C.MAP_PETALBURG_WOODS, 14, 5, 5, 15, KEY.LEFT)
    reach("petalburg_east", C.MAP_PETALBURG_WOODS, 36, 38, 5, 15, KEY.LEFT)
end)
