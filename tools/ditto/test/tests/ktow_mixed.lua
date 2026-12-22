-- Trainer Tower: a whole MIXED climb with real inputs: music, no exp, prize, time.
MAX_FRAMES = 60 * 60 * 180

test(function()
    ktowFullClimb(3, "mixed", C.ITEM_KINGS_ROCK, C.FLAG_DITTO_TOWER_PRIZE_MIXED)
end)
