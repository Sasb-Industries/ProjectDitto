// Project Ditto: walls that HM10 Rock Climb can scale, listed by position.
//
// There are two ways to make a wall climbable:
//
//  1. Give the wall's metatiles the behaviour MB_ROCK_CLIMB_WALL in the tileset. Every
//     tile drawn with such a metatile is climbable, north and south only. The player
//     crosses the whole run of consecutive MB_ROCK_CLIMB_WALL tiles in one go.
//
//  2. Add an entry to the table below. This needs no tileset change, so it is the way
//     to mark cliffs on imported Kanto and Johto maps.
//
// An entry is one straight run of wall tiles:
//
//     {MAP_GROUP(MAP_x), MAP_NUM(MAP_x), x, y, direction, length},
//
//  - x, y:      the first wall tile, in map.json coordinates (what `render_map.py --grid`
//               and Porymap show).
//  - direction: DIR_NORTH, DIR_SOUTH, DIR_EAST or DIR_WEST, the way the run extends from
//               (x, y).
//  - length:    how many wall tiles are in the run (1 or more).
//
// The player stands on the tile before (x, y), faces `direction` and presses A; they come
// out on the tile after the last wall tile. It works the same from the far end, so one
// entry covers both climbing up and climbing down. For a run from (10, 20) going
// DIR_NORTH with length 3, the wall tiles are (10, 20), (10, 19) and (10, 18), and the
// two landings are (10, 21) and (10, 17).
//
// Rules for a spot:
//  - A sixth field, TRUE, lets a run start in the water: the player climbs straight out of
//    their surf and climbs back down into it.
//  - Otherwise both landing tiles must be walkable (no collision, not water). If one is not, the
//    wall only shows its "a POKéMON could climb it" message.
//  - The wall tiles themselves should have collision, or the player can simply walk over
//    them. Elevation does not matter: the player takes on the landing tile's elevation.
//  - Keep the whole run and both landings inside one map.
//  - A cliff that is two tiles wide needs two entries, one per column.

struct RockClimbSpot
{
    u8 mapGroup;
    u8 mapNum;
    s16 x;
    s16 y;
    u8 direction;
    u8 length;
    bool8 fromWater; // the near end is water: climbed while surfing
};

static const struct RockClimbSpot sRockClimbSpots[] =
{
    // Example: a cliff three tiles tall on Route 45, climbed north from (10, 21) to (10, 17).
    // {MAP_GROUP(MAP_ROUTE45), MAP_NUM(MAP_ROUTE45), 10, 20, DIR_NORTH, 3},

    // Route 23: the rock face across the foot of the badge gate (tools/ditto/map_overrides.py),
    // the only way on to Victory Road and Indigo Plateau. Climbed where the gate's path meets
    // it, from (13, 65)/(14, 65) up to (13, 61)/(14, 61).
    {MAP_GROUP(MAP_ROUTE23), MAP_NUM(MAP_ROUTE23), 13, 64, DIR_NORTH, 3},
    {MAP_GROUP(MAP_ROUTE23), MAP_NUM(MAP_ROUTE23), 14, 64, DIR_NORTH, 3},

    // Seafoam Islands B4F: the rocks below ARTICUNO's ledge, climbed from the water.
    {MAP_GROUP(MAP_SEAFOAM_ISLANDS_B4F), MAP_NUM(MAP_SEAFOAM_ISLANDS_B4F), 10, 4, DIR_NORTH, 1, TRUE},
    {MAP_GROUP(MAP_SEAFOAM_ISLANDS_B4F), MAP_NUM(MAP_SEAFOAM_ISLANDS_B4F), 11, 4, DIR_NORTH, 1, TRUE},

    // Navel Rock: the ridge across the top room, on the way to the Base (map_overrides.py).
    {MAP_GROUP(MAP_KANTO_NAVEL_ROCK_FORK), MAP_NUM(MAP_KANTO_NAVEL_ROCK_FORK), 20, 1, DIR_EAST, 2},
    {MAP_GROUP(MAP_KANTO_NAVEL_ROCK_FORK), MAP_NUM(MAP_KANTO_NAVEL_ROCK_FORK), 20, 2, DIR_EAST, 2},
    {MAP_GROUP(MAP_KANTO_NAVEL_ROCK_FORK), MAP_NUM(MAP_KANTO_NAVEL_ROCK_FORK), 20, 3, DIR_EAST, 2},

    // Route 114: the cliff beside the Meteor Falls cave mouth, up to the ledge below the peak where
    // JIRACHI is met.
    {MAP_GROUP(MAP_ROUTE114), MAP_NUM(MAP_ROUTE114), 10, 63, DIR_NORTH, 5},
};
