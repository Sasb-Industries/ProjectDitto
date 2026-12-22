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
// Flags (481-486 used, 487-500 free)
#define FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON       JOHTO_STORY_FLAG(481) // a caught contest Pokemon is waiting in a PC box (VAR_..._BOX, _SLOT)
#define FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN     JOHTO_STORY_FLAG(482) // the officer holds the SUN STONE (Crystal's EVENT_CONTEST_OFFICER_HAS_SUN_STONE)
#define FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_EVER    JOHTO_STORY_FLAG(483) // ... the EVERSTONE
#define FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SITRUS  JOHTO_STORY_FLAG(484) // ... the SITRUS BERRY (Crystal's GOLD BERRY)
#define FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_ORAN    JOHTO_STORY_FLAG(485) // ... the consolation ORAN BERRY (Crystal's BERRY)
#define FLAG_JOHTO_STORY_GOT_QUICK_CLAW          JOHTO_STORY_FLAG(486) // the National Park teacher gave the QUICK CLAW (Crystal's EVENT_GOT_QUICK_CLAW)
// Once a day: an unused Emerald daily flag, cleared at midnight by ClearDailyFlags (no save space).
#define FLAG_DITTO_BUG_CONTEST_DONE_TODAY          FLAG_UNUSED_0x952
// Vars: 62, 63, 73, 74, 75 (all used)
#define VAR_JOHTO_BUG_CONTEST_STEPS                JOHTO_STORY_VAR(62)   // steps left in the running contest
#define VAR_JOHTO_BUG_CONTEST_BOX                  JOHTO_STORY_VAR(63)   // PC box of the kept contest Pokemon
#define VAR_JOHTO_BUG_CONTEST_SLOT                 JOHTO_STORY_VAR(73)   // its slot in that box
#define VAR_JOHTO_BUG_CONTEST_SCORE                JOHTO_STORY_VAR(74)   // its Crystal contest score
#define VAR_JOHTO_BUG_CONTEST_PHASE                JOHTO_STORY_VAR(75)   // BUG_CONTEST_PHASE_*
#define BUG_CONTEST_PHASE_NONE     0
#define BUG_CONTEST_PHASE_RUNNING  1   // the contest is on: the first Pokemon only, PARK BALLS in the bag
#define BUG_CONTEST_PHASE_RESULTS  2   // it is over; the judging plays when the Route 36 gate loads

// ---- Area 4: Ecruteak, Burned Tower, Routes 37-39 (flags 156-195, vars 44-46) ----

