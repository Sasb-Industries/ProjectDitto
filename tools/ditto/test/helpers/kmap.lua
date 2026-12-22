-- Helpers for the town map and Fly tests (tests/kmap_*.lua). Names start with "kmap".

-- The repository root, from the screenshot folder (<root>/build/ditto-test).
function kmapRoot() return (OUT:gsub("/build/ditto%-test/*$", "")) end

-- Gives the party a Pokemon that knows Fly and the badge and HM that allow it.
function kmapFlyKit()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_PIDGEOT, 40, C.MOVE_FLY)
    giveitem(C.ITEM_HM02) -- a field move needs its HM in the bag
    giveitem(C.ITEM_HM02)
    setflag(C.FLAG_BADGE_KANTO_3_GET)
end

-- Opens the Fly map from the party menu (Pokemon 1, Fly is the first field move).
-- Leaves the map open; wait for the fade first.
function kmapOpenFly()
    press(KEY.START, 1, 30); press(KEY.A, 1, 60)
    press(KEY.A, 1, 30)      -- the first Pokemon's menu: SUMMARY, then its field moves
    press(KEY.DOWN, 1, 20)
    press(KEY.A, 1, 150)
    wait(60)
end

-- Leaves the fly map with B and the party menu with B, back to the field.
function kmapCloseFly()
    press(KEY.B, 1, 120); press(KEY.B, 1, 60); press(KEY.B, 1, 60)
    wait(60)
end

-- Compares the background tilemap in video memory with a map's .bin file (4096 bytes at
-- screen block 28). Returns the number of bytes that differ.
function kmapTilemapDiff(file)
    local f = assert(io.open(kmapRoot() .. "/graphics/pokenav/region_map/" .. file, "rb"))
    local data = f:read("a"); f:close()
    local diff = 0
    for i = 0, 4095 do
        if emu:read8(0x06000000 + 28 * 0x800 + i) ~= data:byte(i + 1) then diff = diff + 1 end
    end
    return diff
end

-- Sprites on screen, from OAM: a list of {x, y, w, h, tile, prio}. The cursor is the 16x16
-- sprite with priority 1, the player's head the 16x16 with priority 2, and the fly
-- destination markers the small ones with priority 2.
local SIZES = {[0] = {{8, 8}, {16, 16}, {32, 32}, {64, 64}}, [1] = {{16, 8}, {32, 8}, {32, 16}, {64, 32}},
               [2] = {{8, 16}, {8, 32}, {16, 32}, {32, 64}}}
function kmapSprites()
    local out = {}
    for i = 0, 127 do
        local a0, a1, a2 = emu:read16(0x07000000 + i * 8), emu:read16(0x07000000 + i * 8 + 2), emu:read16(0x07000000 + i * 8 + 4)
        local rotscale, disabled = a0 & 0x100 ~= 0, a0 & 0x200 ~= 0
        if not (disabled and not rotscale) then
            local shape, size = (a0 >> 14) & 3, (a1 >> 14) & 3
            local dim = SIZES[shape] and SIZES[shape][size + 1]
            if dim then
                local y = a0 & 0xFF
                if y >= 160 then y = y - 256 end
                out[#out + 1] = {x = a1 & 0x1FF, y = y, w = dim[1], h = dim[2], tile = a2 & 0x3FF, prio = (a2 >> 10) & 3}
            end
        end
    end
    return out
end

-- The cursor's cell as tile coordinates (its centre is the middle of a cell), or nil.
function kmapCursor()
    for _, s in ipairs(kmapSprites()) do
        if s.w == 16 and s.h == 16 and s.prio == 1 then return (s.x + 4) // 8, (s.y + 4) // 8 end
    end
end

-- The player's head icon cell, or nil.
function kmapPlayerIcon()
    for _, s in ipairs(kmapSprites()) do
        if s.w == 16 and s.h == 16 and s.prio == 2 then return (s.x + 4) // 8, (s.y + 4) // 8 end
    end
end

-- Cells of the 8x8 fly markers that are lit (can fly) and not (cannot). The markers use two
-- tiles of one sheet, 5 apart; the lower one is the lit one.
function kmapFlyMarkers()
    local small = {}
    local lo = 1000
    for _, s in ipairs(kmapSprites()) do
        if s.w == 8 and s.h == 8 and s.prio == 2 then small[#small + 1] = s; lo = math.min(lo, s.tile) end
    end
    local can, cant = {}, {}
    local hi = 0
    for _, s in ipairs(small) do hi = math.max(hi, s.tile) end
    for _, s in ipairs(small) do
        local cell = {s.x // 8, s.y // 8}
        if hi ~= lo and s.tile == hi then cant[#cant + 1] = cell else can[#can + 1] = cell end
    end
    return can, cant
end

function kmapHas(list, x, y)
    for _, c in ipairs(list) do if c[1] == x and c[2] == y then return true end end
    return false
end

-- Moves the cursor n cells (one press per cell) in a direction.
function kmapMove(dir, n)
    for _ = 1, n do hold(dir, 3); wait(10) end
end

-- Runs the wall map script (a test-only mailbox command, 10), closes its message and waits
-- for the map to fade in.
function kmapOpenWallMap()
    cmd(13)
    wait(200) -- the message prints slowly
    press(KEY.A, 1, 60)
    wait(150)
end

-- Closes the wall map and waits for control.
function kmapCloseWallMap()
    press(KEY.B, 1, 120)
    for _ = 1, 10 do if hascontrol() then return true end hold(KEY.B, 3); wait(30) end
    return hascontrol()
end

-- Which region's picture is on screen: "hoenn", "kanto", "johto" or "unknown".
function kmapWhichPicture()
    local files = {hoenn = "map.bin", kanto = "kanto_map.bin", johto = "johto_map.bin"}
    for name, f in pairs(files) do
        if kmapTilemapDiff(f) == 0 then return name end
    end
    return "unknown"
end

-- Moves the cursor from its cell to (tx, ty), one cell per press, and checks it got there.
function kmapMoveTo(tx, ty)
    local cx, cy = kmapCursor()
    while cx < tx do kmapMove(KEY.RIGHT, 1); cx = cx + 1 end
    while cx > tx do kmapMove(KEY.LEFT, 1); cx = cx - 1 end
    while cy < ty do kmapMove(KEY.DOWN, 1); cy = cy + 1 end
    while cy > ty do kmapMove(KEY.UP, 1); cy = cy - 1 end
    wait(20)
    local x, y = kmapCursor()
    return x == tx and y == ty, x, y
end

-- Waits for a Fly to end in the given map (the flight takes a few hundred frames).
function kmapWaitFlight(mapConst)
    for _ = 1, 900 do
        if at(mapConst) then
            for _ = 1, 40 do if hascontrol() then break end wait(30) end -- the bird lands first
            wait(30)
            return true
        end
        wait(1)
    end
    return false
end

-- Lit markers as a set of "x,y" strings, for comparing.
function kmapLitSet()
    local can = kmapFlyMarkers()
    local t = {}
    for _, c in ipairs(can) do t[#t + 1] = c[1] .. "," .. c[2] end
    table.sort(t)
    return table.concat(t, " ")
end
