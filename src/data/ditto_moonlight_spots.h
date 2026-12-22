// Project Ditto: places where MOONLIGHT brings something out at night.
//
// An entry is the tile the player faces, where the marker stands (an object event with a
// METEORITE sprite whose script goes to DittoMoonlight_EventScript_Spot):
//
//     {MAP_GROUP(MAP_x), MAP_NUM(MAP_x), x, y, item},
//
//  - x, y:  map.json coordinates.
//  - item:  what the light reveals. ITEM_NONE is the Mirage Island spot.
// An item spot's object has a hide flag, so taking the item removes the marker.
// A secret is never needed for the story.

struct MoonlightSpot
{
    u8 mapGroup;
    u8 mapNum;
    s16 x;
    s16 y;
    u16 item;
};

static const struct MoonlightSpot sMoonlightSpots[] =
{
    {MAP_GROUP(MAP_MT_MOON_1F), MAP_NUM(MAP_MT_MOON_1F), 45, 2, ITEM_MOON_STONE},
    {MAP_GROUP(MAP_ILEX_FOREST), MAP_NUM(MAP_ILEX_FOREST), 3, 18, ITEM_LEFTOVERS},
    {MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS), 4, 15, ITEM_PP_MAX},
    {MAP_GROUP(MAP_ROUTE130), MAP_NUM(MAP_ROUTE130), 61, 17, ITEM_NONE},
};
