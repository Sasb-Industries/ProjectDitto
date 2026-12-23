-- Without Kanto's seventh badge the falls cannot be climbed, and say why.
test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF, C.MOVE_WATERFALL) -- above the wild levels, so Repel holds
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM07) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE05_GET)
    kantobadges(6)
    repel()
    warp(C.MAP_TOHJO_FALLS, 22, 14)
    expect(surfon(KEY.LEFT) and goany(20, 10), "surfed to the foot of the east falls (" .. where() .. ")")
    -- Surfing into the falls carries the player straight back down (Emerald's waterfall
    -- tiles are southward currents).
    walk(KEY.UP, 3); wait(60)
    expect(at(C.MAP_TOHJO_FALLS, 20, 10), "the falls cannot be surfed up (" .. where() .. ")")
    face(KEY.UP)
    interact()
    shot("kjlink_waterfall_no_badge")
    expect(dismiss() > 0, "pressing A at the falls shows a message")
    wait(30)
    expect(at(C.MAP_TOHJO_FALLS, 20, 10) and hascontrol(), "and the player stays below (" .. where() .. ")")
end)
