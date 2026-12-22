-- Gate hints at water: Surf ("the water is a deep blue"), Dive and Waterfall, and that
-- NPCs beside water still talk.
test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE)
    repel()
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM07); giveitem(C.ITEM_HM08)

    -- Dewford's pier: Mr. Briney stands at (12,9) beside his boat; water east of (13,9).
    -- A new game hides him there, so show him.
    clearflag(C.FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN)
    clearflag(C.FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN)
    warp(C.MAP_DEWFORD_TOWN, 13, 9)
    face(KEY.RIGHT); interact()
    shot("hoenn_hint_01_surf_no_badge")
    expect(inscript("EventScript_CannotUseSurf"), "facing water without the badge shows the Surf hint")
    expect(dismiss() > 0 and at(C.MAP_DEWFORD_TOWN, 13, 9) and not surfing(), "and the player stays on the pier (" .. where() .. ")")

    face(KEY.LEFT); interact()
    shot("hoenn_hint_02_briney_beside_water")
    expect(inscript("DewfordTown_EventScript_ReturnToPetalburgPrompt"), "Mr. Briney, beside the water, still talks")
    dismiss()

    -- The badge but no Pokemon that can learn Surf: still the hint.
    setflag(C.FLAG_BADGE05_GET)
    clearparty()
    givemon(C.SPECIES_SCYTHER, 50)
    face(KEY.RIGHT); interact()
    expect(inscript("EventScript_CannotUseSurf"), "with the badge but no Surf user, the Surf hint shows")
    dismiss()

    -- The badge and Surf: A offers Surf; NO keeps the player on land, YES surfs.
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE)
    interact()
    shot("hoenn_hint_03_surf_offer")
    expect(inscript("EventScript_UseSurf"), "with the badge and a Surf user, A offers Surf")
    dismiss()
    expect(not surfing() and at(C.MAP_DEWFORD_TOWN, 13, 9), "answering NO stays on land (" .. where() .. ")")
    expect(startSurf(KEY.RIGHT), "answering YES surfs (" .. where() .. ")")

    -- Dive: deep water on Route 124 north of the shore at (69,44). In Emerald, A dives
    -- (B surfaces again underwater).
    warp(C.MAP_ROUTE124, 69, 44)
    expect(startSurf(KEY.UP) and go(69, 40), "surf onto Route 124's deep water (" .. where() .. ")")
    hold(KEY.A, 4); wait(60)
    shot("hoenn_hint_04_dive_no_badge")
    expect(inscript("EventScript_CannotUseDive") or inscript("EventScript_CantDive"), "A over deep water without the badge shows the Dive hint")
    expect(dismiss() > 0 and at(C.MAP_ROUTE124) and surfing(), "and the player stays on the surface (" .. where() .. ")")
    setflag(C.FLAG_BADGE07_GET)
    hold(KEY.A, 4); wait(60)
    expect(inscript("EventScript_UseDive"), "with the badge, A offers Dive")
    local m = map()
    confirm(function() return map() ~= m end, 15)
    expect(leftmap(m, 300) and at(C.MAP_UNDERWATER_ROUTE124), "and diving reaches Underwater Route 124 (" .. where() .. ")")
    shot("hoenn_hint_05_underwater")
    m = map(); hold(KEY.B, 4); wait(60)
    confirm(function() return map() ~= m end, 15)
    expect(leftmap(m, 300) and at(C.MAP_ROUTE124) and surfing(), "and B underwater surfaces again (" .. where() .. ")")
    dismiss()

    -- Waterfall: Route 119's falls north of (17,29).
    clearflag(C.FLAG_BADGE_KANTO_7_GET)
    warp(C.MAP_ROUTE119, 16, 29)
    expect(startSurf(KEY.RIGHT) and at(C.MAP_ROUTE119, 17, 29), "surf below Route 119's waterfall (" .. where() .. ")")
    face(KEY.UP); interact()
    shot("hoenn_hint_06_waterfall_no_badge")
    expect(inscript("EventScript_CantWaterfall"), "without the badge the waterfall shows its hint")
    dismiss()
    setflag(C.FLAG_BADGE_KANTO_7_GET)
    interact()
    expect(inscript("EventScript_UseWaterfall"), "with Kanto's seventh badge it offers Waterfall")
    confirm(function() local _, y = pos(); return y <= 24 end, 15)
    wait(120); dismiss()
    expect(at(C.MAP_ROUTE119, 17, 24) and surfing(), "and climbs it to (17,24) (" .. where() .. ")")
    shot("hoenn_hint_07_waterfall_climbed")
end)
