-- The Johto pass, Wise Trio: the sage walks with the player as he turns them back (Crystal's follow)
-- and returns to his door; KOJI speaks as soon as he is beaten and steps out of the way, and with
-- the player east of him he only steps down.
local function pushed(from, x, y)
    warp(C.MAP_WISE_TRIOS_ROOM, x, y); wait(30)
    step(from)
    wait(30); shot("jp4_trio_push_" .. x .. y)
    for _ = 1, 30 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(40)
    end
    wait(40)
    local px, py = pos()
    expect(px == 5 and py == 4, "turned back to (5,4) from " .. x .. "," .. y .. " (" .. where() .. ")")
    expect(ja4Here(7, 5) and not ja4Here(6, 4), "the sage is back at his door")
    shot("jp4_trio_after_" .. x .. y)
end

test(function()
    ja4Ready()
    pushed(KEY.DOWN, 7, 3)
    pushed(KEY.RIGHT, 6, 4)

    -- with the CLEAR BELL: KOJI sees the player at (5,4), speaks at once and moves aside
    setflag(C.FLAG_JOHTO_STORY_GOT_CLEAR_BELL)
    local koji = ktrFlag(kjtId("TRAINER_JOHTO_SAGE_KOJI"))
    for _, id in ipairs({"TRAINER_JOHTO_SAGE_GAKU", "TRAINER_JOHTO_SAGE_MASA"}) do setflag(ktrFlag(kjtId(id))) end
    clearflag(koji)
    warp(C.MAP_WISE_TRIOS_ROOM, 5, 3); wait(30)
    step(KEY.DOWN)
    expect(ka2ToBattle(200) and ktrWinBattle(900), "KOJI fought")
    local seen = ""
    for i = 1, 60 do
        if hascontrol() and i > 10 then break end
        local m = ja4Msg()
        if m ~= "" and not seen:find(m, 1, true) then seen = seen .. " | " .. m; shot("jp4_trio_koji_" .. i) end
        hold(KEY.A, 4); wait(50)
    end
    wait(60); shot("jp4_trio_koji_moved")
    expect(flag(C.FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE), "passage allowed straight after the battle (" .. seen .. ")")
    expect(ja4Here(7, 5) and not ja4Here(6, 4), "KOJI stepped aside to (7,5)")

    -- an older save: beaten but not yet heard, talked to from the east: he steps down only
    clearflag(C.FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE)
    warp(C.MAP_ECRUTEAK_CITY, 20, 21)
    warp(C.MAP_WISE_TRIOS_ROOM, 7, 4); wait(30)
    face(KEY.LEFT); interact()
    for _ = 1, 30 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(50)
    end
    wait(60); shot("jp4_trio_koji_east")
    expect(flag(C.FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE) and ja4Here(6, 5), "KOJI stepped down, not into the player")
end)
