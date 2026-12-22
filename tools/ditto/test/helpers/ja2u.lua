-- Ruins of Alph helpers (tests/ja2_1[0-9]_*.lua).
function ja2uBoard(i) return emu:read8(sym("gDittoUnownBoard") + i) end

local function goCell(t)
    local function cur() return emu:read8(sym("gDittoUnownCursor")) end
    local function key(k) hold(k, 2); wait(4) end
    local tx, ty = t % 6, math.floor(t / 6)
    for _ = 1, 40 do
        local x, y = cur() % 6, math.floor(cur() / 6)
        if cur() == t then return true end
        if y == 5 and (x ~= tx or ty ~= 5) then key(KEY.UP)
        elseif x < tx then key(KEY.RIGHT)
        elseif x > tx then key(KEY.LEFT)
        elseif y < ty then key(KEY.DOWN)
        else key(KEY.UP) end
    end
    return false
end

-- With the puzzle screen open: carries each piece to its place. `upto` stops early.
function ja2uSolve(upto, first)
    for n = first or 1, upto or 16 do
        local from
        for i = 0, 35 do if ja2uBoard(i) == n then from = i end end
        expect(from ~= nil, "piece " .. n .. " is on the board")
        expect(goCell(from), "cursor reaches piece " .. n)
        hold(KEY.A, 2); wait(10)
        expect(goCell((1 + (n - 1) % 4) + 6 * (1 + math.floor((n - 1) / 4))), "cursor reaches its place")
        hold(KEY.A, 2); wait(10)
    end
end

function ja2uSolveFrom(first) ja2uSolve(16, first) end

function ja2uLetter()
    local p = emu:read32(sym("gEnemyParty"))
    return (((p >> 24) & 3) * 64 + ((p >> 16) & 3) * 16 + ((p >> 8) & 3) * 4 + (p & 3)) % 28
end
