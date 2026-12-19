#ifndef GUARD_DITTO_FIELD_MOVES_H
#define GUARD_DITTO_FIELD_MOVES_H

// Project Ditto field moves. See src/ditto_field_moves.c.

u8 DittoFindFieldMoveUser(u16 hmItem, u16 move, u16 badgeFlag);

// HM10 Rock Climb
bool32 DittoIsRockClimbWallInFront(s16 x, s16 y, u8 direction);
bool8 SetUpFieldMove_RockClimb(void);

#endif // GUARD_DITTO_FIELD_MOVES_H
