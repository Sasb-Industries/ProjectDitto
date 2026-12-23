-- The whole road with real inputs: harbor, exterior, 1F, B1F, the Fork (Strength boulders to the summit,
-- ROCK CLIMB to the Base), the path floors, both scenes, and back.
local function up(to) return C["MAP_NAVEL_ROCK_SUMMIT_PATH_" .. to] end

local function boulders(y) local o = keObjectAt(8, y); return o ~= nil end

test(function()
    knavReady(); knavOpen()
    givemon(C.SPECIES_MACHAMP, 90, C.MOVE_STRENGTH, C.MOVE_ROCK_CLIMB)
    giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM10)
    warp(C.MAP_KANTO_NAVEL_ROCK_HARBOR, 8, 5)
    knavThrough(8, 2, C.MAP_KANTO_NAVEL_ROCK_EXTERIOR, "exterior")
    shot("knav_exterior")
    knavThrough(9, 8, C.MAP_NAVEL_ROCK_1F, "1F")
    knavThrough(8, 4, C.MAP_KANTO_NAVEL_ROCK_B1F, "B1F")
    knavThrough(11, 5, C.MAP_KANTO_NAVEL_ROCK_FORK, "Fork")

    -- To the summit: the boulders stop the way west.
    expect(go(9, 2, {replans = 80}), "at the boulders (" .. where() .. ")")
    shot("knav_fork_boulders")
    face(KEY.LEFT); interact()
    shot("knav_strength_prompt")
    hold(KEY.A, 4); wait(60)
    for _ = 1, 12 do if hascontrol() then break end hold(KEY.A, 4); wait(90) end
    expect(flag(C.FLAG_SYS_USE_STRENGTH), "Strength used")
    for _ = 1, 30 do
        if select(1, pos()) <= 7 then break end
        hold(KEY.LEFT, 24); wait(40)
    end
    expect(select(1, pos()) <= 7, "pushed through (" .. where() .. ")")
    shot("knav_fork_boulders_pushed")
    knavThrough(3, 1, C.MAP_NAVEL_ROCK_SUMMIT_PATH_2F, "summit path")
    knavThrough(2, 2, C.MAP_NAVEL_ROCK_SUMMIT_PATH_3F, "3F")
    knavThrough(4, 4, C.MAP_NAVEL_ROCK_SUMMIT_PATH_4F, "4F")
    knavThrough(2, 2, C.MAP_NAVEL_ROCK_SUMMIT_PATH_5F, "5F")
    knavThrough(4, 4, C.MAP_NAVEL_ROCK_SUMMIT, "summit")
    wait(60); shot("knav_summit_arrive")
    expect(go(9, 16), "to the stairs (" .. where() .. ")")
    knavScene(C.SPECIES_RAIKOU, "walk_raikou")
    expect(ja9Run(), "ran"); expect(ja9BackToField(), "back")
    wait(90); shot("knav_summit_after")

    -- Back down: the boulders are where they began.
    knavThrough(10, 18, C.MAP_NAVEL_ROCK_SUMMIT_PATH_5F, "down 5F")
    knavThrough(2, 2, C.MAP_NAVEL_ROCK_SUMMIT_PATH_4F, "4F")
    knavThrough(4, 4, C.MAP_NAVEL_ROCK_SUMMIT_PATH_3F, "3F")
    knavThrough(2, 2, C.MAP_NAVEL_ROCK_SUMMIT_PATH_2F, "2F")
    knavThrough(4, 4, C.MAP_KANTO_NAVEL_ROCK_FORK, "Fork")
    expect(boulders(1) and boulders(2) and boulders(3), "boulders reset on re-entry")
    expect(go(7, 2), "at the boulders from the west")
    setflag(C.FLAG_SYS_USE_STRENGTH)
    face(KEY.RIGHT)
    for _ = 1, 30 do
        if select(1, pos()) >= 9 then break end
        hold(KEY.RIGHT, 24); wait(40)
    end
    clearflag(C.FLAG_SYS_USE_STRENGTH) -- or go() would shove the boulder along
    expect(go(15, 2), "back past the stairs (" .. where() .. ")")

    -- To the Base: climb the ridge.
    expect(go(19, 2), "at the ridge (" .. where() .. ")")
    face(KEY.RIGHT); shot("knav_fork_ridge")
    knavUseMove()
    expect(at(C.MAP_KANTO_NAVEL_ROCK_FORK, 22, 2), "climbed over (" .. where() .. ")")
    shot("knav_fork_climbed")
    knavThrough(26, 1, C.MAP_NAVEL_ROCK_BASE_PATH_B1F, "base path")
    local floors = {C.MAP_NAVEL_ROCK_BASE_PATH_B2F, C.MAP_NAVEL_ROCK_BASE_PATH_B3F, C.MAP_NAVEL_ROCK_BASE_PATH_B4F,
        C.MAP_NAVEL_ROCK_BASE_PATH_B5F, C.MAP_NAVEL_ROCK_BASE_PATH_B6F, C.MAP_NAVEL_ROCK_BASE_PATH_B7F,
        C.MAP_NAVEL_ROCK_BASE_PATH_B8F, C.MAP_NAVEL_ROCK_BASE_PATH_B9F, C.MAP_NAVEL_ROCK_BASE_PATH_B10F,
        C.MAP_NAVEL_ROCK_BASE_PATH_B11F, C.MAP_NAVEL_ROCK_BASE}
    for i, m in ipairs(floors) do
        if i % 2 == 1 then knavThrough(4, 4, m, "base floor " .. i) else knavThrough(2, 2, m, "base floor " .. i) end
    end
    wait(60); shot("knav_base_arrive")
    expect(go(10, 19), "to the stairs (" .. where() .. ")")
    knavScene(C.SPECIES_ENTEI, "walk_entei")
    expect(ja9Run(), "ran"); expect(ja9BackToField(), "back")
    wait(90); shot("knav_base_after")

    -- Back up to the Fork and over the ridge again, and out.
    knavThrough(13, 20, C.MAP_NAVEL_ROCK_BASE_PATH_B11F, "up")
    warp(C.MAP_KANTO_NAVEL_ROCK_FORK, 25, 2)
    expect(go(22, 2), "at the ridge")
    face(KEY.LEFT); interact()
    shot("knav_strength_prompt")
    hold(KEY.A, 4); wait(60)
    for _ = 1, 12 do if hascontrol() then break end hold(KEY.A, 4); wait(90) end
    expect(at(C.MAP_KANTO_NAVEL_ROCK_FORK, 19, 2), "climbed back (" .. where() .. ")")
    knavThrough(13, 95, C.MAP_KANTO_NAVEL_ROCK_B1F, "B1F")
    knavThrough(4, 2, C.MAP_NAVEL_ROCK_1F, "1F")
    knavThrough(8, 23, C.MAP_KANTO_NAVEL_ROCK_EXTERIOR, "exterior")
    knavThrough(9, 16, C.MAP_KANTO_NAVEL_ROCK_HARBOR, "harbor")
    face(KEY.DOWN)
    expect(go(8, 5), "at the sailor")
    face(KEY.DOWN); knavAsk(); knavPick(0); knavSettle()
    expect(at(C.MAP_VERMILION_CITY, 23, 32), "home (" .. where() .. ")")
end)
