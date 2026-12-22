-- Mt. Moon's MOONLIGHT tutor: three lessons in all, only to Pokemon that can learn it.
-- Screenshots: kmoon_tutor_*.png.
test(function()
    newgame(); repel()
    cmd(7)
    givemon(C.SPECIES_CLEFAIRY, 20, C.MOVE_POUND)
    givemon(C.SPECIES_PIKACHU, 20, C.MOVE_POUND)
    local function talk()
        warp(C.MAP_MT_MOON_1F, 18, 33); face(KEY.LEFT); interact()
    end
    talk(); wait(200); shot("kmoon_tutor_offer"); dismiss(40)
    expect(not flag(C.FLAG_DITTO_TUTOR_MOONLIGHT), "B declines, no lesson used")
    for lesson = 1, 3 do
        cmd(7)
        givemon(C.SPECIES_CLEFAIRY, 20, C.MOVE_POUND)
        talk()
        for i = 1, 16 do
            if hascontrol() then break end
            shot("kmoon_tutor_" .. lesson .. "_" .. string.format("%02d", i))
            hold(KEY.A, 4); wait(170)
        end
        dismiss(60)
        expect(kitmHasMove(0, C.MOVE_MOONLIGHT), "lesson " .. lesson .. ": CLEFAIRY knows MOONLIGHT")
    end
    expect(flag(C.FLAG_DITTO_TUTOR_MOONLIGHT) and flag(C.FLAG_DITTO_TUTOR2_MOONLIGHT), "three lessons counted")
    cmd(7); givemon(C.SPECIES_CLEFAIRY, 20, C.MOVE_POUND)
    talk(); wait(200); shot("kmoon_tutor_spent"); dismiss(40)
    expect(not kitmHasMove(0, C.MOVE_MOONLIGHT), "no fourth lesson")
end)
