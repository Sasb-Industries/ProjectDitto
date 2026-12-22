-- Trainer Tower: a whole SINGLE challenge with real inputs, the owner's prize, the time on the
-- board, and a second climb that gives no second prize.
MAX_FRAMES = 60 * 60 * 180

local function climb(shots)
    ktowUpFromLobby()
    for n = 1, 8 do
        expect(at(ktowFloor(n)), "floor " .. n .. " (" .. where() .. ")")
        if shots then shot("ktow_single_floor" .. n) end
        expect(ktowChallenge(10, 13), "floor " .. n .. " battles")
        if shots and n == 1 then
            wait(200); shot("ktow_single_battle")
        end
        expect(ktowFight(), "floor " .. n .. " won")
        expect(ktowSave().floors == n, "floors cleared " .. ktowSave().floors)
        ktowStairs()
    end
    expect(at(C.MAP_TRAINER_TOWER_ROOF), "the roof (" .. where() .. ")")
end

local function owner(label)
    go(9, 8)
    face(KEY.UP); interact()
    for i = 1, 30 do
        wait(150)
        if i == 1 or i == 8 or i == 11 then shot("ktow_single_owner_" .. label .. "_" .. i) end
        if hascontrol() then break end
        hold(KEY.A, 4)
    end
    expect(hascontrol(), "the owner is done")
end

test(function()
    ktowStart()
    local money = ktrMoney()
    ktowEnter(0)
    expect(ktowSave().active and ktowSave().mode == 0, "a SINGLE climb has begun")
    local t0 = ktowSave().timer
    wait(120)
    expect(ktowSave().timer > t0 + 60, "the clock runs")
    climb(true)
    owner("first")
    local s = ktowSave()
    expect(s.spoke, "spoke to the owner")
    expect(flag(C.FLAG_DITTO_TOWER_PRIZE_SINGLE), "the prize is marked given")
    expect(ja2Count(C.ITEM_UP_GRADE) == 1, "got the UP-GRADE (" .. ja2Count(C.ITEM_UP_GRADE) .. ")")
    expect(s.best[1] == s.timer and s.timer > 600, "the time is the record: " .. s.timer)
    local stopped = s.timer
    wait(200)
    expect(ktowSave().timer == stopped, "the clock has stopped")
    expect(ktrMoney() == money, "no money won")

    -- down the elevator and to the board
    warp(C.MAP_TRAINER_TOWER_LOBBY, 8, 11)
    face(KEY.UP); interact(); wait(60)
    shot("ktow_single_board")
    hold(KEY.A, 4); wait(60)
    expect(hascontrol(), "the board closes")

    -- out and in again: a second climb
    warp(C.MAP_SEVEN_ISLAND_TRAINER_TOWER, 58, 9)
    expect(not ktowSave().active, "outside, the climb is over")
    ktowEnter(0)
    climb(false)
    owner("second")
    expect(ja2Count(C.ITEM_UP_GRADE) == 1, "no second prize (" .. ja2Count(C.ITEM_UP_GRADE) .. ")")
end)
