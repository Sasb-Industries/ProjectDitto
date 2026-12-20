#ifndef GUARD_DITTO_GHOST_H
#define GUARD_DITTO_GHOST_H

// Project Ditto: FireRed's unidentified GHOST battles (Pokémon Tower without the SILPH SCOPE).
//
// FireRed shares two bits of gBattleTypeFlags for this (BATTLE_TYPE_GHOST and
// BATTLE_TYPE_GHOST_UNVEILED), which Emerald uses for other things. Rather than
// borrow bits, the state lives in this one byte.
#define DITTO_GHOST_NONE      0
#define DITTO_GHOST_HIDDEN    1 // "GHOST": cannot be hit, caught or identified, only run from
#define DITTO_GHOST_UNVEILED  2 // the Marowak ghost seen with the SILPH SCOPE: unmasked at the start

extern const u8 gDittoText_Ghost[];
extern u8 gDittoGhostBattle;
extern bool8 gDittoGhostRevealed; // the real mon has replaced the ghost sprite

#define IS_DITTO_GHOST_BATTLE()          (gDittoGhostBattle != DITTO_GHOST_NONE)
#define IS_DITTO_GHOST_WITHOUT_SCOPE()   (gDittoGhostBattle == DITTO_GHOST_HIDDEN)
#define IS_DITTO_GHOST_WITH_SCOPE()      (gDittoGhostBattle == DITTO_GHOST_UNVEILED)

void DittoDecompressGhostFrontPic(u8 battler);
u8 DittoGetGhostSpriteDefault_Y(u8 battler);
bool8 DittoIsMonShownAsGhost(u8 battler);

#endif // GUARD_DITTO_GHOST_H
