-- Helpers for the Johto fruit tree tests (tests/kfruit_*.lua).
-- Trees (Crystal's places): Route 29 (12,2) Oran; Route 37 (13,5) red, (16,5) blue, (15,7) black Apricorn.
KFRUIT_ROUTE29 = {map = C.MAP_ROUTE_29, x = 12, y = 3, item = C.ITEM_ORAN_BERRY, flag = C.FLAG_DAILY_JOHTO_FRUIT_ROUTE_29, pocket = "berries"}
KFRUIT_ROUTE37 = {map = C.MAP_ROUTE_37, x = 13, y = 6, item = C.ITEM_RED_APRICORN, flag = C.FLAG_DAILY_JOHTO_FRUIT_ROUTE_37_1, pocket = "items"}

-- A new game in the afternoon (Wednesday 14:00 on the pinned clock) standing under the tree, facing it.
function kfruitStart(tree)
    newgame()
    kclkSet(3, 14)
    warp(tree.map, tree.x, tree.y)
    face(KEY.UP)
end

-- Talks to the tree, pressing A through the text and taking a picture of each page
-- (prefix_1, prefix_2, ...) until the player has control again. Returns the number of pages.
function kfruitTalk(prefix)
    hold(KEY.A, 4)
    for pages = 1, 8 do
        wait(150)
        shot(prefix .. "_" .. pages)
        hold(KEY.A, 4)
        wait(30)
        emu:write16(MB + 8, 0)
        emu:write32(MB, MAGIC)
        emu:write16(MB + 4, CMD.GET_FLAG)
        for _ = 1, 20 do
            wait(1)
            if emu:read16(MB + 4) == 0 then return pages end
        end
        emu:write16(MB + 4, 0)
    end
    error("tree text never closed; " .. where())
end

function kfruitCount(tree) return kitmCount(tree.pocket, tree.item) end

-- Fills the Items pocket (30 slots) with different items, so none more fits.
function kfruitFillItems()
    local id = C.ITEM_POTION
    while #kitmSlots("items") < 30 do
        giveitem(id, 1)
        id = id + 1
        if id > C.ITEM_POTION + 120 then error("could not fill the Items pocket") end
    end
end
