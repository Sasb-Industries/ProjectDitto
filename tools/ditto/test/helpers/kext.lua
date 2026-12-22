-- Helpers for the Kanto extras tests (tests/kext_*.lua: trades, Game Corner, tutors and the
-- small talkers). Every helper file is loaded into every test, so names start with "kext".
-- Leans on ja1.lua, kanto_events.lua, kanto_trainers.lua, ka5.lua.

-- A strong lead and a strong second Pokemon slot for the tests to fill; nothing else.
function kextStart()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
    ktrSetBattleStyle()
    ka5FastText()
    repel()
end

-- The live position of the object with local id `id`, or nil.
function kextObject(id)
    for _, o in ipairs(keObjects()) do
        if o.localId == id then return o.x, o.y end
    end
end

-- Warps beside the object with local id `id` (map.json position ox, oy) and talks to it,
-- following it if it has wandered. Returns true once a message is open.
function kextTalk(mapConst, id, ox, oy, fromx, fromy)
    if not at(mapConst) then warp(mapConst, fromx or ox, fromy or (oy + 1)) end
    wait(20)
    for _ = 1, 6 do
        local x, y = kextObject(id)
        if not x then x, y = ox, oy end
        if talkto(x, y) and not hascontrol() then return true end
        wait(40)
    end
    return false
end

function kextText() return (keMessage():gsub("\n", " ")) end
