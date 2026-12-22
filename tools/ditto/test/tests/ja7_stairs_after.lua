-- After the Radio Tower's boss scene the Director walks out down the right-hand stairs. He has no hide
-- flag, so he must not be left standing on them: they are the only way out of that half of 5F.
test(function()
    ja7Takeover()
    setvar(C.VAR_JOHTO_A7_TOWER_SCENE, 1)
    warp(C.MAP_RADIO_TOWER_5F, 16, 4)
    step(KEY.DOWN); wait(60)
    for _ = 1, 28 do ja6Mash(10) end
    ja7Mash(30)
    expect(flag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED), "the scene played")
    expect(go(12, 1, {replans = 30}), "to the stairs (" .. where() .. ")")
    step(KEY.UP); wait(150)
    expect(map() == C.MAP_RADIO_TOWER_4F, "and down them (" .. where() .. ")")
end)
