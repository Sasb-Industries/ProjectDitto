-- Helpers for the Johto area 7 tests (Radio Tower takeover, Goldenrod Underground): names start with "ja7".

-- A player as ja3Ready() leaves them, with the area 6 flags the takeover starts from.
function ja7Takeover()
    ja3Ready()
    setflag(C.FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED)
    setflag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER)
end

function ja7Beaten(id) return flag(ktrFlag(id)) end
function ja7Unbeat(id) clearflag(ktrFlag(id)) end

-- Stands on (x,y), faces the direction and presses A.
function ja7Talk(mapConst, x, y, dir)
    warp(mapConst, x, y)
    face(dir)
    hold(KEY.A, 4); wait(60)
end

-- The metatile id at map tile (x,y) as drawn now.
function ja7Metatile(x, y)
    local w = emu:read32(SYM.gBackupMapLayout)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    local v = emu:read16(grid + 2 * ((y + 7) * w + x + 7))
    return v & 0x3FF, (v >> 10) & 3
end
function ja7Solid(x, y) local _, c = ja7Metatile(x, y); return c ~= 0 end

-- Mashes A (winning battles), then closes whatever text is left.
function ja7Mash(n)
    local b = ja6Mash(n)
    wait(60)
    dismiss(200)
    return b
end

-- Uses the switch whose wall is above (x,y) and answers YES: A to read, A past the first message,
-- A at the yes/no, A to close.
function ja7Switch(x, y)
    expect(go(x, y), "walked to the switch at " .. x .. "," .. y .. " (" .. where() .. ")")
    face(KEY.UP)
    for _ = 1, 3 do hold(KEY.A, 4); wait(200) end
    dismiss(10)
end

-- Whether (tx,ty) can be walked to from where the player stands, by the collision of the map as it
-- is now, inside the map only (go() searches the border too) and not through warp tiles listed in `warps`.
function ja7Reach(tx, ty, warps)
    local w = emu:read32(SYM.gBackupMapLayout) - 15
    local h = emu:read32(SYM.gBackupMapLayout + 4) - 14
    local avoid = {}
    for _, p in ipairs(warps or {}) do avoid[p[1] .. "," .. p[2]] = true end
    local sx, sy = pos()
    local seen, queue, head = {[sx .. "," .. sy] = true}, {{sx, sy}}, 1
    while queue[head] do
        local x, y = queue[head][1], queue[head][2]; head = head + 1
        if x == tx and y == ty then return true end
        for _, d in ipairs({{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) do
            local nx, ny = x + d[1], y + d[2]
            local k = nx .. "," .. ny
            if not seen[k] and nx >= 0 and ny >= 0 and nx < w and ny < h and not ja7Solid(nx, ny)
                and (not avoid[k] or (nx == tx and ny == ty)) then
                seen[k] = true; queue[#queue + 1] = {nx, ny}
            end
        end
    end
    return false
end
