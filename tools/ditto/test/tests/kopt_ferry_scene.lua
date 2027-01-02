-- The SEAGALLOP at sea (src/ditto_seagallop.c): the boat is shown sailing, each way, by day and by
-- night, and the field comes back clean at the other end.
local function sail(n, name)
    face(KEY.DOWN)
    hold(KEY.A, 4)
    wait(240)
    for _ = 1, n do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4)
    wait(100)          -- "All aboard SEAGALLOP ..."
    shot("kopt_ferry_" .. name .. "_aboard")
    hold(KEY.A, 4)
    wait(150)          -- "... HI-SPEED 7!"
    hold(KEY.A, 4)
    wait(20)
    for i = 1, 10 do
        shot(string.format("kopt_ferry_%s_sea%02d", name, i))
        wait(22)
    end
    local t = 0
    while not hascontrol() do
        wait(10); t = t + 10
        if t > 1200 then error("never arrived; " .. where()) end
    end
    wait(60)
    shot("kopt_ferry_" .. name .. "_arrived")
end

test(function()
    ksstStart(7)
    setvar(C.VAR_KANTO_SEVII, 5)
    giveitem(C.ITEM_TRI_PASS)
    kclkSet(3, 13)

    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    sail(0, "west")    -- to VERMILION
    expect(at(C.MAP_VERMILION_CITY, 23, 32), "sailed to Vermilion (" .. where() .. ")")
    expect(step(KEY.UP), "the player walks at Vermilion")
    step(KEY.DOWN)     -- the ticket check offers the Seagallop again
    wait(200)
    dismiss()
    wait(60)
    expect(hascontrol(), "control after declining")

    kclkSet(3, 22)
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    sail(1, "night_east") -- to TWO ISLAND
    expect(at(C.MAP_TWO_ISLAND_HARBOR, 8, 5), "sailed to Two Island (" .. where() .. ")")
    expect(step(KEY.UP), "the player walks at Two Island")
    step(KEY.DOWN)
    wait(30)
    shot("kopt_ferry_twoisland_night")
    kclkRelease()
end)
