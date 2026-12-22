-- The small FireRed talkers: Pewter's NIDORAN house, Celadon's designer (before and after the
-- Kanto Pokedex), Viridian School, the sign lady and TRAINER TIPS, Cerulean's badge man and the
-- Saffron Trainer Fan Club.
local function say(m, x, y, fromx, fromy, word, tag)
    warp(m, fromx, fromy); wait(20)
    expect(talkto(x, y), tag .. ": reached")
    wait(100)
    local t = kextText()
    expect(t:find(word, 1, true) ~= nil, tag .. " says " .. word .. ": " .. t)
    shot("kext_talk_" .. tag)
    ja1Mash(nil, 60)
end

-- Talks from a tile right beside the NPC, facing it.
local function beside(m, fromx, fromy, dir, word, tag)
    warp(m, fromx, fromy); wait(30)
    if dir ~= KEY.DOWN then face(dir) end
    interact(); wait(60)
    local t = kextText()
    expect(not hascontrol() and t:find(word, 1, true) ~= nil, tag .. " says " .. word .. ": " .. t)
    shot("kext_talk_" .. tag)
    ja1Mash(nil, 60)
end

test(function()
    kextStart()
    local P = C.MAP_PEWTER_CITY_HOUSE1
    say(P, 5, 3, 5, 5, "sit", "nidoranboy")
    say(P, 6, 3, 6, 5, "Bowbow", "nidoran")
    local D = C.MAP_CELADON_CITY_CONDOMINIUMS_3F
    say(D, 3, 8, 3, 7, "designer", "designer")
    ka5SetCaught(150)
    say(D, 3, 8, 3, 7, "Excellent", "designerdone")
    local S = C.MAP_VIRIDIAN_CITY_SCHOOL
    say(S, 6, 2, 6, 3, "blackboard", "schoolwoman")
    say(S, 4, 5, 4, 6, "memorize", "schoollass")
    say(S, 4, 4, 3, 4, "notebook", "notebook")
    warp(S, 4, 2); wait(20); face(KEY.UP); interact(); wait(120)
    hold(KEY.A, 4); wait(120)
    shot("kext_talk_blackboard_menu")
    hold(KEY.A, 4); wait(120)
    expect(kextText():find("poison", 1, true) ~= nil or kextText():find("Poison", 1, true) ~= nil, "blackboard explains poison: " .. kextText())
    shot("kext_talk_blackboard_poison")
    dismiss()
    local T = C.MAP_PALLET_TOWN
    warp(T, 5, 15); wait(20); face(KEY.UP); interact(); wait(100)
    expect(kextText():find("START", 1, true) ~= nil, "trainer tips: " .. kextText())
    shot("kext_talk_tips")
    ja1Mash(nil, 20)
    warp(T, 3, 12); wait(30)
    expect(kextTalk(T, 1, 3, 10, 3, 12), "sign lady")
    wait(60)
    expect(kextText():find("Is that right", 1, true) ~= nil, "sign lady: " .. kextText())
    shot("kext_talk_signlady")
    ja1Mash(nil, 40)
    say(C.MAP_CERULEAN_CITY_HOUSE1, 6, 5, 6, 6, "secrets", "badgeman")
    local F = C.MAP_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB
    say(F, 7, 13, 8, 13, "battling", "crushgirl")
    say(F, 6, 11, 6, 10, "cool", "littlegirl")
    say(F, 3, 13, 4, 13, "BROCK", "youngster")
    say(F, 3, 12, 4, 12, "fans", "gentleman")
    -- The other four are hidden from a new game, as in FireRed (they join after the champion).
    for _, f in ipairs({C.FLAG_KANTO_HIDE_SAFFRON_FAN_CLUB_WOMAN, C.FLAG_KANTO_HIDE_SAFFRON_FAN_CLUB_ROCKER,
                        C.FLAG_KANTO_HIDE_SAFFRON_FAN_CLUB_BEAUTY, C.FLAG_KANTO_HIDE_SAFFRON_FAN_CLUB_BLACK_BELT}) do
        clearflag(f)
    end
    warp(C.MAP_SAFFRON_CITY, 10, 10)
    beside(F, 9, 10, KEY.DOWN, "fire", "woman")
    beside(F, 8, 12, KEY.LEFT, "LT. SURGE", "rocker")
    beside(F, 10, 12, KEY.LEFT, "KOGA", "beauty")
    beside(F, 5, 10, KEY.DOWN, "MASTER", "blackbelt")
end)
