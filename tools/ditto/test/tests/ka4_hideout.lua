-- Rocket Hideout: the B1F barrier opens when its grunt is beaten; the B4F barrier when both
-- door grunts are; a grunt drops the LIFT KEY, which works the elevator; GIOVANNI battles,
-- leaves the SILPH SCOPE and clears the hideout.
local function solid(x, y) return (keTile(x, y) >> 10) & 3 ~= 0 end

test(function()
    newgame()
    keBeatKantoTrainers()
    for _, n in ipairs({12, 16, 17, 18}) do clearflag(ka4Flag("TRAINER_KANTO_TEAM_ROCKET_GRUNT_" .. n)) end
    clearflag(ka4Flag("TRAINER_KANTO_BOSS_GIOVANNI"))
    repel()

    -- B1F barrier
    clearparty(); ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    warp(C.MAP_ROCKET_HIDEOUT_B1F, 22, 27)
    expect(ka4Metatile(20, 19) == 0x2CE and solid(20, 20), "B1F: the barrier is up (" .. tostring(ka4Metatile(20, 19)) .. ")")
    face(KEY.LEFT)
    interact()
    expect(ka4Fight(), "B1F: beat the grunt by the barrier (" .. where() .. ")")
    wait(60)
    expect(ka4Metatile(20, 19) == 0x282 and not solid(20, 20), "B1F: the barrier is down")
    expect(go(20, 17), "B1F: walked through where the barrier was (" .. where() .. ")")
    warp(C.MAP_ROCKET_HIDEOUT_B1F, 20, 17)
    expect(not solid(20, 20), "B1F: the barrier stays down")

    -- B4F: the elevator needs the LIFT KEY
    warp(C.MAP_ROCKET_HIDEOUT_ELEVATOR, 1, 4)
    expect(go(0, 3), "walked to the elevator panel (" .. where() .. ")")
    face(KEY.UP)
    interact()
    shot("ka4_hideout_lift_no_key")
    expect(not menuopen() and dismiss() > 0, "the elevator needs a key")

    -- B4F: door grunts and barrier
    -- (the door grunts' room is reached by the elevator in FireRed; this warps there)
    warp(C.MAP_ROCKET_HIDEOUT_B4F, 16, 21)
    expect(ka4Metatile(17, 12) == 0x2CE and solid(17, 13), "B4F: the barrier is up")
    expect(talkto(16, 14), "B4F: reached the first door grunt (" .. where() .. ")")
    expect(ka4Fight(), "B4F: beat the first door grunt")
    wait(30)
    expect(solid(17, 13), "B4F: one grunt is not enough")
    expect(talkto(19, 14), "B4F: reached the second door grunt (" .. where() .. ")")
    expect(ka4Fight(), "B4F: beat the second door grunt")
    wait(60)
    expect(not solid(17, 13), "B4F: the barrier is down")

    -- the LIFT KEY
    clearparty(); ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    warp(C.MAP_ROCKET_HIDEOUT_B4F, 5, 4)
    expect(talkto(4, 2), "B4F: reached the grunt with the key (" .. where() .. ")")
    expect(ka4Fight(), "B4F: beat him")
    wait(60)
    expect(keObjectAt(3, 2) ~= nil, "B4F: the LIFT KEY dropped")
    expect(talkto(3, 2), "B4F: reached the LIFT KEY (" .. where() .. ")")
    advance()
    expect(ka4Count(C.ITEM_LIFT_KEY) == 1 and flag(C.FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT), "got the LIFT KEY")

    -- the elevator from B4F to B1F
    warp(C.MAP_ROCKET_HIDEOUT_B4F, 20, 24)
    pushwarp(KEY.UP)
    expect(at(C.MAP_ROCKET_HIDEOUT_ELEVATOR), "entered the elevator from B4F (" .. where() .. ")")
    expect(go(0, 3), "walked to the panel (" .. where() .. ")")
    face(KEY.UP)
    interact()
    expect(untilmenu(), "the floor menu opens")
    shot("ka4_hideout_lift_menu")
    press(KEY.UP, 2, 8) -- from B4F (the cursor starts on the current floor) up to B1F
    hold(KEY.A, 4)
    for _ = 1, 300 do if hascontrol() then break end wait(1) end
    expect(go(2, 5), "walked back to the doors (" .. where() .. ")")
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_ROCKET_HIDEOUT_B1F), "the elevator took the player to B1F (" .. where() .. ")")

    -- GIOVANNI
    clearparty(); ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    warp(C.MAP_ROCKET_HIDEOUT_B4F, 18, 10)
    expect(talkto(19, 4), "reached GIOVANNI (" .. where() .. ")")
    shot("ka4_hideout_giovanni")
    expect(ka4Fight(), "beat GIOVANNI (" .. where() .. ")")
    wait(120)
    expect(flag(C.FLAG_KANTO_STORY_HIDEOUT_CLEARED), "the hideout is cleared")
    expect(flag(C.FLAG_KANTO_HIDE_CELADON_ROCKETS), "Celadon's Rockets are gone")
    expect(flag(C.FLAG_KANTO_HIDE_HIDEOUT_GIOVANNI), "GIOVANNI is gone for good")
    expect(talkto(20, 5), "reached the SILPH SCOPE (" .. where() .. ")")
    shot("ka4_hideout_silph_scope")
    advance()
    expect(ka4Count(C.ITEM_SILPH_SCOPE) == 1, "got the SILPH SCOPE")
end)
