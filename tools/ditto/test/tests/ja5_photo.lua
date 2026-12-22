-- Cianwood Photo Studio: NO puts nothing on screen; YES shows the framed picture, A puts it away and
-- the player has control again.
test(function()
    ja5Ready()
    warp(C.MAP_CIANWOOD_PHOTO_STUDIO, 4, 5); wait(30)
    local gid = keGfx("KANTO_FISHER")
    expect(keTalkToGfx(gid), "talked to the photographer")
    wait(30); shot("ja5_photo_ask")
    for _ = 1, 4 do hold(KEY.A, 4); wait(30) end
    hold(KEY.B, 4); wait(30)   -- NO
    wait(60)
    for _ = 1, 20 do if hascontrol() then break end; hold(KEY.B, 4); wait(30) end
    expect(hascontrol(), "control is back after refusing")

    expect(keTalkToGfx(gid), "talked to the photographer again")
    wait(30)
    local shown = false
    for _ = 1, 14 do   -- A through the question (YES is the default) and "Big smile now!"
        hold(KEY.A, 4); wait(40)
        if (emu:read32(SYM.gMain + 4) & ~1) == (sym("CB2_PhotoStudioMain") & ~1) then shown = true; break end
    end
    wait(200); shot("ja5_photo_picture")
    expect(shown, "the photo screen came up")
    expect(not hascontrol(), "the picture is on screen")
    hold(KEY.A, 4); wait(120)
    for _ = 1, 10 do if hascontrol() then break end; hold(KEY.A, 4); wait(40) end
    shot("ja5_photo_after")
    expect(hascontrol(), "control is back after the picture")
end)
