#ifndef GUARD_DITTO_BALLS_H
#define GUARD_DITTO_BALLS_H

// Project Ditto: Kurt's balls (Level, Lure, Moon, Friend, Fast, Heavy, Love).
// The Pokémon data holds a 4-bit ball id (1-12 are Emerald's balls), so a Pokémon caught in
// one of these is stored as a plain Poké Ball; see DittoStoredBallItem.

extern bool8 gDittoFishingBattle; // set when the wild battle began by fishing (Lure Ball), cleared when it ends

// Catch-rate multiplier in tenths (10 = x1) for a Johto ball against the current battle target.
u8 DittoGetJohtoBallMultiplier(u16 ball);
// Heavy Ball changes the target's catch rate before the multiplier.
u8 DittoAdjustCatchRateForBall(u16 ball, u8 catchRate);
// The ball item id to store in the caught Pokémon (a plain Poké Ball for Kurt's balls).
u16 DittoStoredBallItem(u16 ball);
// Effects applied when a Pokémon is caught (Friend Ball: friendship 200).
void DittoOnBallCatch(struct Pokemon *mon, u16 ball);

#endif
