-- Shellder (13) and Cloyster (37) learn ICICLE SPEAR on levelling up (a RARE CANDY from the bag).
local function levelUp(species, from, tag)
    cmd(7)
    givemon(species, from)
    giveitem(C.ITEM_RARE_CANDY)
    expect(not kitmHasMove(0, C.MOVE_ICICLE_SPEAR), tag .. ": not known before")
    kitmOpenBag(false)
    kitmDown(kitmIndex("items", C.ITEM_RARE_CANDY) - 1)
    hold(KEY.A, 4); wait(40)  -- the item menu
    hold(KEY.A, 4); wait(150) -- USE
    hold(KEY.A, 4)            -- the Pokemon
    local seen = false
    for _ = 1, 30 do
        wait(100)
        local t = keMessage():gsub("%s+", " ")
        if not seen and t:find("learned ICICLE") then seen = true; wait(60); shot(tag .. "_learns") end
        if seen then break end
        hold(KEY.A, 4)
    end
    for _ = 1, 14 do hold(KEY.B, 4); wait(90) end
    expect(seen, tag .. ": the learned line")
    expect(kitmHasMove(0, C.MOVE_ICICLE_SPEAR), tag .. ": learned ICICLE SPEAR at level " .. kitmMon(0).level)
end

test(function()
    newgame()
    levelUp(C.SPECIES_SHELLDER, 12, "ktm2_shellder")
    levelUp(C.SPECIES_CLOYSTER, 36, "ktm2_cloyster")
end)
