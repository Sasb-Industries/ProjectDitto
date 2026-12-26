#ifndef GUARD_CONSTANTS_DITTO_FIELD_MOVES_H
#define GUARD_CONSTANTS_DITTO_FIELD_MOVES_H

// Project Ditto: the badge each field move needs. This is the only place that says so.
// C code (party menu, pressing A at water, src/ditto_field_moves.c) and the scripts in
// data/scripts/field_move_scripts.inc all read these, so change a badge here and nowhere else.
// Needs constants/flags.h.
#define FIELD_MOVE_BADGE_CUT        FLAG_BADGE01_GET
#define FIELD_MOVE_BADGE_SECRET_POWER FLAG_BADGE02_GET // HM12: making or moving a SECRET BASE
#define FIELD_MOVE_BADGE_ROCK_SMASH FLAG_BADGE03_GET
#define FIELD_MOVE_BADGE_SURF       FLAG_BADGE05_GET
#define FIELD_MOVE_BADGE_DIVE       FLAG_BADGE07_GET
#define FIELD_MOVE_BADGE_FLASH      FLAG_BADGE_KANTO_1_GET
#define FIELD_MOVE_BADGE_FLY        FLAG_BADGE_KANTO_3_GET
#define FIELD_MOVE_BADGE_STRENGTH   FLAG_BADGE_KANTO_5_GET
#define FIELD_MOVE_BADGE_WATERFALL  FLAG_BADGE_KANTO_7_GET
#define FIELD_MOVE_BADGE_DIG_SPOT   FLAG_BADGE_KANTO_8_GET // digging between soft-ground spots only; escaping a cave needs no badge
#define FIELD_MOVE_BADGE_WHIRLPOOL  FLAG_BADGE_JOHTO_7_GET
#define FIELD_MOVE_BADGE_ROCK_CLIMB FLAG_BADGE_JOHTO_8_GET

#endif // GUARD_CONSTANTS_DITTO_FIELD_MOVES_H
