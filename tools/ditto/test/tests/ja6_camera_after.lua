-- The Rocket base's B1F cameras and traps once they are off: their coord events change nothing, and
-- the player must be able to step on and off them (it used to leave the player stuck for good).
test(function()
    jbStart()
    setflag(C.FLAG_JOHTO_A6_CAMERA_2)
    warp(C.MAP_TEAM_ROCKET_BASE_B1F, 5, 3); wait(40)
    expect(step(KEY.RIGHT), "onto the camera tile " .. where())
    expect(step(KEY.RIGHT) and step(KEY.LEFT) and step(KEY.LEFT), "and off it, both ways " .. where())
end)
