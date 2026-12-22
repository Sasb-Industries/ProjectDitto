#ifndef GUARD_POKEDEX_DATA_H
#define GUARD_POKEDEX_DATA_H

// Project Ditto: the Pokedex's MOVES, EVOLUTION and TYPES pages, and the type chart.
// src/pokedex.c starts the screen from a faded-out display and waits for its task to end.

#define DEXDATA_ENTRY 0 // the three pages of one species
#define DEXDATA_CHART 1 // the type chart alone

void OpenDexDataScreen(u8 mode, u16 species, bool8 caught);
bool8 IsDexDataScreenActive(void);

// party_menu.c and daycare.c, which own the tutor and egg move tables
#define DEX_TUTOR_COUNT 36 // TUTOR_MOVE_* up to the coin tutor's three
u16 DittoGetTutorMoveById(u8 tutor);
bool8 DittoCanSpeciesLearnTutor(u16 species, u8 tutor);
u32 DittoGetEggMoves(u16 species, u16 *dest, u32 max);

#endif // GUARD_POKEDEX_DATA_H
