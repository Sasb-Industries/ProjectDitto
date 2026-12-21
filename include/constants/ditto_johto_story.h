#ifndef GUARD_CONSTANTS_DITTO_JOHTO_STORY_H
#define GUARD_CONSTANTS_DITTO_JOHTO_STORY_H

// Project Ditto: hand-allocated saved flags and vars for Johto's hand-written story
// scripts. Written by hand; no tool generates this file. The Johto counterpart of
// ditto_kanto_story.h; the brief is docs/ditto/johto_scripting.md.
//
// Crystal's flags that a generated script reads already exist as FLAG_JOHTO_* in
// ditto_johto_flags.h (generated). Use those where one fits. Add a flag here only for
// Crystal story state no generated script uses, state Crystal kept in a scene var, or
// something new to this game.
//
// These flags are taken from the TOP of Johto's 1,024-flag budget, counting down, so they
// never meet the generated ones, which count up from the bottom (391 used). Each story
// area owns a slice of n; add new names inside your own slice only, and keep at least
// 150 flags free between the two for what the importer will still generate.
//
//   shared 0-15 | area 1 16-55 | area 2 56-95 | area 3 96-155 | area 4 156-195
//   area 5 196-225 | area 6 226-275 | area 7 276-315 | area 8 316-355 | area 9 356-395
//   postgame (reserved) 396-440 | groundwork: town map and Fly 441-470, other systems 471-480
//   area 3b (National Park and the Bug-Catching Contest) 481-500

#define JOHTO_STORY_FLAG(n) (DITTO_JOHTO_FLAGS_START + DITTO_JOHTO_FLAGS_BUDGET - 1 - (n))

// Vars: the 96 at DITTO_VARS_START are Kanto's first 32 (0-31) and Johto's 64 (32-95).
//   shared 32-33 | area 1 34-36 | area 2 37-39 | area 3 40-43 | area 4 44-46 | area 5 47-48
//   area 6 49-52 | area 7 53-55 | area 8 56-58 | area 9 59-61 | area 3b 62-63
// The second 32 (added 2026-12-20, Sasha's decision), three more per area and a reserve:
//   area 1 64-66 | area 2 67-69 | area 3 70-72 | area 3b 73-75 | area 4 76-78 | area 5 79-81
//   area 6 82-84 | area 7 85-87 | area 8 88-90 | area 9 91-93 | reserve 94-95 (ask the lead)
// Prefer a flag to a var wherever Crystal used a simple yes/no.
#define JOHTO_STORY_VAR(n) (DITTO_VARS_START + (n))

// ---- Shared by several areas (flags 0-15, vars 32-33). Do not rename. ----
#define FLAG_JOHTO_STORY_GOT_STARTER            JOHTO_STORY_FLAG(0)  // chose a Johto starter in Elm's lab (area 1 sets)
#define FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO       JOHTO_STORY_FLAG(1)  // Route 36's Sudowoodo is gone (area 3 sets; areas 4, 5 read)
#define FLAG_JOHTO_STORY_BEASTS_RELEASED        JOHTO_STORY_FLAG(2)  // Burned Tower: Raikou, Entei and Suicune have fled (area 4 sets; 6, 8, 9 read). They do not roam: see design.md
#define FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED    JOHTO_STORY_FLAG(3)  // Crystal's EVENT_CLEARED_ROCKET_HIDEOUT (area 6 sets; 3, 7 read)
#define FLAG_JOHTO_STORY_ROCKET_TAKEOVER        JOHTO_STORY_FLAG(4)  // Rockets hold Goldenrod and the Radio Tower (area 6 sets with the base; area 7 clears; 3 reads)
#define FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED    JOHTO_STORY_FLAG(5)  // Crystal's EVENT_CLEARED_RADIO_TOWER (area 7 sets; 3, 8, 9 read)
#define FLAG_JOHTO_STORY_GOT_CLEAR_BELL         JOHTO_STORY_FLAG(6)  // the Director's Clear Bell (area 7 sets; 4, 9 read)

#define VAR_JOHTO_STARTER                       JOHTO_STORY_VAR(32)  // 0 none, else the species chosen in Elm's lab (area 1 sets; every rival battle reads)
#define VAR_JOHTO_SUICUNE_CHASE                 JOHTO_STORY_VAR(33)  // Crystal's Suicune sightings: each area writes its own step, area 9 reads

// ---- Area 1: arrival, New Bark to Violet (flags 16-55, vars 34-36) ----

// ---- Area 2: Ruins of Alph, Union Cave, Azalea, Ilex Forest (flags 56-95, vars 37-39) ----

// ---- Area 3: Goldenrod, Day-Care, Sudowoodo (flags 96-155, vars 40-43 and 70-72) ----

// ---- Area 3b: National Park and the Bug-Catching Contest (flags 481-500, vars 62-63 and 73-75) ----

// ---- Area 4: Ecruteak, Burned Tower, Routes 37-39 (flags 156-195, vars 44-46) ----

// ---- Area 5: Olivine, Cianwood, Routes 40-41 (flags 196-225, vars 47-48) ----

// ---- Area 6: Mahogany, Rocket base, Lake of Rage (flags 226-275, vars 49-52) ----

// ---- Area 7: Radio Tower takeover, Goldenrod Underground (flags 276-315, vars 53-55) ----

// ---- Area 8: Ice Path, Blackthorn, Dragon's Den (flags 316-355, vars 56-58) ----

// ---- Area 9: Tin Tower, Whirl Islands, the legendaries (flags 356-395, vars 59-61) ----

// ---- Postgame, reserved (flags 396-440) ----

// ---- Groundwork: town map and Fly (flags 441-470), other systems (471-480) ----

#endif // GUARD_CONSTANTS_DITTO_JOHTO_STORY_H
