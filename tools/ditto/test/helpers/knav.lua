-- Helpers for the Navel Rock tests (tests/knav_*.lua). Names start with "knav". They lean on ja9.lua,
-- kanto.lua and kanto_events.lua.

-- A new game past INDIGO, with a lead that wins fights and can use Strength and Rock Climb.
function knavReady(weak)
    if weak then
        newgame(); setflag(C.FLAG_SYS_POKEMON_GET); givemon(C.SPECIES_MAGIKARP, 5, C.MOVE_SPLASH)
        ktrSetBattleStyle(); kjtBeatAll(); repel(); kclkSet(1, 12)
    else
        ja9Ready()
    end
    for _, f in ipairs({C.FLAG_BADGE_KANTO_1_GET, C.FLAG_BADGE_KANTO_2_GET, C.FLAG_BADGE_KANTO_3_GET,
            C.FLAG_BADGE_KANTO_4_GET, C.FLAG_BADGE_KANTO_5_GET, C.FLAG_BADGE_KANTO_6_GET, C.FLAG_BADGE_KANTO_7_GET,
            C.FLAG_BADGE_KANTO_8_GET, C.FLAG_BADGE_JOHTO_8_GET, C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET,
            C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET}) do setflag(f) end
    setvar(C.VAR_KANTO_SEVII, 9)
    setvar(C.VAR_KANTO_STORY_VERMILION_SCENE, 3)
end

-- The three things the ferry asks for.
function knavOpen()
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)
    setflag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE)
    setflag(C.FLAG_DITTO_HEARD_NAVEL_RUMOUR)
end

-- The number of entries of the menu on screen (struct Menu: maxCursorPos is its fifth byte).
function knavMenuSize() return emu:read8(sym("sStartMenuWindowId") + 8) + 1 end

-- Talks to a sailor (already faced) and waits for the destination menu.
function knavAsk()
    hold(KEY.A, 4); wait(240)
end

function knavPick(n)
    for _ = 1, n do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(60)
end

-- Presses A through text until the player has control (a voyage included).
function knavSettle()
    wait(60)
    for _ = 1, 60 do
        if hascontrol() then wait(60); if hascontrol() then return end end
        hold(KEY.B, 4); wait(40)
    end
    error("no control; " .. where())
end

-- Walks to the warp at (x, y) and on through it to `dest`.
function knavThrough(x, y, dest, label)
    local m0 = map()
    go(x, y, {replans = 60})
    for _ = 1, 200 do if map() ~= m0 then break end wait(1) end
    wait(90)
    if map() == m0 then
        for _, k in ipairs({KEY.DOWN, KEY.UP, KEY.LEFT, KEY.RIGHT}) do
            if pushwarp(k, 40) then break end
        end
    end
    expect(map() == dest, (label or "warp") .. " reached (" .. where() .. ")")
    knavSettle()
end

-- Answers YES to a field-move prompt in front of the player and waits it out.
function knavUseMove()
    interact(); wait(170)
    press(KEY.A, 1, 10)
    for _ = 1, 30 do hold(KEY.B, 4); wait(16); if hascontrol() then break end end
    wait(30)
end

-- Walks up to the trigger below a beast and on into its battle. Returns when the menu is up.
function knavScene(species, name)
    local m0 = map()
    for _ = 1, 8 do
        step(KEY.UP)
        if not hascontrol() then break end
    end
    expect(not hascontrol(), name .. "'s scene started (" .. where() .. ")")
    wait(120); shot("knav_" .. name .. "_scene1")
    wait(90); shot("knav_" .. name .. "_scene2")
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == species and lvl == 75, name .. " Lv 75 (" .. tostring(sp) .. " " .. tostring(lvl) .. ")")
    shot("knav_" .. name .. "_battle")
end
