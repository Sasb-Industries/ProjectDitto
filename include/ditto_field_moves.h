#ifndef GUARD_DITTO_FIELD_MOVES_H
#define GUARD_DITTO_FIELD_MOVES_H

// Project Ditto field moves. See src/ditto_field_moves.c.

#include "constants/flags.h"
#include "constants/ditto_field_moves.h" // FIELD_MOVE_BADGE_*

u8 DittoFindFieldMoveUser(u16 hmItem, u16 move, u16 badgeFlag);
bool32 DittoIsHmFieldMove(u16 move);
void DittoRestoreSecretPowerHm(void);
u8 DittoFindHmUser(u16 move);
bool32 DittoCanMonUseHm(struct Pokemon *mon, u16 move);

u32 DittoGetHeadbuttShare(u32 mapGroup, u32 mapNum, bool32 rareTree, u16 species, u8 *minLevel, u8 *maxLevel);

// HM10 Rock Climb
bool32 DittoIsRockClimbWallInFront(s16 x, s16 y, u8 direction);
bool8 SetUpFieldMove_RockClimb(void);
bool8 SetUpFieldMove_Whirlpool(void);
bool32 DittoCanMonLearnUseDig(struct Pokemon *mon);

// HM11 Dig between soft-ground spots
bool32 DittoIsDigSpotAt(s16 x, s16 y);
bool32 DittoIsPlayerOnDigSpot(void);
bool32 DittoCanDigToPartnerSpot(void);
void DittoFieldCallback_DigSpot(void);
void DittoCancelDigSpotWarp(void);
bool32 DittoTrySetDigSpotWarp(void);

#endif // GUARD_DITTO_FIELD_MOVES_H
