#ifndef GUARD_DITTO_BALLS_H
#define GUARD_DITTO_BALLS_H

// Project Ditto: Kurt's balls (Level, Lure, Moon, Friend, Fast, Heavy, Love).
// Emerald's ball field is 4 bits (ids 1-12), so these seven are kept in PokemonSubstruct0.kurtBall;
// MON_DATA_POKEBALL reads and writes them like any other ball item id (as a u16).

extern bool8 gDittoFishingBattle; // set when the wild battle began by fishing (Lure Ball), cleared when it ends

// Catch-rate multiplier in tenths (10 = x1) for a Johto ball against the current battle target.
u8 DittoGetJohtoBallMultiplier(u16 ball);
// Heavy Ball changes the target's catch rate before the multiplier.
u8 DittoAdjustCatchRateForBall(u16 ball, u8 catchRate);
// Effects applied when a Pokémon is caught (Friend Ball: friendship 200).
void DittoOnBallCatch(struct Pokemon *mon, u16 ball);

#endif
