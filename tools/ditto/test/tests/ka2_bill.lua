-- Bill's Sea Cottage: Bill (as a Clefairy) asks for help; saying NO gets the extra pleading
-- and then the same request. After he steps into the teleporter the PC runs the Cell
-- Separator and Bill comes out; he gives the S.S. TICKET once. On a later visit the PC
-- shows his favourite POKéMON list.
local BILL_CLEFAIRY = {10, 6}

test(function()
    ka2Ready()
    warp(C.MAP_ROUTE25_SEA_COTTAGE, 7, 8)
    shot("ka2_bill_enter")
    expect(keObjectAt(10, 6) ~= nil, "Bill the Clefairy is at (10,6)")
    expect(keObjectAt(7, 5) == nil, "Bill the human is not out yet")
    expect(not flag(C.FLAG_KANTO_GOT_SS_TICKET) and not flag(C.FLAG_KANTO_STORY_HELPED_BILL), "no ticket, not helped")

    -- The PC does nothing useful before Bill asks
    expect(keCheckFrom(4, 6, KEY.UP), "checked the PC")
    wait(40); shot("ka2_bill_pc_early"); dismiss()
    expect(not flag(C.FLAG_KANTO_STORY_HELPED_BILL), "the PC alone does not start the separator")

    -- Talk to Bill: NO first, he insists
    expect(talkto(10, 6), "talked to Bill (" .. where() .. ")")
    wait(300)
    shot("ka2_bill_ask")
    -- walk through his speech to the YES/NO box
    for _ = 1, 5 do press(KEY.A, 1, 200) end
    wait(100)
    shot("ka2_bill_yesno")
    press(KEY.DOWN, 1, 10); press(KEY.A, 1, 40) -- NO
    for _ = 1, 40 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(40)
    end
    shot("ka2_bill_in_teleporter")
    expect(hascontrol(), "control is back after the plea (" .. where() .. ")")
    expect(keObjectAt(10, 3) == nil and keObjectAt(10, 6) == nil and keObjectAt(10, 4) == nil, "Bill the Clefairy has gone into the teleporter")

    -- Run the Cell Separator
    expect(keCheckFrom(4, 6, KEY.UP), "used the PC")
    wait(60)
    shot("ka2_bill_separator_start")
    for _ = 1, 60 do
        if hascontrol() and flag(C.FLAG_KANTO_STORY_HELPED_BILL) then break end
        hold(KEY.A, 4); wait(60)
    end
    shot("ka2_bill_separator_done")
    expect(hascontrol() and flag(C.FLAG_KANTO_STORY_HELPED_BILL), "the separator ran and gave control back (" .. where() .. ")")
    local bill
    for _, o in ipairs(keObjects()) do if o.gid == keGfx("KANTO_BILL") then bill = o end end
    expect(bill ~= nil and not bill.invisible, "Bill the human is in the room")
    shot("ka2_bill_human")

    -- He gives the ticket
    expect(ka2Count(C.ITEM_SS_TICKET) == 0, "no S.S. TICKET yet")
    expect(talkto(bill.x, bill.y), "talked to Bill the human (" .. where() .. ")")
    advance(400)
    shot("ka2_bill_ticket")
    expect(ka2Count(C.ITEM_SS_TICKET) == 1, "got the S.S. TICKET")
    expect(flag(C.FLAG_KANTO_GOT_SS_TICKET) and flag(C.FLAG_KANTO_HIDE_NUGGET_BRIDGE_ROCKET),
           "the ticket flag is set and the Nugget Bridge Rocket is hidden")
    expect(talkto(bill.x, bill.y), "talked again")
    advance(400)
    expect(ka2Count(C.ITEM_SS_TICKET) == 1, "only one ticket")

    -- Return visit: Bill points at his PC, which shows the list
    warp(C.MAP_ROUTE25, 40, 5)
    warp(C.MAP_ROUTE25_SEA_COTTAGE, 7, 8)
    local b2
    for _, o in ipairs(keObjects()) do if o.gid == keGfx("KANTO_BILL") then b2 = o end end
    expect(b2 ~= nil, "Bill the human is still there")
    expect(keCheckFrom(4, 6, KEY.UP), "checked the PC again")
    wait(300)
    shot("ka2_bill_list_title")
    press(KEY.A, 1, 200)
    shot("ka2_bill_list")
    press(KEY.A, 1, 100) -- EEVEE
    shot("ka2_bill_list_eevee")
    press(KEY.A, 1, 100) -- back to the list
    press(KEY.B, 1, 60)  -- leave
    for _ = 1, 10 do if hascontrol() then break end press(KEY.B, 1, 40) end
    expect(hascontrol(), "left the list (" .. where() .. ")")
end)
