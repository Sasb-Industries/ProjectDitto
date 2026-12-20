#ifndef GUARD_CONSTANTS_DITTO_KANTO_STORY_H
#define GUARD_CONSTANTS_DITTO_KANTO_STORY_H

// Project Ditto: hand-allocated saved flags and vars for Kanto's hand-written story
// scripts. Written by hand; no tool generates this file.
//
// FireRed's own story flags that its maps reference already exist as FLAG_KANTO_* in
// ditto_kanto_flags.h (generated). Use those where one fits. Add a flag here only for
// state FireRed kept in a var, or for something new to this game.
//
// These flags are taken from the TOP of Kanto's 1,024-flag budget, counting down, so they
// never meet the generated ones, which count up from the bottom. Each story area owns a
// slice; add new names inside your area's slice only.

#define KANTO_STORY_FLAG(n) (DITTO_KANTO_FLAGS_START + DITTO_KANTO_FLAGS_BUDGET - 1 - (n))

// ---- Shared by several areas (0-15) ----
#define FLAG_KANTO_STORY_GOT_STARTER            KANTO_STORY_FLAG(0)  // chose a Kanto starter in Oak's lab
#define FLAG_KANTO_STORY_HIDEOUT_CLEARED        KANTO_STORY_FLAG(1)  // beat Giovanni in the Rocket Hideout
#define FLAG_KANTO_STORY_SILPH_CLEARED          KANTO_STORY_FLAG(2)  // beat Giovanni at Silph Co.; lifts the Route 21 blockade
#define FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE      KANTO_STORY_FLAG(3)  // hide flag for the Rocket blockade objects (set with SILPH_CLEARED)

// ---- Area 1: arrival, Pallet, Oak's lab, Route 1, Viridian, Route 22, Route 2, Viridian Forest, Pewter (16-55) ----

// ---- Area 2: Route 3, Mt. Moon, Route 4, Cerulean, Routes 24-25, Bill (56-95) ----

// ---- Area 3: Routes 5-6, Vermilion, S.S. Anne, Route 11, Diglett's Cave (96-135) ----
// FireRed's VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES (the guards are thirsty) is the var
// VAR_KANTO_STORY_SAFFRON_GATES below: 0 = the gates are shut, 1 = a guard has had the TEA.
// The drink itself is FireRed's FLAG_KANTO_GOT_TEA (generated) and ITEM_TEA.
// (Vars 12-15 are area 3's; the define sits here so the shared var line above stays untouched.)
#define VAR_KANTO_STORY_SAFFRON_GATES           (DITTO_VARS_START + 12) // 0 shut, 1 a guard has had the TEA

// ---- Area 4: Routes 9-10, Rock Tunnel, Lavender, Routes 7-8, Celadon, Rocket Hideout, Pokemon Tower (136-175) ----

// ---- Area 5: Routes 12-18, Fuchsia, Safari Zone (176-215) ----

// ---- Area 6: Saffron, Silph Co. (216-255) ----

// ---- Area 7: Routes 19-20, Seafoam, Cinnabar, Mansion, Power Plant (256-295) ----

// Saved vars, from the 64 at DITTO_VARS_START. Kanto's hand scripts own the first 32.
// ---- Shared (0-3) ----
#define VAR_KANTO_STARTER                       (DITTO_VARS_START + 0)  // 0 none, 1 Bulbasaur, 2 Squirtle, 3 Charmander
// ---- Area 1 (4-7) ---- Area 2 (8-11) ---- Area 3 (12-15) ---- Area 4 (16-19) ----
// ---- Area 5 (20-23) ---- Area 6 (24-27) ---- Area 7 (28-31) ----

#endif // GUARD_CONSTANTS_DITTO_KANTO_STORY_H
