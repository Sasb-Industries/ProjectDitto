-- BILL after BLAINE: out of the gym door on foot, turned down outside, then accepted in the POKéMON
-- CENTER from each side he can be spoken to, both walking out to the boat (FireRed's walk). He hands over
-- HM07 and CELIO's news once, whatever happens.
local function hm() return kitmCount("tmhm", C.ITEM_HM07) end

-- A until the player has control again (or the map is `stop`), a screenshot every `every` frames.
local function watch(name, stop, limit)
    local i = 0
    while true do
        i = i + 1
        if i % 6 == 0 then hold(KEY.A, 4) else wait(6) end
        if i % 3 == 0 then shot(string.format("kopt_bill_%s_%03d", name, i // 3)) end
        if stop and map() == stop then break end
        if not stop and i % 20 == 0 and hascontrol() then break end
        if i > (limit or 900) then error(name .. ": never finished; " .. where()) end
    end
end

test(function()
    ksstStart(6)
    setflag(C.FLAG_KANTO_ITEM_POKEMON_MANSION_B1F_SECRET_KEY)
    kantobadges(7)
    expect(hm() == 0, "no HM07 before BILL")
    warp(C.MAP_CINNABAR_ISLAND_GYM, 25, 21)
    wait(30)
    for _ = 1, 6 do step(KEY.DOWN) end
    -- the scene: answer NO to the holiday (B answers NO)
    local n = 0
    while not (hm() == 1 and n % 4 == 0 and hascontrol()) do
        hold(KEY.B, 4); wait(30)
        n = n + 1
        if n % 2 == 0 then shot(string.format("kopt_bill_outside_%02d", n // 2)) end
        if n > 150 then error("scene never ended; " .. where()) end
    end
    wait(200)
    dismiss()
    expect(hascontrol(), "control back after saying NO")
    expect(hm() == 1, "HM07 given outside, once")
    expect(ksstSevii() == 1, "BILL waits in the CENTER (VAR_KANTO_SEVII 1)")
    shot("kopt_bill_declined")

    -- The three sides of him. FireRed's walks: from the north, the west and the east.
    local sides = {
        {name = "north", x = 11, y = 4, dir = KEY.DOWN},
        {name = "west",  x = 10, y = 5, dir = KEY.RIGHT},
        {name = "east",  x = 12, y = 5, dir = KEY.LEFT},
    }
    for k, s in ipairs(sides) do
        setvar(C.VAR_KANTO_SEVII, 1)
        clearflag(C.FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL)
        warp(C.MAP_CINNABAR_ISLAND_POKEMON_CENTER_1F, s.x, s.y)
        face(s.dir)
        hold(KEY.A, 4); wait(90)
        shot("kopt_bill_center_" .. s.name .. "_ask")
        if k == 1 then
            -- NO first: he stays, and nothing else changes
            hold(KEY.B, 4); wait(60); dismiss(); wait(30)
            expect(ksstSevii() == 1 and hm() == 1, "NO in the CENTER leaves him waiting")
            face(s.dir)
            hold(KEY.A, 4); wait(90)
        end
        watch(s.name, C.MAP_ONE_ISLAND_HARBOR)
        expect(map() == C.MAP_ONE_ISLAND_HARBOR, "sailed to ONE ISLAND from the " .. s.name .. " (" .. where() .. ")")
        expect(hm() == 1, "still one HM07")
    end
    wait(100)
    watch("island", nil, 1500)
    shot("kopt_bill_after_island")
    expect(ksstSevii() >= 3, "the ONE ISLAND arrival ran (var " .. ksstSevii() .. ")")
end)
