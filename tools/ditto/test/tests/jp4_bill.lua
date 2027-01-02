-- The Johto pass: BILL's scene (Crystal's order: he walks in, then the player, the nurse looks round),
-- from the right-hand door mat, and the words in his family's house.
test(function()
    ja4Ready()
    warp(C.MAP_ECRUTEAK_POKECENTER_1F, 4, 7)
    for i = 1, 8 do wait(30); shot("jp4_bill_in_" .. i) end
    local t = ja4Read("jp4_bill_talk", 80)
    expect(ja4Has(t, "since KANTO") and ja4Has(t, "Drop by our house"), "Bill's new words (" .. t .. ")")
    wait(30); shot("jp4_bill_after")
    expect(hascontrol() and flag(C.FLAG_JOHTO_STORY_BILL_SCENE_DONE), "scene done")

    warp(C.MAP_BILLS_FAMILYS_HOUSE, 3, 3); face(KEY.LEFT)
    t = ja4Talk("jp4_bill_eevee")
    expect(ja4Has(t, "link counter") and ja4Has(t, "ready to change"), "EEVEE words (" .. t .. ")")
end)
