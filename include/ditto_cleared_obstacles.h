#ifndef GUARD_DITTO_CLEARED_OBSTACLES_H
#define GUARD_DITTO_CLEARED_OBSTACLES_H

// Project Ditto: cut trees and smashed rocks stay gone. See src/ditto_cleared_obstacles.c.
void DittoHideClearedObstacles(void);
bool32 DittoIsObstacleCleared(u8 mapGroup, u8 mapNum, s16 x, s16 y);

#endif // GUARD_DITTO_CLEARED_OBSTACLES_H
