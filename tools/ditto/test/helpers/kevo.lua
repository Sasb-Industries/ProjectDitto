-- Helpers for the trade-evolution tests (tests/kevo_*.lua). Uses the kitm bag helpers.
function kevoFresh()
    cmd(7) -- clear the party
end

-- START > BAG > the item (Items pocket) > the first action (USE). Stops in the party menu.
function kevoUse(item)
    emu:write8(sym("gPartyMenu") + 9, 0) -- the party menu keeps its cursor; start on slot 1
    kitmOpenBag(false)
    kitmDown(kitmIndex("items", item) - 1)
    hold(KEY.A, 4); wait(30)
    hold(KEY.A, 4); wait(150)
end

-- Gives a held item through the bag (ACTION_GIVE is right of USE) to party slot `slot` (1-based).
function kevoGive(item, slot)
    giveitem(item, 1)
    kitmOpenBag(false)
    kitmDown(kitmIndex("items", item) - 1)
    hold(KEY.A, 4); wait(30)
    press(KEY.RIGHT, 1, 12)
    hold(KEY.A, 4); wait(150)
    for _ = 2, slot do press(KEY.DOWN, 1, 12) end
    hold(KEY.A, 4); wait(120)
    for _ = 1, 8 do hold(KEY.B, 4); wait(50) end
    dismiss()
end

-- In the party menu, chooses slot (1-based; the cursor starts on slot 1).
function kevoPick(slot)
    for _ = 2, slot do press(KEY.DOWN, 1, 12) end
    hold(KEY.A, 4); wait(100)
end

-- Presses A for a while (never B, which would stop an evolution), screenshotting once mid-way,
-- then backs out to the field.
function kevoFinish(tag, presses) -- more presses when moves are learned on the way
    for i = 1, presses or 60 do
        hold(KEY.A, 4); wait(40)
        if tag and i == 12 then shot(tag .. "_scene") end
    end
    if tag then shot(tag .. "_end") end
    for _ = 1, 10 do hold(KEY.B, 4); wait(50) end
    wait(100); dismiss()
end

function kevoBack()
    for _ = 1, 8 do hold(KEY.B, 4); wait(50) end
    wait(60); dismiss()
end