// ---- Area 5: Olivine, Cianwood, Routes 40-41 (flags 196-225, vars 47-48 and 79-81) ----
// Flags (196-210 used, 211-225 free)
#define FLAG_JOHTO_STORY_JASMINE_EXPLAINED_AMPHY    JOHTO_STORY_FLAG(196) // Crystal's EVENT_JASMINE_EXPLAINED_AMPHYS_SICKNESS
#define FLAG_JOHTO_STORY_GOT_SECRET_POTION          JOHTO_STORY_FLAG(197) // the Cianwood Pharmacy gave the SECRETPOTION (EVENT_GOT_SECRETPOTION_FROM_PHARMACY)
#define FLAG_JOHTO_STORY_AMPHY_CURED                JOHTO_STORY_FLAG(198) // Crystal's EVENT_JASMINE_RETURNED_TO_GYM: Jasmine is back in her gym
#define FLAG_JOHTO_STORY_GOT_TM23_IRON_TAIL         JOHTO_STORY_FLAG(199) // Jasmine's TM
#define FLAG_JOHTO_STORY_GOT_TM53_DYNAMICPUNCH      JOHTO_STORY_FLAG(200) // Chuck's TM
#define FLAG_JOHTO_STORY_FOUGHT_EUSINE              JOHTO_STORY_FLAG(201) // Cianwood: Eusine's battle after the Suicune scene
#define FLAG_JOHTO_STORY_GOT_FLY_SUBSTITUTE         JOHTO_STORY_FLAG(202) // Chuck's wife's gift (Crystal: HM02 Fly; substitute)
#define FLAG_JOHTO_STORY_GOT_STRENGTH_SUBSTITUTE    JOHTO_STORY_FLAG(203) // the Olivine Cafe sailor's gift (Crystal: HM04 Strength; substitute)
#define FLAG_JOHTO_STORY_GOT_GOOD_ROD_GIFT          JOHTO_STORY_FLAG(204) // the Olivine Good Rod guru's gift (the rod, or a substitute)
#define FLAG_JOHTO_STORY_GOT_SILVER_WING            JOHTO_STORY_FLAG(205) // the Silver Wing (new: the Lugia house's lass gives it)
#define FLAG_JOHTO_STORY_GOT_SHUCKLE                JOHTO_STORY_FLAG(206) // Crystal's EVENT_GOT_SHUCKIE
#define FLAG_JOHTO_STORY_MANIA_DONE                 JOHTO_STORY_FLAG(207) // EVENT_MANIA_TOOK_SHUCKIE_OR_LET_YOU_KEEP_HIM
#define FLAG_JOHTO_STORY_MET_MONICA                 JOHTO_STORY_FLAG(208) // Route 40: Monica of Monday has been met
#define FLAG_JOHTO_STORY_GOT_SHARP_BEAK             JOHTO_STORY_FLAG(209) // Monica's gift
#define FLAG_JOHTO_STORY_TIM_TRADE_DONE             JOHTO_STORY_FLAG(210) // Olivine: Tim's trade (Krabby for Voltorb)
// Mania's Shuckle "was given today" is a daily flag (an unused one, cleared each day like Crystal's ENGINE_GOT_SHUCKIE_TODAY)
#define FLAG_DITTO_GOT_SHUCKIE_TODAY                FLAG_UNUSED_0x95E
// Results of special DittoManiaCheckShuckle (Crystal's SHUCKIE_* constants)
#define SHUCKIE_WRONG_MON  0
#define SHUCKIE_REFUSED    1
#define SHUCKIE_HAPPY      2
#define SHUCKIE_FAINTED    3
#define SHUCKIE_RETURNED   4
// Vars: 47 and 48 are the two scenes; 79-81 are free.
#define VAR_JOHTO_OLIVINE_RIVAL_SCENE               JOHTO_STORY_VAR(47)  // Olivine City rival: 0 waiting at (13,12)/(13,13), 1 seen
#define VAR_JOHTO_CIANWOOD_SCENE                    JOHTO_STORY_VAR(48)  // Cianwood Suicune and Eusine: 0 not yet, 1 armed (the Burned Tower or Route 36 sets it), 2 done

// ---- Area 6: Mahogany, Rocket base, Lake of Rage (flags 226-275, vars 49-52) ----

// ---- Area 7: Radio Tower takeover, Goldenrod Underground (flags 276-315, vars 53-55) ----

// ---- Area 8: Ice Path, Blackthorn, Dragon's Den (flags 316-355, vars 56-58) ----

// ---- Area 9: Tin Tower, Whirl Islands, the legendaries (flags 356-395, vars 59-61) ----

// ---- Postgame, reserved (flags 396-440) ----

// ---- Groundwork: town map and Fly (flags 441-470), other systems (471-480) ----
// Fly: set on entering the town's map (DittoSetVisitedFlagForCurrentMap in region_map.c, called on every
// map load; Silver Cave's is the outdoor map in front of the cave). 441-451 are used, 452-470 are free.
#define FLAG_JOHTO_VISITED_NEW_BARK_TOWN      JOHTO_STORY_FLAG(441)
#define FLAG_JOHTO_VISITED_CHERRYGROVE_CITY   JOHTO_STORY_FLAG(442)
#define FLAG_JOHTO_VISITED_VIOLET_CITY        JOHTO_STORY_FLAG(443)
#define FLAG_JOHTO_VISITED_AZALEA_TOWN        JOHTO_STORY_FLAG(444)
#define FLAG_JOHTO_VISITED_GOLDENROD_CITY     JOHTO_STORY_FLAG(445)
#define FLAG_JOHTO_VISITED_ECRUTEAK_CITY      JOHTO_STORY_FLAG(446)
#define FLAG_JOHTO_VISITED_OLIVINE_CITY       JOHTO_STORY_FLAG(447)
#define FLAG_JOHTO_VISITED_CIANWOOD_CITY      JOHTO_STORY_FLAG(448)
#define FLAG_JOHTO_VISITED_MAHOGANY_TOWN      JOHTO_STORY_FLAG(449)
#define FLAG_JOHTO_VISITED_BLACKTHORN_CITY    JOHTO_STORY_FLAG(450)
#define FLAG_JOHTO_VISITED_SILVER_CAVE        JOHTO_STORY_FLAG(451)

#endif // GUARD_CONSTANTS_DITTO_JOHTO_STORY_H
