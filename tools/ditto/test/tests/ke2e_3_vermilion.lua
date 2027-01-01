-- End-to-end playthrough, part 3: Cerulean to Vermilion by the Underground Path (the Saffron
-- gate guards are thirsty), Vermilion's Fan Club and fishing guru, the S.S. Anne (the ticket
-- check, the rival, the captain, the ship sailing), the gym's trash cans and Lt. Surge.
-- Starts from part 2's end state; ends with ke2eSave(3).
local function canXY(n) return 1 + 2 * ((n - 1) % 5), 10 + 2 * ((n - 1) // 5) end
local function adjacent(a, b)
    local ax, ay = canXY(a); local bx, by = canXY(b)
    return math.abs(ax - bx) + math.abs(ay - by) == 2
end
-- presses A on trash can n, from whichever side is free (below it, else beside it)
local function pressCan(n)
    local x, y = canXY(n)
    -- the cans are random, so the way to one may cross a gym trainer's sight: fight, then press it
    for _ = 1, 4 do
        expect(ke2eTalk(x, y), "pressed trash can " .. n .. " (" .. where() .. ")")
        wait(30)
        if keMessage():find("electric lock") then return end
        ke2eAdvance()
    end
end

test(function()
    ke2eLoad(2)
    expect(at(C.MAP_CERULEAN_CITY), "part 2 ended in Cerulean City (" .. where() .. ")")
    repel(); ke2eHeal()

    -- Beat: south from Cerulean to Route 5; the gatehouse to Saffron stops a player with no TEA
    expect(ke2eTo("Route5_SouthEntrance"), "walked down Route 5 to the Saffron gatehouse (" .. where() .. ")")
    walk(KEY.DOWN, 4)
    wait(60)
    ke2eShot("3_01_gate_thirsty")
    expect(dismiss() > 0, "the guard says he is thirsty")
    expect(at(C.MAP_ROUTE5_SOUTH_ENTRANCE), "the player is still in the gatehouse (" .. where() .. ")")
    expect(var(C.VAR_KANTO_STORY_SAFFRON_GATES) == 0, "the gates are shut")

    -- Beat: the Underground Path to Route 6 and Vermilion
    ke2eAvoid = {SaffronCity = true, Route5_SouthEntrance = true, Route6_NorthEntrance = true}
    expect(ke2eTo("Route6"), "through the Underground Path to Route 6 (" .. where() .. ")")
    expect(ke2eTo("VermilionCity"), "down Route 6 into Vermilion City (" .. where() .. ")")
    ke2eAvoid = nil
    ke2eShot("3_02_vermilion")

    -- Beat: the Fan Club chairman and the fishing guru
    expect(ke2eTo("VermilionCity_PokemonFanClub"), "into the Fan Club (" .. where() .. ")")
    expect(ke2eTalk(5, 4), "reached the chairman")
    ke2eAdvance()
    expect(keBagCount(C.ITEM_SOOTHE_BELL) == 1 and flag(C.FLAG_KANTO_GOT_BIKE_VOUCHER), "the chairman's gift")
    expect(ke2eTo("VermilionCity_House1"), "into the guru's house (" .. where() .. ")")
    expect(ke2eTalk(4, 5), "reached the guru")
    ke2eAdvance()
    expect(ka3HasKeyItem(C.ITEM_OLD_ROD) and flag(C.FLAG_KANTO_GOT_OLD_ROD), "the OLD ROD")
    ke2eShot("3_03_old_rod")

    -- Beat: the pier and the S.S. Anne. The ticket is in the bag from Bill.
    expect(ke2eTo("SSAnne_Exterior"), "down the pier onto the ship's deck (" .. where() .. ")")
    ke2eShot("3_04_ship_exterior")
    expect(var(C.VAR_KANTO_STORY_VERMILION_TICKET) == 1, "the sailor saw the ticket")
    expect(ke2eTo("SSAnne_2F_Corridor", 31, 12), "up to the 2F corridor (" .. where() .. ")")
    ke2eGo(31, 6) -- the rival's trigger is on the way
    ke2eAdvance(800)
    ke2eShot("3_05_ssanne_rival")
    expect(var(C.VAR_KANTO_STORY_SSANNE_RIVAL) == 1, "the S.S. Anne rival is beaten")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_SS_ANNE_BULBASAUR"))), "beat the Bulbasaur team")
    expect(ke2eTo("SSAnne_CaptainsOffice"), "to the captain's cabin (" .. where() .. ")")
    expect(ke2eTalk(5, 4), "reached the captain")
    ke2eAdvance(400)
    ke2eShot("3_06_captain")
    expect(flag(C.FLAG_KANTO_GOT_HM01) and var(C.VAR_KANTO_STORY_VERMILION_SCENE) == 1, "the captain's gift; the ship will sail")
    -- step off the ship: it sails
    ke2eTo("VermilionCity")
    ke2eShot("3_07_after_sailing")
    expect(at(C.MAP_VERMILION_CITY), "back in Vermilion (" .. where() .. ")")
    expect(var(C.VAR_KANTO_STORY_VERMILION_SCENE) == 3, "the ship has sailed (scene var " .. var(C.VAR_KANTO_STORY_VERMILION_SCENE) .. ")")

    -- Beat: Vermilion Gym. The electric beam shuts off the leader until both trash-can switches are found.
    expect(ke2eTo("VermilionCity_Gym"), "into Vermilion Gym (" .. where() .. ")")
    ke2eShot("3_08_gym")
    local s1, s2 = var(C.VAR_TEMP_0), var(C.VAR_TEMP_1)
    expect(adjacent(s1, s2), "the switches are neighbouring cans " .. s1 .. " and " .. s2)
    expect(not go(5, 5, {replans = 3}), "the beam keeps the player south of it (" .. where() .. ")")
    pressCan(s1); expect(dismiss() > 0, "the first switch is found")
    pressCan(s2)
    local closed = dismiss()
    wait(150); ke2eAdvance() -- the can may be in the sailor's sight, and he turns around: fight him first
    expect(closed > 0 and flag(C.FLAG_KANTO_STORY_VERMILION_GYM_SWITCHES), "the second switch opens the lock for good")
    ke2eShot("3_09_beam_off")
    expect(ke2eGo(5, 3), "walked past Tucker and through the open beam to below the leader (" .. where() .. ")")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_GENTLEMAN_TUCKER"))), "Tucker was fought on the way")
    expect(ke2eTalk(5, 2), "talked to Lt. Surge")
    ke2eAdvance(800)
    ke2eShot("3_10_surge_done")
    expect(flag(C.FLAG_BADGE_KANTO_3_GET), "the THUNDERBADGE")
    expect(hmcount(C.ITEM_TM34) == 1 and flag(C.FLAG_KANTO_STORY_GOT_TM34), "TM34")
    expect(not flag(C.FLAG_KANTO_HIDE_VERMILION_CITY_OAKS_AIDE), "Oak's aide now stands in Vermilion")
    expect(ke2eTo("VermilionCity"), "out of the gym (" .. where() .. ")")
    ke2eSave(3)
end)
