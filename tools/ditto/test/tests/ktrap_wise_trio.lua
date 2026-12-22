-- The Wise Trio's room: once the talkers are gone (CLEAR BELL) but before Koji is beaten, the coord
-- event on the east door does nothing, and used to leave the player stuck on the door for good.
test(function()
    ja4Ready()
    setflag(C.FLAG_JOHTO_STORY_GOT_CLEAR_BELL)
    for _, id in ipairs({"TRAINER_JOHTO_SAGE_GAKU", "TRAINER_JOHTO_SAGE_MASA", "TRAINER_JOHTO_SAGE_KOJI"}) do
        setflag(ktrFlag(kjtId(id)))
    end
    warp(C.MAP_WISE_TRIOS_ROOM, 7, 5); wait(30)
    step(KEY.UP)
    wait(60)
    local x, y = pos()
    expect(map() == C.MAP_WISE_TRIOS_ROOM and x == 7 and y == 4, "standing on the trigger (7,4) " .. where())
    shot("ktrap_wisetrio_1_on_trigger")
    expect(ktrapStartMenuWorks(), "START still works there")
    hold(KEY.RIGHT, 40); wait(120)
    expect(map() == C.MAP_ECRUTEAK_CITY and hascontrol(), "and the door leads out " .. where())
    shot("ktrap_wisetrio_2_out")
end)
