// Project Ditto: soft-ground spots that HM11 Dig tunnels between.
//
// Spots come in linked pairs. Using Dig while standing on a spot, or facing it, sends the
// player to its partner with the usual Dig animation; the same works from the partner
// back. The two spots can be on different maps, in different regions.
//
// An entry is one pair:
//
//     {{MAP_GROUP(MAP_a), MAP_NUM(MAP_a), x, y}, {MAP_GROUP(MAP_b), MAP_NUM(MAP_b), x, y}, flag},
//
//  - x, y: the spot, in map.json coordinates (what `render_map.py --grid` and Porymap
//          show). The player arrives standing on the partner's tile, so both tiles must
//          be walkable.
//  - flag: a flag to set the first time the pair is used in either direction, so a story
//          gate can record that the player dug through. Use 0 for none. Reuse an
//          existing or unused flag; the save file has no room for new ones.
//
// Nothing is drawn for a spot: give the tile a soft-ground look in the map itself.
// A spot answers A with "The ground here is soft..." until the player has HM11, the
// badge named by FIELD_MOVE_BADGE_DIG_SPOT, and a Pokemon that knows or can learn Dig.
// Do not put a spot where a sign, NPC or other A-press event already is, or on the
// Sealed Chamber's braille dig tile.

struct DigSpot
{
    u8 mapGroup;
    u8 mapNum;
    s16 x;
    s16 y;
};

struct DigSpotPair
{
    struct DigSpot a;
    struct DigSpot b;
    u16 flag;
};

static const struct DigSpotPair sDigSpotPairs[] =
{
    // Example: Route 118 (40, 8) <-> Route 119 (20, 130), recording the first trip in a flag.
    // {{MAP_GROUP(MAP_ROUTE118), MAP_NUM(MAP_ROUTE118), 40, 8},
    //  {MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119), 20, 130},
    //  FLAG_DITTO_EAST_HOENN_OPEN},

    // The buried road from Route 118 to Route 119 (docs/ditto/route.md). The spot is two
    // tiles south of the storm debris; digging through opens eastern Hoenn for good.
    {{MAP_GROUP(MAP_ROUTE118), MAP_NUM(MAP_ROUTE118), 58, 3},
     {MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119), 18, 136},
     FLAG_DITTO_EAST_HOENN_OPEN},
};
