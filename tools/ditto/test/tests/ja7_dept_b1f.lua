-- Goldenrod Dept. Store B1F: once the CARD KEY is had, the warehouse stairs lead to the elevator.
test(function()
    ja7Takeover()
    setflag(C.FLAG_JOHTO_A7_GOT_CARD_KEY)
    warp(C.MAP_GOLDENROD_DEPT_STORE_B1F, 17, 3); wait(40)
    expect(go(9, 5, {replans = 40}), "from the stairs to the elevator (" .. where() .. ")")
end)
