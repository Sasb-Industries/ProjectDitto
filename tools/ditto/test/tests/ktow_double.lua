-- Trainer Tower: a whole DOUBLE climb with real inputs: music, no exp, prize, time.
MAX_FRAMES = 60 * 60 * 180

test(function()
    ktowFullClimb(1, "double", C.ITEM_DRAGON_SCALE, C.FLAG_DITTO_TOWER_PRIZE_DOUBLE)
end)
