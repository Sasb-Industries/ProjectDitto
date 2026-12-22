-- Trainer Tower floors: one trainer with a line, no idle crowd.
test(function()
    newgame()
    for _, m in ipairs({C.MAP_TRAINER_TOWER_2F, C.MAP_TRAINER_TOWER_5F}) do
        warp(m, 12, 13); wait(60)
        expect(keObjectAt(15, 13) ~= nil, "the trainer stands")
        expect(keObjectAt(10, 10) == nil and keObjectAt(11, 10) == nil and keObjectAt(9, 7) == nil, "no one else")
        expect(talkto(15, 13), "talked"); wait(120)
        shot("klft_tower"); expect(keMessage():find("challenges") ~= nil, keMessage()); advance(20)
    end
end)
