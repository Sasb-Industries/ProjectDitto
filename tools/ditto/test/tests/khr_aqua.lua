-- Hoenn return: Aqua Hideout (Matt, the submarine leaves), the rival at Lilycove.
-- Set up: what the earlier steps set (the submarine theft at Slateport).
MAX_FRAMES = 60 * 60 * 30
test(function()
    khrStart()
    setvar(C.VAR_STARTER_MON, 0)
    setflag(C.FLAG_MET_TEAM_AQUA_HARBOR)
    warp(C.MAP_AQUA_HIDEOUT_B2F, 27, 16)
    khrTalk(23, 19, function() return flag(C.FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE) end)
    expect(flag(C.FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE), "Matt beaten, the submarine leaves")
    expect(flag(C.FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS), "Lilycove's Aqua leave")
    khrShot("matt")

    warp(C.MAP_LILYCOVE_CITY, 27, 9)
    khrShot("lilycove")
    face(KEY.UP)
    local b = 0
    if talkto(27, 7) then b = khrRun(4000, true) end
    expect(b == 1, "the rival battle happened (" .. b .. ")")
    khrShot("lilycove_done")
end)
