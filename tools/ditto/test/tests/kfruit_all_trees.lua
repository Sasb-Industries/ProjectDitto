-- Static check of all 23 Johto fruit trees: each map's generated script gives the item Crystal's
-- table says (Gen 2 berries mapped to Gen 3 by effect), that item exists, and each tree has its own
-- daily flag in the generated header. Run from the repository root (as run.py is).
local EXPECT = {   -- map, label, flag name, item
    {"Route29", "Route29_FruitTree", "ROUTE_29", "ITEM_ORAN_BERRY"},
    {"Route30", "Route30_FruitTree1", "ROUTE_30_1", "ITEM_ORAN_BERRY"},
    {"Route38", "Route38_FruitTree", "ROUTE_38", "ITEM_ORAN_BERRY"},
    {"Route46", "Route46_FruitTree1", "ROUTE_46_1", "ITEM_ORAN_BERRY"},
    {"Route30", "Route30_FruitTree2", "ROUTE_30_2", "ITEM_PECHA_BERRY"},
    {"Route33", "Route33_FruitTree", "ROUTE_33", "ITEM_PECHA_BERRY"},
    {"Route31", "Route31_FruitTree", "ROUTE_31", "ITEM_PERSIM_BERRY"},
    {"Route43", "Route43_FruitTree", "ROUTE_43", "ITEM_PERSIM_BERRY"},
    {"VioletCity", "VioletCity_FruitTree", "VIOLET_CITY", "ITEM_CHERI_BERRY"},
    {"Route46", "Route46_FruitTree2", "ROUTE_46_2", "ITEM_CHERI_BERRY"},
    {"Route35", "Route35_FruitTree", "ROUTE_35", "ITEM_LEPPA_BERRY"},
    {"Route45", "Route45_FruitTree", "ROUTE_45", "ITEM_LEPPA_BERRY"},
    {"Route36", "Route36_FruitTree", "ROUTE_36", "ITEM_RAWST_BERRY"},
    {"Route26", "Route26_FruitTree", "ROUTE_26", "ITEM_RAWST_BERRY"},
    {"Route39", "Route39_FruitTree", "ROUTE_39", "ITEM_CHESTO_BERRY"},
    {"Route44", "Route44_FruitTree", "ROUTE_44", "ITEM_ASPEAR_BERRY"},
    {"Route37", "Route37_FruitTree1", "ROUTE_37_1", "ITEM_RED_APRICORN"},
    {"Route37", "Route37_FruitTree2", "ROUTE_37_2", "ITEM_BLUE_APRICORN"},
    {"Route37", "Route37_FruitTree3", "ROUTE_37_3", "ITEM_BLACK_APRICORN"},
    {"AzaleaTown", "AzaleaTown_WhiteApricornTree", "AZALEA_TOWN", "ITEM_WHITE_APRICORN"},
    {"Route42", "Route42_FruitTree1", "ROUTE_42_1", "ITEM_PINK_APRICORN"},
    {"Route42", "Route42_FruitTree2", "ROUTE_42_2", "ITEM_GREEN_APRICORN"},
    {"Route42", "Route42_FruitTree3", "ROUTE_42_3", "ITEM_YELLOW_APRICORN"},
}
local function slurp(path)
    local f = io.open(path, "r")
    if not f then return nil end
    local s = f:read("*a"); f:close(); return s
end
test(function()
    local items = slurp("include/constants/items.h")
    local header = slurp("include/constants/ditto_johto_fruit_trees.h")
    expect(items and header, "the item and fruit tree headers can be read from the repository root")
    local seen = {}
    expect(#EXPECT == 23, "23 trees are expected")
    for i, e in ipairs(EXPECT) do
        local map, label, tag, item = e[1], e[2], e[3], e[4]
        local flag = "FLAG_DAILY_JOHTO_FRUIT_" .. tag
        local text = slurp("data/maps/" .. map .. "/scripts.inc") or ""
        local body = text:match("\n" .. label .. "::\n(.-)\n\n")
        expect(body ~= nil, label .. " is a generated script")
        if body then
            expect(body:find("setvar VAR_0x8008, " .. item, 1, true), label .. " bears " .. item)
            expect(body:find(flag .. ",", 1, true), label .. " checks " .. flag)
        end
        expect(items:find("\n%s+" .. item .. ",") ~= nil, item .. " exists")
        local off = header:match("#define " .. flag .. "%s+%(DAILY_FLAGS_START %+ 0x(%x+)%)")
        expect(off ~= nil, flag .. " is defined in the header")
        if off then
            local n = tonumber(off, 16)
            expect(n == 0x15 + i - 1, flag .. " is daily flag " .. off)
            expect(not seen[n], flag .. " is distinct")
            seen[n] = true
        end
        local j = text:match(label .. "_Picked::\n\tsetflag (%S+)")
        expect(j == flag, label .. " sets " .. flag .. " when picked")
    end
end)
