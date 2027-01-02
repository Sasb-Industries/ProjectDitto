-- AREA 1: ELM's lab from the other sides. CYNDAQUIL's ball taken from the left (no step aside is
-- needed), and after the theft ELM spoken to from the left: his startled step must not put him in a
-- wall or on the player.
test(function()
    ja1Start()
    warp(C.MAP_ELMS_LAB, 4, 11)
    ja1Mash(nil, 120)
    expect(go(5, 3, {replans = 8}), "walked to (5,3)")
    face(KEY.RIGHT); interact()
    shot("jp1_lab_cyn_side_ask")
    ja1Mash("jp1_lab_cyn_side", 80, 3)
    local sp = ja1Mon(3)
    expect(sp == C.SPECIES_QUILAVA, "QUILAVA joined")
    expect(var(C.VAR_JOHTO_A1_PROGRESS) == 2, "progress 2")
    -- after the theft, as the errand test leaves it, but from ELM's left
    giveitem(C.ITEM_MYSTERY_EGG)
    setvar(C.VAR_JOHTO_A1_PROGRESS, 5)
    warp(C.MAP_ELMS_LAB, 4, 10)
    wait(30)
    expect(go(4, 2, {replans = 8}), "walked to (4,2)")
    face(KEY.RIGHT); interact()
    local n, moved = 0, false
    while not hascontrol() and n < 120 do
        hold(KEY.A, 4)
        for i = 1, 4 do
            wait(4)
            local ex, ey = ka1Object(1)
            if ex == 6 and not moved then moved = true; shot("jp1_lab_elm_started") end
        end
        n = n + 1
    end
    wait(20)
    expect(moved, "ELM started back to the right")
    local ex, ey = ka1Object(1)
    expect(ex == 5 and ey == 2, "ELM back in his place (" .. tostring(ex) .. "," .. tostring(ey) .. ")")
    expect(var(C.VAR_JOHTO_A1_PROGRESS) == 6, "progress 6")
end)
