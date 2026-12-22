-- Goldenrod's coin move tutor: not there before Indigo is beaten; after it, Wednesdays and Saturdays with a
-- COIN CASE, 4000 coins, once a day. Teaches Ice Beam to a Psyduck, then is gone.
local function tutor() return keObjectAt(12, 22) end
local function city() warp(C.MAP_GOLDENROD_CITY, 12, 23); wait(30) end

test(function()
    ja9Ready()
    cmd(7) -- clear the party: a Lv 5 PSYDUCK has room for a new move
    givemon(C.SPECIES_PSYDUCK, 5)
    giveitem(C.ITEM_COIN_CASE)
    kclkSet(3, 12) -- Wednesday
    city()
    expect(tutor() == nil, "no tutor before Indigo")
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    kclkSet(2, 12)
    city()
    expect(tutor() == nil, "no tutor on a Tuesday")
    kclkSet(6, 12) -- Saturday
    city()
    expect(tutor() ~= nil, "tutor on Saturday")
    kclkSet(3, 12)
    city()
    expect(tutor() ~= nil, "tutor on Wednesday")
    shot("jans_tutor_there")
    face(KEY.UP); interact()

    -- no coins: he says so
    wait(150); shot("jans_tutor_ask")
    hold(KEY.A, 4); wait(120) -- yes, teach
    shot("jans_tutor_cost")
    hold(KEY.A, 4); wait(150) -- yes, 4000
    shot("jans_tutor_nocoins")
    dismiss(40)
    expect(tutor() ~= nil and hascontrol(), "still there")

    ka4SetCoins(5000)
    face(KEY.UP); interact()
    wait(150); hold(KEY.A, 4); wait(120)
    hold(KEY.A, 4); wait(250)
    hold(KEY.A, 4); wait(250)
    hold(KEY.A, 4); wait(300)
    hold(KEY.A, 4); wait(90)
    shot("jans_tutor_menu")
    press(KEY.DOWN, 2, 12)
    hold(KEY.A, 4); wait(150) -- ICE BEAM
    shot("jans_tutor_party")
    hold(KEY.A, 4); wait(200) -- the first Pokemon
    for _ = 1, 3 do shot("jans_tutor_teach"); hold(KEY.A, 4); wait(150) end
    wait(300)
    shot("jans_tutor_after")
    for _ = 1, 10 do if hascontrol() then break end; hold(KEY.A, 4); wait(150) end
    expect(hascontrol(), "control back")
    expect(ka4Coins() == 1000, "4000 coins paid (" .. ka4Coins() .. ")")
    expect(kitmHasMove(0, C.MOVE_ICE_BEAM), "PSYDUCK knows ICE BEAM")
    expect(tutor() == nil and flag(C.FLAG_DITTO_COIN_TUTOR_TAUGHT_TODAY), "he went in")
    city()
    expect(tutor() == nil, "gone for the day")
end)
