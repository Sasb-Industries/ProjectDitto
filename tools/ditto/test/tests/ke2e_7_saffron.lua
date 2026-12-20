-- End-to-end playthrough, part 7: Fuchsia back to Saffron (the thirsty guard takes the TEA),
-- Silph Co. (the CARD KEY, its doors, the rival and Lapras on 7F, Giovanni on 11F), the Dojo
-- and Sabrina.
-- Starts from part 6's end state; ends with ke2eSave(7).
test(function()
    ke2eLoad(6)
    expect(flag(C.FLAG_BADGE_KANTO_5_GET), "part 6 ended with the SOULBADGE (" .. where() .. ")")
    repel(); ke2eHeal()
    expect(ka4Count(C.ITEM_TEA) == 1, "the TEA is still in the bag")

    -- Beat: Saffron City through whichever gate comes first; the guard drinks the TEA
    expect(ke2eTo("SaffronCity"), "to Saffron City (" .. where() .. ")")
    ke2eShot("7_01_saffron")
    expect(var(C.VAR_KANTO_STORY_SAFFRON_GATES) == 1 and ka4Count(C.ITEM_TEA) == 0, "the guard drank the TEA and opened the gates")

    -- Beat: Silph Co. The CARD KEY lies on 5F in a corridor that only the 9F teleport pad leads to, and the
    -- card-key doors and the people who stand still are walls to the router until the key is found.
    expect(ke2eTo("SilphCo_1F"), "into Silph Co. (" .. where() .. ")")
    ke2eShot("7_02_silph_1f")
    ke2eOnStuck = ke2eOpenDoors
    ke2eObjectsSolid = true
    ke2eDoorsClosed = true -- no CARD KEY yet: the doors are walls to the router
    -- the CARD KEY lies on 5F
    expect(ke2eTo("SilphCo_5F", 21, 21), "up to 5F (" .. where() .. ")")
    expect(ke2eTalk(22, 21), "reached the CARD KEY")
    ke2eAdvance()
    expect(flag(C.FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY), "got the CARD KEY")
    ke2eDoorsClosed = false

    -- Beat: 7F. The 3F teleport pad leads to the west room: the rival waits there, and the Lapras employee.
    ke2eOnStuck = ke2eOpenDoors
    ke2eObjectsSolid = true
    ke2eDoorsClosed = false
    expect(ke2eTo("SilphCo_7F", 1, 7), "up to 7F west room by the 3F teleport pad (" .. where() .. ")")
    ke2eShot("7_04_silph_7f")
    expect(var(C.VAR_KANTO_STORY_SILPH_7F_RIVAL) == 1 and flag(C.FLAG_KANTO_HIDE_SILPH_RIVAL), "the rival met the player on 7F and left (" .. tostring(var(C.VAR_KANTO_STORY_SILPH_7F_RIVAL)) .. ")")
    expect(ke2eTalk(0, 7), "reached the Lapras employee (" .. where() .. ")")
    ke2eAdvance()
    expect(ka2PartyCount() >= 3 and flag(C.FLAG_KANTO_GOT_LAPRAS_FROM_SILPH), "Lapras was given")
    ke2eShot("7_05_lapras")

    -- Beat: 11F by the pad: Giovanni, then the PRESIDENT
    ke2eOnStuck = ke2eOpenDoors
    ke2eObjectsSolid = true
    expect(ke2eTo("SilphCo_11F"), "up to 11F by the pad (" .. where() .. ")")
    ke2eShot("7_06_silph_11f")
    expect(ke2eTo("SilphCo_11F", 9, 10), "through the boardroom door to the PRESIDENT's room (" .. where() .. ")")
    ke2eAdvance(800)
    ke2eShot("7_07_giovanni_done")
    expect(flag(C.FLAG_KANTO_STORY_SILPH_CLEARED), "Silph Co. is cleared")
    expect(flag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE), "the sea blockade is lifted")
    expect(flag(C.FLAG_KANTO_HIDE_SAFFRON_ROCKETS) and not flag(C.FLAG_KANTO_HIDE_SAFFRON_CIVILIANS), "Saffron's Rockets left")
    expect(ke2eTalk(9, 9), "reached the PRESIDENT")
    ke2eAdvance()
    expect(ka4Count(C.ITEM_MASTER_BALL) == 1, "got the MASTER BALL")
    ke2eShot("7_08_president")

    ke2eObjectsSolid = false
    ke2eOnStuck = nil

    -- Beat: Saffron Gym by its teleport pads, and Sabrina
    expect(ke2eTo("SaffronCity_Gym"), "into Saffron Gym (" .. where() .. ")")
    ke2eShot("7_09_sabrina_gym")
    -- the gym is nine rooms joined by teleport pads; this chain leads from the entrance room to Sabrina's
    for _, p in ipairs({{18, 20, 28, 23}, {20, 20, 28, 4}, {20, 7, 0, 4}, {0, 7, 18, 15}}) do
        -- (a trainer in the room may spot the player on landing; the walk plays that out)
        if not ke2ePad(p[1], p[2], p[3], p[4]) then log("pad (" .. p[1] .. "," .. p[2] .. ") did not set the player down on (" .. p[3] .. "," .. p[4] .. ") at once: " .. where()) end
    end
    ke2eShot("7_09b_sabrina_room")
    expect(ke2eGo(14, 12), "below Sabrina (" .. where() .. ")")
    expect(ke2eTalk(14, 11), "talked to Sabrina")
    ke2eAdvance(900)
    ke2eShot("7_10_sabrina_done")
    expect(flag(C.FLAG_BADGE_KANTO_6_GET), "the MARSHBADGE")
    expect(ka4Count(C.ITEM_TM04) == 1, "TM04")
    ke2eSave(7)
end)
