-- Ice Path B2F (Mahogany side): the ice slides, the four fallen boulders stop the slide,
-- and the ladder down to B3F can be reached from the B1F ladder.
local function slide(dir)
    local m0 = map()
    local x0, y0 = pos()
    emu:setKeys(dir)
    for _ = 1, 40 do
        wait(1)
        local x, y = pos()
        if x ~= x0 or y ~= y0 or map() ~= m0 then break end
    end
    emu:setKeys(0)
    local lx, ly, still = nil, nil, 0
    for _ = 1, 600 do
        wait(1)
        if map() ~= m0 then wait(120); return end
        local x, y = pos()
        if x == lx and y == ly then still = still + 1 else still = 0 end
        lx, ly = x, y
        if still > 24 then break end
    end
end

test(function()
    newgame()
    repel(); givemon(C.SPECIES_LAPRAS, 100) -- Johto's wild Pokemon are imported: a repel only works against a stronger lead
    local M = C.MAP_ICE_PATH_B2F_MAHOGANY_SIDE
    -- the rocks are the boulders that fell from B1F (ja8_ice_puzzle plays that); here they have fallen
    clearflag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_1A); clearflag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_2A)
    clearflag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_3A); clearflag(C.FLAG_JOHTO_HIDE_BOULDER_IN_ICE_PATH_4A)
    warp(M, 17, 2)
    shot("johto_ice_path_start")
    -- One long slide proves the ice: down from the entry ledge to the far wall.
    slide(KEY.DOWN); slide(KEY.LEFT); slide(KEY.LEFT)
    expect(at(M, 12, 3), "one push left slides the player across the ice until the fallen boulder at (11,3) stops it (" .. where() .. ")")
    shot("johto_ice_path_slid")

    -- Crystal's FULL HEAL ball at (8,9) (import_crystal_events.py) would stop the slide; take it first
    setflag(C.FLAG_JOHTO_ITEM_ICE_PATH_B2F_MAHOGANY_SIDE_FULL_HEAL)
    warp(M, 17, 2)
    local keys = {D = KEY.DOWN, L = KEY.LEFT, U = KEY.UP, R = KEY.RIGHT}
    for c in ("DLLDLURDDDR"):gmatch(".") do
        if not at(M) then break end
        slide(keys[c])
    end
    wait(180) -- the ladder's fade
    shot("johto_ice_path_b3f")
    expect(at(C.MAP_ICE_PATH_B3F), "the slide route D L L D L U R D D D R reaches the ladder to B3F (" .. where() .. ")")
end)
