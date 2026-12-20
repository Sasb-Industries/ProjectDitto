-- Area 7, Cinnabar Gym's quiz machines: a right answer opens that room's door, a wrong one calls
-- out the trainer (beat him and the door opens too); a second wrong answer is only "Bad call!".
-- Quiz 1 (YES is right) and quiz 2 (NO is right; answering YES is wrong).
local function metatile(x, y) return (keTile(x, y) or 0) & 0x3FF end

test(function()
    ka7Start(6)
    ka5FastText()
    keBeatKantoTrainers()
    clearflag(ktrFlag(ktrId("TRAINER_KANTO_SUPER_NERD_AVERY")))

    -- quiz 1, the right answer
    warp(C.MAP_CINNABAR_ISLAND_GYM, 22, 11)
    local before = metatile(26, 9)
    expect(before ~= 0x2CF, "door 1 is closed before (tile " .. before .. ")")
    step(KEY.UP)
    interact()
    shot("ka7_gym_quiz1_rules")
    ka5PagesThenAnswer(5, true)
    shot("ka7_gym_quiz1_correct")
    ka5Advance(20)
    expect(flag(C.FLAG_KANTO_STORY_CINNABAR_QUIZ_1), "the right answer sets the door flag")
    expect(metatile(26, 9) == 0x2CF, "and opens door 1 (tile " .. metatile(26, 9) .. ")")
    local _, coll = tile(27, 10)
    expect(coll == 0, "the way through is walkable")
    shot("ka7_gym_quiz1_open")

    -- quiz 2: YES is wrong, so Avery steps up to battle
    warp(C.MAP_CINNABAR_ISLAND_GYM, 16, 3)
    step(KEY.UP)
    interact()
    ka5PagesThenAnswer(5, true)
    wait(100)
    shot("ka7_gym_quiz2_wrong")
    expect(ka5Fight(1500), "Avery's battle started and was won")
    wait(60)
    ka5Advance(20)
    expect(flag(C.FLAG_KANTO_STORY_CINNABAR_QUIZ_2), "beating him opens door 2")
    expect(metatile(17, 9) == 0x2CF, "door 2 is open (tile " .. metatile(17, 9) .. ")")
    shot("ka7_gym_quiz2_open")

    -- a second wrong answer is just "Bad call!": Avery has been beaten
    local x, y = pos()
    warp(C.MAP_CINNABAR_ISLAND_GYM, 15, 3)
    step(KEY.UP)
    interact()
    ka5PagesThenAnswer(5, true)
    wait(120)
    ka5Advance(20)
    expect(not ktrInBattle() and hascontrol(), "no second battle")
end)
