-- (loaded with every test) Wild-table readers for the clock wild test. Names start with "kclk".

-- A table of src/data/wild_encounters.json: kind is "land_mons", "land_mons_morning",
-- "land_mons_night", "fishing_mons_night"... Returns a list of {species, min, max}.
function kclkTable(label, kind)
    local ids = kwildSpeciesIds()
    local repo = OUT .. "/../.."
    local slots, inEntry, cur, key = {}, false, {}, nil
    for line in io.lines(repo .. "/src/data/wild_encounters.json") do
        local bl = line:match('"base_label": "([%w_]+)"')
        if bl then inEntry = (bl == label); key = nil end
        if inEntry then
            local k = line:match('^%s*"([%a_]+_mons[%a_]*)": {$')
            if k then key = k end
            if key == kind then
                local lk, v = line:match('"(%a+_level)": (%d+)')
                if lk == "min_level" then cur.min = tonumber(v) end
                if lk == "max_level" then cur.max = tonumber(v) end
                local sp = line:match('"species": "(SPECIES_[%w_]+)"')
                if sp then cur.name, cur.species = sp, ids[sp]; slots[#slots + 1] = cur; cur = {} end
            end
        end
    end
    return slots
end

function kclkHas(slots, species)
    for _, s in ipairs(slots) do if s.species == species then return true end end
    return false
end

-- Paces along a row until a wild battle starts; returns species, level or nil. Then runs away.
function kclkEncounter(x1, x2)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    if not kwildPace(x1, x2, 300) then return nil end
    local sp, lv = kwildEnemy()
    wait(400)
    fleebattle()
    return sp, lv
end
