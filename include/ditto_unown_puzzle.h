#ifndef GUARD_DITTO_UNOWN_PUZZLE_H
#define GUARD_DITTO_UNOWN_PUZZLE_H

// Project Ditto: Ruins of Alph (sliding-panel puzzles, the chamber walls, the wall words, which UNOWN appear).
void DittoStartUnownPuzzle(void);          // special, VAR_0x8004: 0 Kabuto, 1 Omanyte, 2 Aerodactyl, 3 Ho-Oh
void DittoShowUnownWord(void);             // special, VAR_0x8004: index into sWords
void DittoUnownWallCheck(void);            // special: Omanyte and Ho-Oh walls, checked on entering the chamber
void DittoUnownOnEscape(void);             // Dig or Escape Rope used on the current map
bool8 DittoCanFlashOpenUnownWall(void);
void DittoFieldCallback_UnownFlash(void);
bool8 DittoUnownEncountersBlocked(void);   // on a map with UNOWN, before any puzzle is solved
u8 DittoRandomUnlockedUnownLetter(void);   // 1-28 (CreateMonWithGenderNatureLetter's convention; 27 "!", 28 "?"), 0 if none

#endif // GUARD_DITTO_UNOWN_PUZZLE_H
