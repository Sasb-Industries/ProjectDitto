-- END TO END, part 6 (Johto): Olivine, SILVER at the gym, the Lighthouse, the sea to Cianwood
-- (SUICUNE and EUSINE), CHUCK and the STORMBADGE, the SECRETPOTION, AMPHY and JASMINE. No flag
-- is set by hand. Ends in Olivine with six badges.
-- Up to JASMINE, as Crystal's tower goes: up to 4F, down a hole to 3F's middle pillar, up again
-- into 5F's middle room and its stairs. (The walker takes the fall landings for stairs, so each
-- hop is named.)
local function lighthouse()
    je2eTo("OlivineLighthouse4F", 13, 4, "up to the Lighthouse's 4F")
    local hops = {{8, 3, "3F"}, {9, 5, "4F"}, {9, 7, "5F"}, {9, 15, "6F"}}
    for _, h in ipairs(hops) do
        expect(ke2eUseWarp(h[1], h[2]) and ke2eHere() == "OlivineLighthouse" .. h[3], "to " .. h[3] .. " (" .. where() .. ")")
        if not ke2eControl() then ke2eAdvance() end
    end
    expect(ke2eGo(8, 9), "to JASMINE (" .. where() .. ")")
end

test(function()
    je2eLoad(5)
    expect(ke2eHere() == "EcruteakPokecenter1F" or ke2eHere() == "EcruteakCity", "part 5's end state (" .. ke2eHere() .. ")")
    je2eTo("OlivineCity", nil, nil, "west over Routes 38 and 39 to Olivine")
    wait(30); ke2eAdvance()
    je2eShot("70_olivine")

    -- SILVER leaves the gym door as the player walks west along the road below it
    je2eTo("OlivineCity", 16, 12, "toward the gym")
    ke2eGo(10, 12); ke2eAdvance()
    expect(var(C.VAR_JOHTO_OLIVINE_RIVAL_SCENE) == 1, "SILVER's Olivine scene played (" .. where() .. ")")

    -- ---- too early ----
    je2eTo("OlivineGym", 5, 6, "into Olivine Gym")
    expect(keObjectAt(5, 3) == nil, "no JASMINE yet")
    je2eShot("71_gym_empty")
    je2eTo("CianwoodCity", nil, nil, "across the sea to Cianwood")
    ke2eAdvance()
    je2eShot("72_cianwood")
    je2eTo("CianwoodPharmacy", 2, 4, "to the pharmacy before JASMINE explained")
    face(KEY.UP); interact()
    wait(30); je2eShot("73_pharmacy_shop")
    dismiss(60)
    expect(ka2KeyItemCount(C.ITEM_SECRET_POTION) == 0, "no SECRETPOTION yet")

    -- ---- the Lighthouse ----
    lighthouse()
    je2eShot("74_lighthouse")
    face(KEY.UP); interact(); ke2eRead()
    expect(flag(C.FLAG_JOHTO_STORY_JASMINE_EXPLAINED_AMPHY), "JASMINE explained")

    -- ---- Cianwood: CHUCK ----
    je2eTo("CianwoodGym", 4, 16, "to Cianwood Gym")
    -- the boulder puzzle: U/D/L/R steps from the door to CHUCK
    local keys = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
    local vec = {U = {0, -1}, D = {0, 1}, L = {-1, 0}, R = {1, 0}}
    local moves = "UUUUUUUULUDRRULUUULUUR"
    local boulderGfx = kseaBoulderGfx()
    local asked = false
    for i = 1, #moves do
        local m = moves:sub(i, i)
        local px, py = pos()
        local tx, ty = px + vec[m][1], py + vec[m][2]
        if objat(tx, ty) == boulderGfx and not asked then
            face(keys[m]); interact(); ke2eAdvance()
            expect(flag(C.FLAG_SYS_USE_STRENGTH), "STRENGTH is on")
            asked = true
        end
        for _ = 1, 8 do
            local x, y = pos()
            if x == tx and y == ty then break end
            hold(keys[m], 14); wait(20)
            if not ke2eControl() then ke2eAdvance() end
        end
    end
    je2eShot("75_at_chuck")
    expect(at(C.MAP_CIANWOOD_GYM, 4, 2), "through the boulders to CHUCK (" .. where() .. ")")
    face(KEY.UP); interact()
    je2eBattle("76_chuck_battle", "CHUCK")
    expect(flag(C.FLAG_BADGE_JOHTO_5_GET), "STORMBADGE")
    expect(ja1Count(C.ITEM_TM53) == 1, "TM53")
    je2eShot("77_badge")

    je2eTo("CianwoodPharmacy", 2, 4, "to the pharmacy")
    face(KEY.UP); interact(); ke2eRead()
    dismiss(60)
    expect(ka2KeyItemCount(C.ITEM_SECRET_POTION) == 1, "SECRETPOTION")

    -- ---- AMPHY and JASMINE ----
    lighthouse()
    face(KEY.UP); interact(); ke2eRead()
    expect(flag(C.FLAG_JOHTO_STORY_AMPHY_CURED) and ka2KeyItemCount(C.ITEM_SECRET_POTION) == 0, "AMPHY is cured")
    je2eTo("OlivineGym", 5, 4, "to Olivine Gym")
    face(KEY.UP); interact()
    je2eBattle("78_jasmine_battle", "JASMINE")
    expect(flag(C.FLAG_BADGE_JOHTO_6_GET), "MINERALBADGE")
    expect(ja1Count(C.ITEM_TM23) == 1, "TM23")
    je2eShot("79_badge")
    je2eTo("OlivineCity", nil, nil, "out of the gym")
    expect(not flag(C.FLAG_BADGE_JOHTO_7_GET), "six badges")
    je2eSave(6)
end)
