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
// VAR_JOHTO_STARTER (shared, above) holds the BASE species of the ball chosen (CHIKORITA, CYNDAQUIL or TOTODILE),
// not the level-40 middle form that was given. Every later rival battle reads it.
//   0 nothing yet | 1 Elm has greeted the player (cannot leave the lab) | 2 starter taken (aide's Potion pending)
//   3 on the errand to MR.POKEMON | 4 MYSTERY EGG in hand, the theft is news (cop scene pending in the lab)
//   5 cop scene seen | 6 EGG handed to Elm (aide's POKe BALLS pending; Route 30 open) | 7 aide's balls given
#define VAR_JOHTO_A1_PROGRESS                   JOHTO_STORY_VAR(34)
#define FLAG_JOHTO_A1_ARRIVED                   JOHTO_STORY_FLAG(16)  // first arrival in Johto: the house in New Bark is the respawn
#define FLAG_JOHTO_A1_BEAT_CHERRYGROVE_RIVAL    JOHTO_STORY_FLAG(17)  // SILVER's first battle (Crystal's scene SCENE_CHERRYGROVECITY_MEET_RIVAL done)
#define FLAG_JOHTO_A1_GOT_MYSTERY_EGG           JOHTO_STORY_FLAG(18)  // Crystal EVENT_GOT_MYSTERY_EGG_FROM_MR_POKEMON
#define FLAG_JOHTO_A1_GAVE_EGG_TO_ELM           JOHTO_STORY_FLAG(19)  // Crystal EVENT_GAVE_MYSTERY_EGG_TO_ELM
#define FLAG_JOHTO_A1_GOT_TOGEPI_EGG            JOHTO_STORY_FLAG(20)  // Crystal EVENT_GOT_TOGEPI_EGG_FROM_ELMS_AIDE
#define FLAG_JOHTO_A1_REFUSED_TOGEPI_EGG        JOHTO_STORY_FLAG(21)  // Crystal EVENT_REFUSED_TO_TAKE_EGG_FROM_ELMS_AIDE
#define FLAG_JOHTO_A1_GOT_MYSTIC_WATER          JOHTO_STORY_FLAG(22)  // Cherrygrove's old man
#define FLAG_JOHTO_A1_GOT_MAP_CARD              JOHTO_STORY_FLAG(23)  // the Guide Gent's tour done (and his gift)
#define FLAG_JOHTO_A1_GOT_FLASH_GIFT            JOHTO_STORY_FLAG(24)  // Sage Li's substitute reward
#define FLAG_JOHTO_A1_SEEN_SPROUT_RIVAL         JOHTO_STORY_FLAG(25)  // SILVER on Sprout Tower 3F
#define FLAG_JOHTO_A1_GOT_TM51                  JOHTO_STORY_FLAG(26)  // Falkner's TM (separate so a full bag can retry)
#define FLAG_JOHTO_A1_GOT_RED_SCALE_GIFT        JOHTO_STORY_FLAG(27)  // Mr. Pokemon's Red Scale swap, and Oak's gift
#define FLAG_JOHTO_A1_GOT_NIGHTMARE_TM          JOHTO_STORY_FLAG(28)  // Route 31 mail recipient
#define FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER       JOHTO_STORY_FLAG(30)  // the Route 27 fisher's first-step speech
#define FLAG_JOHTO_A1_GOT_SANDSTORM_TM          JOHTO_STORY_FLAG(31)  // Route 27 house: TM37 given
#define FLAG_JOHTO_A1_GOT_PINK_BOW              JOHTO_STORY_FLAG(32)  // Tuscany's gift (SILK SCARF for the Gen 2 PINK BOW)
#define FLAG_JOHTO_A1_MET_TUSCANY               JOHTO_STORY_FLAG(33)
#define FLAG_JOHTO_A1_GOT_BERRY                 JOHTO_STORY_FLAG(34)  // Route 30 berry house
#define FLAG_JOHTO_A1_KYLE_TRADE_DONE           JOHTO_STORY_FLAG(35)  // Kyle's Onix-for-Bellsprout trade
#define FLAG_JOHTO_A1_MET_RELATIVE              JOHTO_STORY_FLAG(29)  // the relative in the New Bark house has welcomed the player

// ---- Area 2: Ruins of Alph, Union Cave, Azalea, Ilex Forest (flags 56-95, vars 37-39 and 67-69) ----
#define FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED     JOHTO_STORY_FLAG(56)  // Crystal EVENT_CLEARED_SLOWPOKE_WELL: Kurt's rescued, the Rockets are gone
#define FLAG_JOHTO_A2_AZALEA_RIVAL_PENDING      JOHTO_STORY_FLAG(57)  // SILVER waits at Azalea's west edge (Crystal's SCENE_AZALEATOWN_RIVAL_BATTLE); cleared after the fight
#define FLAG_JOHTO_A2_HERDED_FARFETCHD          JOHTO_STORY_FLAG(58)  // Crystal EVENT_HERDED_FARFETCHD: also the hide flag of Ilex Forest's path blocker
#define FLAG_JOHTO_A2_GOT_CUT_GIFT              JOHTO_STORY_FLAG(59)  // Crystal EVENT_GOT_HM01_CUT: the Charcoal Master's substitute reward is taken
#define FLAG_JOHTO_A2_GOT_CHARCOAL              JOHTO_STORY_FLAG(60)  // the Charcoal Kiln apprentice's CHARCOAL
#define FLAG_JOHTO_A2_GOT_HEADBUTT              JOHTO_STORY_FLAG(61)  // Crystal EVENT_GOT_TM02_HEADBUTT (here TM56)
#define FLAG_JOHTO_A2_GOT_MIRACLE_SEED          JOHTO_STORY_FLAG(62)  // Route 32 cooltrainer
#define FLAG_JOHTO_A2_GOT_ROAR                  JOHTO_STORY_FLAG(63)  // Route 32 Roar TM guy (TM05)
#define FLAG_JOHTO_A2_GOT_POISON_BARB           JOHTO_STORY_FLAG(64)  // Frieda of Friday
#define FLAG_JOHTO_A2_MET_FRIEDA                JOHTO_STORY_FLAG(65)
#define FLAG_JOHTO_A2_GOT_OLD_ROD_GIFT          JOHTO_STORY_FLAG(66)  // Route 32 fishing guru (a substitute if the player owns an Old Rod)
#define FLAG_JOHTO_A2_GOT_KINGS_ROCK            JOHTO_STORY_FLAG(67)  // Slowpoke Well B2F gym guide
#define FLAG_JOHTO_A2_KURT_GAVE_LURE_BALL       JOHTO_STORY_FLAG(68)  // Kurt's thank-you after the Well
#define FLAG_JOHTO_A2_SLOWPOKETAIL_OFFERED      JOHTO_STORY_FLAG(69)  // Route 32 salesman's trigger at (7, 71) has fired once
#define FLAG_JOHTO_A2_GOT_FURY_CUTTER           JOHTO_STORY_FLAG(70)  // Bugsy's TM52 (separate so a full bag can retry)
#define FLAG_JOHTO_A2_GOT_UNOWN_DEX             JOHTO_STORY_FLAG(71)  // the scientist's Unown Dex scene is done
#define FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE       JOHTO_STORY_FLAG(72)  // Ruins of Alph sliding-tile puzzles, one per chamber
#define FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE      JOHTO_STORY_FLAG(73)
#define FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE     JOHTO_STORY_FLAG(74)
#define FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE  JOHTO_STORY_FLAG(75)
#define FLAG_JOHTO_A2_MET_RUINS_SCIENTIST       JOHTO_STORY_FLAG(76)  // talked to the scientist outside the Ruins
#define FLAG_JOHTO_A2_MADE_UNOWN_APPEAR         JOHTO_STORY_FLAG(77)  // Crystal EVENT_MADE_UNOWN_APPEAR_IN_RUINS: the Inner Chamber scene is done
#define FLAG_JOHTO_A2_TALKED_TO_RUINS_COWARD    JOHTO_STORY_FLAG(78)  // Crystal EVENT_TALKED_TO_RUINS_COWARD (the tourist fisherman outside)
#define FLAG_JOHTO_A2_OPENED_HO_OH_WALL         JOHTO_STORY_FLAG(79)  // Crystal EVENT_WALL_OPENED_IN_*_CHAMBER
#define FLAG_JOHTO_A2_OPENED_KABUTO_WALL        JOHTO_STORY_FLAG(80)
#define FLAG_JOHTO_A2_OPENED_OMANYTE_WALL       JOHTO_STORY_FLAG(81)
#define FLAG_JOHTO_A2_OPENED_AERODACTYL_WALL    JOHTO_STORY_FLAG(82)
#define FLAG_JOHTO_A2_GOT_SWEET_SCENT_GIFT      JOHTO_STORY_FLAG(83)  // Route 34 gate teacher (TM60 Sweet Scent)
#define FLAG_JOHTO_A2_SAW_KABUTO_WALL_OPEN      JOHTO_STORY_FLAG(84)  // Kabuto chamber: the wall's opening has been shown
// Reads area 1's Togepi-egg flag (FLAG_JOHTO_A1_GOT_TOGEPI_EGG, JOHTO_STORY_FLAG(20)) by value, so this area builds before area 1 merges.
#define FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG   JOHTO_STORY_FLAG(20)
// A daily flag (Emerald's DAILY_FLAGS block, cleared when the in-game day changes; costs no save space):
// Crystal's ENGINE_UNION_CAVE_LAPRAS, the Friday Lapras was met today.
#define FLAG_DAILY_JOHTO_A2_UNION_CAVE_LAPRAS   (DAILY_FLAGS_START + 0x35)  // FLAG_UNUSED_0x955
#define VAR_JOHTO_A2_AZALEA_SCENE               JOHTO_STORY_VAR(38)  // 0 nothing, 1 SILVER waits at Azalea's west edge (set when the Well is cleared), 2 fought
#define VAR_JOHTO_A2_RUINS_SCENE                JOHTO_STORY_VAR(39)  // 1: the scientist has led the player to the Research Center (its Unown Dex scene is due), 0 otherwise
#define VAR_JOHTO_A2_FARFETCHD_POS              JOHTO_STORY_VAR(37)  // Crystal wFarfetchdPosition: 1-10 (0: not placed yet)

// ---- Area 3: Goldenrod, Day-Care, Sudowoodo (flags 96-155, vars 40-43 and 70-72) ----
// Whitney's gym.
#define FLAG_JOHTO_STORY_GOT_TM45_ATTRACT         JOHTO_STORY_FLAG(96)   // Whitney's TM45 given
#define VAR_JOHTO_WHITNEY_SCENE                   JOHTO_STORY_VAR(40)    // 1 = Whitney is crying after the battle (cleared by the (8,5) trigger)
// Floria, the SquirtBottle and Route 36.
#define FLAG_JOHTO_STORY_MET_FLORIA               JOHTO_STORY_FLAG(97)   // Crystal's EVENT_MET_FLORIA (talked to her on Route 36)
#define FLAG_JOHTO_STORY_TALKED_TO_FLORIA_SHOP    JOHTO_STORY_FLAG(98)   // EVENT_TALKED_TO_FLORIA_AT_FLOWER_SHOP
#define FLAG_JOHTO_STORY_GOT_SQUIRT_BOTTLE        JOHTO_STORY_FLAG(99)   // the teacher's SquirtBottle given
#define FLAG_JOHTO_STORY_GOT_ROUTE_36_GIFT        JOHTO_STORY_FLAG(100)  // the Rock Smash man's substitute gift
#define FLAG_JOHTO_STORY_MET_ARTHUR               JOHTO_STORY_FLAG(101)  // Arthur of Thursday
#define FLAG_JOHTO_STORY_GOT_HARD_STONE           JOHTO_STORY_FLAG(102)
#define FLAG_JOHTO_STORY_GOT_KENYA               JOHTO_STORY_FLAG(104)  // Randy's mail-carrying Spearow taken (Route 35 gate)
#define FLAG_JOHTO_STORY_GAVE_KENYA              JOHTO_STORY_FLAG(105)  // delivered on Route 31: area 1 sets this when it scripts the sleeper
#define FLAG_JOHTO_STORY_GOT_HP_UP_FROM_RANDY    JOHTO_STORY_FLAG(106)
#define FLAG_JOHTO_STORY_TRADED_WITH_MIKE        JOHTO_STORY_FLAG(107)  // Goldenrod 5F: Abra for Machop done
#define FLAG_JOHTO_STORY_GOT_TM27_RETURN         JOHTO_STORY_FLAG(108)  // today's Return/Frustration TM from the 5F lady (cleared on any non-Sunday visit)
#define FLAG_JOHTO_STORY_GOT_BIKE_FROM_SHOP      JOHTO_STORY_FLAG(109)
#define FLAG_JOHTO_STORY_GOT_ODD_EGG             JOHTO_STORY_FLAG(103)  // the Day-Care man's ODD EGG given
#define FLAG_JOHTO_STORY_GOT_SOFT_SAND_FROM_KATE JOHTO_STORY_FLAG(110) // Route 34: KATE's SOFT SAND
// Suicune on Route 36: VAR_JOHTO_SUICUNE_CHASE steps. Crystal's order is Route 42, Route 36, Cianwood, Tin Tower.
// Agreed steps: 1 = beasts released (area 4), 2 = seen at Cianwood (area 5), 3 = seen on Route 42 (area 6, which
// then clears FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36), 4 = seen on Route 36 (area 3).
#define JOHTO_SUICUNE_SEEN_ON_ROUTE_42            3   // area 6 writes this; area 3's Route 36 trigger waits for it
#define JOHTO_SUICUNE_SEEN_ON_ROUTE_36            4   // area 3 writes this

// Goldenrod's coin move tutor has taught today (a daily flag, as Crystal's ENGINE_DAILY_MOVE_TUTOR).
#define FLAG_DITTO_COIN_TUTOR_TAUGHT_TODAY        FLAG_UNUSED_0x954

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
#define VAR_JOHTO_BUG_CONTEST_CATCH                JOHTO_STORY_VAR(63)   // PC position of the kept Pokemon: box * IN_BOX_COUNT + slot
#define VAR_JOHTO_BUG_CONTEST_ENTRANT              JOHTO_STORY_VAR(73)   // low half of the competing Pokemon's personality
#define VAR_JOHTO_BUG_CONTEST_SCORE                JOHTO_STORY_VAR(74)   // its Crystal contest score
#define VAR_JOHTO_BUG_CONTEST_PHASE                JOHTO_STORY_VAR(75)   // BUG_CONTEST_PHASE_*
#define BUG_CONTEST_PHASE_NONE     0
#define BUG_CONTEST_PHASE_RUNNING  1   // the contest is on: the first Pokemon only, PARK BALLS in the bag
#define BUG_CONTEST_PHASE_RESULTS  2   // it is over; the judging plays when the Route 36 gate loads

// ---- Area 4: Ecruteak, Burned Tower, Routes 37-39 (flags 156-195, vars 44-46) ----
// Flags (156-170 used, 171-195 free). Vars 44-46 and 76-78 are all used.
#define FLAG_JOHTO_STORY_BURNED_TOWER_HOLE       JOHTO_STORY_FLAG(156) // Crystal's EVENT_HOLE_IN_BURNED_TOWER: the hole in 1F is open
#define FLAG_JOHTO_STORY_MET_EUSINE              JOHTO_STORY_FLAG(157) // Eusine introduced himself in the Burned Tower (area 4 sets; Eusine's later scenes read)
#define FLAG_JOHTO_STORY_GOT_TM30_SHADOW_BALL    JOHTO_STORY_FLAG(158) // Morty's TM
#define FLAG_JOHTO_STORY_GOT_EEVEE               JOHTO_STORY_FLAG(159) // Bill's Eevee (Crystal's EVENT_GOT_EEVEE)
#define FLAG_JOHTO_STORY_GOT_ITEMFINDER_GIFT     JOHTO_STORY_FLAG(160) // the Itemfinder man's gift (the Itemfinder, or a substitute if the player owns one)
#define FLAG_JOHTO_STORY_GOT_SURF_SUBSTITUTE     JOHTO_STORY_FLAG(161) // the Dance Theater old man's gift (Crystal: HM03 Surf; substitute)
#define FLAG_JOHTO_STORY_HEALED_MOOMOO           JOHTO_STORY_FLAG(162) // Crystal's EVENT_HEALED_MOOMOO: the MILTANK ate seven berries
#define FLAG_JOHTO_STORY_TALKED_TO_FARMER        JOHTO_STORY_FLAG(163) // EVENT_TALKED_TO_FARMER_ABOUT_MOOMOO
#define FLAG_JOHTO_STORY_GOT_SNORE_SUBSTITUTE    JOHTO_STORY_FLAG(164) // the farmer's wife's gift (Crystal: TM13 Snore; substitute)
#define FLAG_JOHTO_STORY_MET_SUNNY               JOHTO_STORY_FLAG(165) // EVENT_MET_SUNNY_OF_SUNDAY
#define FLAG_JOHTO_STORY_GOT_MAGNET              JOHTO_STORY_FLAG(166) // EVENT_GOT_MAGNET_FROM_SUNNY
#define FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE     JOHTO_STORY_FLAG(167) // EVENT_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER: the Wise Trio let the player through
#define FLAG_JOHTO_STORY_FOUGHT_SUICUNE          JOHTO_STORY_FLAG(168) // Crystal's EVENT_FOUGHT_SUICUNE (area 9 sets at the Tin Tower; the sages and the trio stop blocking)
#define FLAG_JOHTO_STORY_SAGE_HEARD_BELL         JOHTO_STORY_FLAG(169) // the sage at the Tin Tower entrance heard the Clear Bell and stands aside
#define FLAG_JOHTO_STORY_BILL_SCENE_DONE         JOHTO_STORY_FLAG(170) // Bill's Time Capsule scene in the Ecruteak Pokemon Center has played
// Vars
#define VAR_JOHTO_BURNED_TOWER_SCENE             JOHTO_STORY_VAR(44)  // Burned Tower 1F: 0 Eusine's introduction pending, 1 the rival's trigger armed, 2 done
#define VAR_JOHTO_RELEASE_SCENE                  JOHTO_STORY_VAR(45)  // Burned Tower B1F: 0 the beasts have not been released, 1 done
#define VAR_JOHTO_WISE_TRIO_SCENE                JOHTO_STORY_VAR(46)  // Wise Trio's Room (7,4): 0 blocks the way to the Tin Tower, 1 passage allowed
#define VAR_JOHTO_TIN_TOWER_SAGE_SCENE           JOHTO_STORY_VAR(76)  // Tin Tower entrance (4,7)/(5,7): 0 the sage steps into the player's way, 1 the way is open
#define VAR_JOHTO_MOOMOO_BERRIES                 JOHTO_STORY_VAR(77)  // Crystal's wMooMooBerries: berries fed to the sick MILTANK (seven heal her)
#define VAR_JOHTO_GYM_SCENE                      JOHTO_STORY_VAR(78)  // Ecruteak Gym: 0 forced out until the beasts are released (not used as a var scene: see EcruteakGym), reserved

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

// ---- Area 6: Mahogany, Rocket base, Lake of Rage (flags 226-275, vars 49-52 and 82-84) ----
// Flags 226-271 and 4 spare (272-275). Crystal's own names are in the comments.
#define FLAG_JOHTO_A6_LANCE_REFUSED           JOHTO_STORY_FLAG(226) // EVENT_REFUSED_TO_HELP_LANCE_AT_LAKE_OF_RAGE
#define FLAG_JOHTO_A6_LANCE_AGREED            JOHTO_STORY_FLAG(227) // EVENT_DECIDED_TO_HELP_LANCE
#define FLAG_JOHTO_A6_STAIRS_UNCOVERED        JOHTO_STORY_FLAG(228) // EVENT_UNCOVERED_STAIRCASE_IN_MAHOGANY_MART
#define FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN   JOHTO_STORY_FLAG(229) // EVENT_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER
#define FLAG_JOHTO_A6_LEARNED_HAIL_GIOVANNI   JOHTO_STORY_FLAG(230) // the Murkrow's password
#define FLAG_JOHTO_A6_OFFICE_DOOR_OPEN        JOHTO_STORY_FLAG(231) // EVENT_OPENED_DOOR_TO_GIOVANNIS_OFFICE
#define FLAG_JOHTO_A6_LEARNED_SLOWPOKETAIL    JOHTO_STORY_FLAG(232)
#define FLAG_JOHTO_A6_LEARNED_RATICATE_TAIL   JOHTO_STORY_FLAG(233)
#define FLAG_JOHTO_A6_CAMERAS_OFF             JOHTO_STORY_FLAG(234) // EVENT_TURNED_OFF_SECURITY_CAMERAS
#define FLAG_JOHTO_A6_CAMERA_1                JOHTO_STORY_FLAG(235) // EVENT_SECURITY_CAMERA_1..5: this camera's grunts have been beaten
#define FLAG_JOHTO_A6_CAMERA_2                JOHTO_STORY_FLAG(236)
#define FLAG_JOHTO_A6_CAMERA_3                JOHTO_STORY_FLAG(237)
#define FLAG_JOHTO_A6_CAMERA_4                JOHTO_STORY_FLAG(238)
#define FLAG_JOHTO_A6_CAMERA_5                JOHTO_STORY_FLAG(239)
#define FLAG_JOHTO_A6_MET_WESLEY              JOHTO_STORY_FLAG(240)
#define FLAG_JOHTO_A6_GOT_BLACK_BELT          JOHTO_STORY_FLAG(241) // Wesley's gift
#define FLAG_JOHTO_A6_GOT_HIDDEN_POWER        JOHTO_STORY_FLAG(242)
#define FLAG_JOHTO_A6_GOT_SLUDGE_BOMB         JOHTO_STORY_FLAG(243) // substitute TM, see the script
#define FLAG_JOHTO_A6_GOT_TYROGUE             JOHTO_STORY_FLAG(244)
#define FLAG_JOHTO_A6_MAGIKARP_EXPLAINED      JOHTO_STORY_FLAG(245)
#define FLAG_JOHTO_A6_MAGIKARP_ASKED          JOHTO_STORY_FLAG(246)
#define FLAG_JOHTO_A6_MAGIKARP_PRIZE_WAITING  JOHTO_STORY_FLAG(247) // EVENT_LAKE_OF_RAGE_ELIXIR_ON_STANDBY
#define FLAG_JOHTO_A6_GOT_ICY_WIND            JOHTO_STORY_FLAG(248)
#define FLAG_JOHTO_A6_LANCE_HEALED_PLAYER     JOHTO_STORY_FLAG(249)
#define FLAG_JOHTO_A6_TRAP_1              JOHTO_STORY_FLAG(250) // EVENT_EXPLODING_TRAP_1..22 are flags 250..271 in order: that trap has gone off
#define FLAG_JOHTO_A6_TRAP_2              JOHTO_STORY_FLAG(251)
#define FLAG_JOHTO_A6_TRAP_3              JOHTO_STORY_FLAG(252)
#define FLAG_JOHTO_A6_TRAP_4              JOHTO_STORY_FLAG(253)
#define FLAG_JOHTO_A6_TRAP_5              JOHTO_STORY_FLAG(254)
#define FLAG_JOHTO_A6_TRAP_6              JOHTO_STORY_FLAG(255)
#define FLAG_JOHTO_A6_TRAP_7              JOHTO_STORY_FLAG(256)
#define FLAG_JOHTO_A6_TRAP_8              JOHTO_STORY_FLAG(257)
#define FLAG_JOHTO_A6_TRAP_9              JOHTO_STORY_FLAG(258)
#define FLAG_JOHTO_A6_TRAP_10             JOHTO_STORY_FLAG(259)
#define FLAG_JOHTO_A6_TRAP_11             JOHTO_STORY_FLAG(260)
#define FLAG_JOHTO_A6_TRAP_12             JOHTO_STORY_FLAG(261)
#define FLAG_JOHTO_A6_TRAP_13             JOHTO_STORY_FLAG(262)
#define FLAG_JOHTO_A6_TRAP_14             JOHTO_STORY_FLAG(263)
#define FLAG_JOHTO_A6_TRAP_15             JOHTO_STORY_FLAG(264)
#define FLAG_JOHTO_A6_TRAP_16             JOHTO_STORY_FLAG(265)
#define FLAG_JOHTO_A6_TRAP_17             JOHTO_STORY_FLAG(266)
#define FLAG_JOHTO_A6_TRAP_18             JOHTO_STORY_FLAG(267)
#define FLAG_JOHTO_A6_TRAP_19             JOHTO_STORY_FLAG(268)
#define FLAG_JOHTO_A6_TRAP_20             JOHTO_STORY_FLAG(269)
#define FLAG_JOHTO_A6_TRAP_21             JOHTO_STORY_FLAG(270)
#define FLAG_JOHTO_A6_TRAP_22             JOHTO_STORY_FLAG(271)
#define FLAG_JOHTO_A6_SUICUNE_SEEN_42         JOHTO_STORY_FLAG(272) // the Route 42 sighting happened

#define VAR_JOHTO_A6_B2F_SCENE                JOHTO_STORY_VAR(49) // Rocket base B2F: 0 Lance heals, 1 executive, 2 electrodes, 3 done
#define VAR_JOHTO_A6_B3F_SCENE                JOHTO_STORY_VAR(50) // B3F: 0 Lance and the passwords, 1 rival, 2 executive, 3 done
#define VAR_JOHTO_A6_MART_SCENE               JOHTO_STORY_VAR(51) // Mahogany Mart: 1 Lance uncovers the stairs
#define VAR_JOHTO_A6_ROUTE43_TOLL             JOHTO_STORY_VAR(52) // Route 43 gate: 0 the toll is due, 1 paid for this visit
#define VAR_JOHTO_A6_TOWN_SCENE               JOHTO_STORY_VAR(83) // Mahogany Town: 0 the merchant stops you, 1 he is gone (area 7 sets it when the Rockets take the Radio Tower)
#define VAR_JOHTO_A6_B1F_SCENE                JOHTO_STORY_VAR(84) // Rocket base B1F: gates the camera and trap triggers; always 0 (Crystal's SCENE_..._TRAPS)
#define VAR_JOHTO_MAGIKARP_RECORD             JOHTO_STORY_VAR(82) // longest Magikarp shown to the Lake of Rage guru (feet*100 + hundredths)

// ---- Area 7: Radio Tower takeover, Goldenrod Underground (flags 276-315, vars 53-55) ----
#define FLAG_JOHTO_A7_BEAT_FAKE_DIRECTOR              JOHTO_STORY_FLAG(276)  // the impostor is beaten and gave the BASEMENT KEY
#define FLAG_JOHTO_A7_USED_BASEMENT_KEY               JOHTO_STORY_FLAG(277)  // the Underground's basement door is open
#define FLAG_JOHTO_A7_GOT_CARD_KEY                    JOHTO_STORY_FLAG(278)  // the real Director gave the CARD KEY
#define FLAG_JOHTO_A7_USED_CARD_KEY                   JOHTO_STORY_FLAG(279)  // the Radio Tower 3F shutter is open
#define FLAG_JOHTO_A7_GOT_SUNNY_DAY                   JOHTO_STORY_FLAG(280)  // 3F woman's TM
#define FLAG_JOHTO_A7_GOT_PINK_BOW                    JOHTO_STORY_FLAG(281)  // DJ Mary's gift (SILK SCARF)
#define FLAG_JOHTO_A7_SWITCH_1                        JOHTO_STORY_FLAG(285)  // Underground switch is on
#define FLAG_JOHTO_A7_SWITCH_2                        JOHTO_STORY_FLAG(286)  // Underground switch is on
#define FLAG_JOHTO_A7_SWITCH_3                        JOHTO_STORY_FLAG(287)  // Underground switch is on
#define FLAG_JOHTO_A7_EMERGENCY_SWITCH                JOHTO_STORY_FLAG(288)  // Underground switch is on
#define FLAG_JOHTO_A7_SHUTTER_4                       JOHTO_STORY_FLAG(289)  // Crystal's EVENT_SWITCH_4: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_5                       JOHTO_STORY_FLAG(290)  // Crystal's EVENT_SWITCH_5: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_6                       JOHTO_STORY_FLAG(291)  // Crystal's EVENT_SWITCH_6: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_7                       JOHTO_STORY_FLAG(292)  // Crystal's EVENT_SWITCH_7: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_8                       JOHTO_STORY_FLAG(293)  // Crystal's EVENT_SWITCH_8: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_9                       JOHTO_STORY_FLAG(294)  // Crystal's EVENT_SWITCH_9: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_10                      JOHTO_STORY_FLAG(295)  // Crystal's EVENT_SWITCH_10: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_11                      JOHTO_STORY_FLAG(296)  // Crystal's EVENT_SWITCH_11: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_12                      JOHTO_STORY_FLAG(297)  // Crystal's EVENT_SWITCH_12: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_13                      JOHTO_STORY_FLAG(298)  // Crystal's EVENT_SWITCH_13: that pair of shutters is moved
#define FLAG_JOHTO_A7_SHUTTER_14                      JOHTO_STORY_FLAG(299)  // Crystal's EVENT_SWITCH_14: that pair of shutters is moved
#define VAR_JOHTO_A7_SWITCH_POSITION                 JOHTO_STORY_VAR(53) // Crystal's wUndergroundSwitchPositions, 0-255
#define VAR_JOHTO_A7_TOWER_SCENE                     JOHTO_STORY_VAR(54) // RadioTower5F: 0 fake director, 1 Rocket boss, 2 done
#define VAR_JOHTO_A7_UNDERGROUND_RIVAL               JOHTO_STORY_VAR(55) // 0 SILVER waits in the switch room, 1 beaten
#define VAR_JOHTO_A7_LUCKY_WEEK                      JOHTO_STORY_VAR(85) // week + 1 of the last Lucky Number prize
// Daily flags (cleared by ClearDailyFlags), as area 5's Shuckle flag.
#define FLAG_DITTO_GOT_HAIRCUT_TODAY                 FLAG_UNUSED_0x95C
#define FLAG_DITTO_BARGAIN_SHOP_CLOSED               FLAG_UNUSED_0x95D

// ---- Area 8: Ice Path, Blackthorn, Dragon's Den (flags 316-355, vars 56-58) ----
#define FLAG_JOHTO_A8_BEAT_CLAIR             JOHTO_STORY_FLAG(316) // Crystal's EVENT_BEAT_CLAIR (the badge comes later, in the Dragon Shrine)
#define FLAG_JOHTO_A8_GOT_TM55               JOHTO_STORY_FLAG(317) // Clair's DragonBreath TM
#define FLAG_JOHTO_A8_GOT_BLACKGLASSES       JOHTO_STORY_FLAG(318)
#define FLAG_JOHTO_A8_ITEM_ICE_1F_SUB        JOHTO_STORY_FLAG(319) // the ball where Crystal keeps HM Waterfall
#define FLAG_JOHTO_A8_ITEM_ICE_B2F_TM_REST   JOHTO_STORY_FLAG(320)
#define FLAG_JOHTO_A8_ITEM_DARK_CAVE_SUB     JOHTO_STORY_FLAG(321) // the ball where Crystal keeps TM Snore
#define FLAG_JOHTO_A8_MET_SANTOS             JOHTO_STORY_FLAG(322)
#define FLAG_JOHTO_A8_GOT_SPELL_TAG          JOHTO_STORY_FLAG(323)
#define FLAG_JOHTO_A8_GOT_DRATINI            JOHTO_STORY_FLAG(324)
#define FLAG_JOHTO_A8_QUIZ_WRONG             JOHTO_STORY_FLAG(325) // any wrong answer: the Dratini has no ExtremeSpeed
#define FLAG_JOHTO_A8_GOT_THIRD_STARTER      JOHTO_STORY_FLAG(326) // Elm's last Pokemon, after Clair
#define FLAG_JOHTO_A8_EMY_TRADE_DONE         JOHTO_STORY_FLAG(327)
#define VAR_JOHTO_A8_DEN_SCENE               JOHTO_STORY_VAR(56)   // 0 nothing, 1 Clair waits outside the shrine with the TM, 2 done

// ---- Area 9: Tin Tower, Whirl Islands, the legendaries (flags 356-395, vars 59-61) ----
#define FLAG_JOHTO_STORY_GOT_RAINBOW_WING        JOHTO_STORY_FLAG(356) // the Wise Trio's sage gave it; the Tin Tower stairs are open
#define FLAG_JOHTO_STORY_FOUGHT_HO_OH            JOHTO_STORY_FLAG(357) // Crystal's EVENT_FOUGHT_HO_OH (gone, however the battle ended)
#define FLAG_JOHTO_STORY_FOUGHT_LUGIA            JOHTO_STORY_FLAG(358) // Crystal's EVENT_FOUGHT_LUGIA (likewise)

// The GS BALL and CELEBI chain. 0 no GS BALL yet, 1 the BALL was handed out at Goldenrod, 2 KURT is checking it,
// 3 KURT ran out to AZALEA to give it back, 4 returned: the forest is restless, 5 the shrine took it.
#define VAR_JOHTO_CELEBI_CHAIN                   JOHTO_STORY_VAR(59)
// Set only by catching CELEBI. Lost, it waits at the shrine again after the Hoenn league (decided by Sasha).
#define FLAG_JOHTO_STORY_CAUGHT_CELEBI           JOHTO_STORY_FLAG(360)
// The legendaries (Sasha, 2026-12-21). CAUGHT is set only by catching; one that was fought but not caught can
// be met again after the Hoenn league (FLAG_SYS_GAME_CLEAR), as often as it takes.
#define FLAG_JOHTO_STORY_CAUGHT_SUICUNE          JOHTO_STORY_FLAG(361)
#define FLAG_JOHTO_STORY_CAUGHT_HO_OH            JOHTO_STORY_FLAG(362)
#define FLAG_JOHTO_STORY_CAUGHT_LUGIA            JOHTO_STORY_FLAG(363)
#define FLAG_JOHTO_STORY_CAUGHT_RAIKOU           JOHTO_STORY_FLAG(364)
#define FLAG_JOHTO_STORY_CAUGHT_ENTEI            JOHTO_STORY_FLAG(365)
#define FLAG_JOHTO_STORY_FOUGHT_RAIKOU           JOHTO_STORY_FLAG(366) // met once in Mt. Mortar, however it ended
#define FLAG_JOHTO_STORY_FOUGHT_ENTEI            JOHTO_STORY_FLAG(367) // met once in the Burned Tower's basement
#define FLAG_JOHTO_STORY_HIDE_RAIKOU             JOHTO_STORY_FLAG(368) // hide flag, set on map load
#define FLAG_JOHTO_STORY_HIDE_ENTEI              JOHTO_STORY_FLAG(369) // hide flag, set on map load
// Set when KURT takes the BALL; ClearDailyFlags clears it when the in-game day changes (no save space).
#define FLAG_DITTO_KURT_CHECKING_GS_BALL         FLAG_UNUSED_0x953

// ---- Starters (flags 381-395) ----
#define FLAG_JOHTO_STORY_GOT_RIVAL_EGG           JOHTO_STORY_FLAG(381) // SILVER's starter EGG, in the Dragon's Den

// Hoenn's starters use this slice too (Birch's lab, after the Hoenn league).
#define FLAG_JOHTO_STORY_HOENN_RIVAL_EGG         JOHTO_STORY_FLAG(382) // May's or Brendan's starter EGG
#define FLAG_JOHTO_STORY_HOENN_THIRD_STARTER     JOHTO_STORY_FLAG(383) // Birch's last starter

// ---- Postgame, reserved (flags 396-440) ----
// Sevii Islands, Celio's Ruby and Sapphire (421-440; the Kanto story block is full). The RUBY itself is
// FLAG_KANTO_HIDE_RUBY.
#define FLAG_DITTO_RUBY_ASKED           JOHTO_STORY_FLAG(421) // CELIO asked for the gemstone (after INDIGO)
#define FLAG_DITTO_MT_EMBER_PASSWORD    JOHTO_STORY_FLAG(422) // the Rockets on Mt. Ember were overheard
#define FLAG_DITTO_SEVII_4567_OPEN      JOHTO_STORY_FLAG(423) // RUBY handed over: the ferry goes to Islands 4-7
#define FLAG_DITTO_SAPPHIRE_DELIVERED   JOHTO_STORY_FLAG(424) // the quest is over
// Deoxys: Mossdeep's Space Center has read the signal; the sea beyond Seven Island lets the player through.
#define FLAG_DITTO_DEOXYS_SIGNAL                 JOHTO_STORY_FLAG(396)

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

// ---- Leftovers (flags 501-520) ----
#define FLAG_JOHTO_LEFTOVER_GOT_EVERSTONE        JOHTO_STORY_FLAG(501) // Elm, for showing the hatched Togepi
#define FLAG_JOHTO_LEFTOVER_GOT_STEEL_WING       JOHTO_STORY_FLAG(502) // Route 28's Celebrity
#define FLAG_JOHTO_LEFTOVER_GOT_HERACROSS_BALL   JOHTO_STORY_FLAG(503) // Six Island's measurer gave the NEST BALL

// ---- TMs and tutors (flags 504-) ----
#define FLAG_JOHTO_TM_GOT_CURSE                  JOHTO_STORY_FLAG(504) // Celadon Mansion's roof house gave TM58
#define FLAG_JOHTO_TM_POWER_PLANT_ZAP_CANNON     JOHTO_STORY_FLAG(505) // the Power Plant's item ball, TM59

// A one-time tutor teaches its move three times in all (src/ditto_tutors.c): each move's count is two
// flags, the tutor's old "taught" flag (low bit) and one of these (high bit), or both of the old flags
// where a Hoenn and a Kanto tutor share the move.
#define FLAG_JOHTO_TUTOR2_SWAGGER                JOHTO_STORY_FLAG(506)
#define FLAG_JOHTO_TUTOR2_ROLLOUT                JOHTO_STORY_FLAG(507)
#define FLAG_JOHTO_TUTOR2_FURY_CUTTER            JOHTO_STORY_FLAG(508)
#define FLAG_JOHTO_TUTOR2_SLEEP_TALK             JOHTO_STORY_FLAG(509)
#define FLAG_JOHTO_TUTOR2_DYNAMIC_PUNCH          JOHTO_STORY_FLAG(510)
#define FLAG_JOHTO_TUTOR2_SOFT_BOILED            JOHTO_STORY_FLAG(511)
#define FLAG_JOHTO_TUTOR2_COUNTER                JOHTO_STORY_FLAG(512)
#define FLAG_JOHTO_TUTOR2_BODY_SLAM              JOHTO_STORY_FLAG(513)
#define FLAG_JOHTO_TUTOR2_ROCK_SLIDE             JOHTO_STORY_FLAG(514)
#define FLAG_JOHTO_TUTOR2_MEGA_PUNCH             JOHTO_STORY_FLAG(515)
#define FLAG_JOHTO_TUTOR2_MEGA_KICK              JOHTO_STORY_FLAG(516)
#define FLAG_JOHTO_TUTOR2_SEISMIC_TOSS           JOHTO_STORY_FLAG(517)
#define FLAG_JOHTO_TUTOR2_THUNDER_WAVE           JOHTO_STORY_FLAG(518)
#define FLAG_JOHTO_TUTOR2_SWORDS_DANCE           JOHTO_STORY_FLAG(519)
#define FLAG_JOHTO_TUTOR2_DREAM_EATER            JOHTO_STORY_FLAG(520)
#define FLAG_JOHTO_TUTOR2_FRENZY_PLANT           JOHTO_STORY_FLAG(521)
#define FLAG_JOHTO_TUTOR2_BLAST_BURN             JOHTO_STORY_FLAG(522)
#define FLAG_JOHTO_TUTOR2_HYDRO_CANNON           JOHTO_STORY_FLAG(523)

// ---- Story pieces of 2026-12-22 (flags 524-) ----
#define FLAG_DITTO_BEAT_RIVAL_VICTORY_ROAD       JOHTO_STORY_FLAG(524) // the Hoenn rival's last battle

// ---- Trainer Tower (flags 525-539): each challenge's prize is given once, as in FireRed ----
#define FLAG_DITTO_TOWER_PRIZE_SINGLE            JOHTO_STORY_FLAG(525)
#define FLAG_DITTO_TOWER_PRIZE_DOUBLE            JOHTO_STORY_FLAG(526)
#define FLAG_DITTO_TOWER_PRIZE_KNOCKOUT          JOHTO_STORY_FLAG(527)
#define FLAG_DITTO_TOWER_PRIZE_MIXED             JOHTO_STORY_FLAG(528)

// ---- Postgame: Mt. Silver and Red (flags 425-440; none used) ----
// Sasha's answers of 2026-12-21 use 426 of this range (the Kanto story block is full).
#define FLAG_DITTO_SECOND_FOSSIL        JOHTO_STORY_FLAG(426) // Pewter's scientist gave the other Mt. Moon fossil

// ---- The Fast Ship S.S. AQUA (flags 590-604, var 86); src Crystal maps/FastShip*.asm ----
#define FLAG_JOHTO_SHIP_FIRST_TIME               JOHTO_STORY_FLAG(590) // the first voyage is over
#define FLAG_JOHTO_SHIP_HAS_ARRIVED              JOHTO_STORY_FLAG(591)
#define FLAG_JOHTO_SHIP_DESTINATION_OLIVINE      JOHTO_STORY_FLAG(592)
#define FLAG_JOHTO_SHIP_FOUND_GIRL               JOHTO_STORY_FLAG(593)
#define FLAG_JOHTO_SHIP_LAZY_SAILOR              JOHTO_STORY_FLAG(594) // SAILOR STANLY is beaten
#define FLAG_JOHTO_SHIP_INFORMED_LAZY_SAILOR     JOHTO_STORY_FLAG(595)
#define FLAG_JOHTO_SHIP_GOT_METAL_COAT           JOHTO_STORY_FLAG(596)
// 1: just boarded; 2: the grandfather will run into the player; 3, 4: leaving the ship at Olivine, Vermilion
#define VAR_JOHTO_SHIP_SCENE                     JOHTO_STORY_VAR(86)
// ---- Jirachi's seven wishes (flags 540-564, src/ditto_wishes.c) ----
#define FLAG_JOHTO_WISH_STARTED            JOHTO_STORY_FLAG(540)
#define FLAG_JOHTO_WISH_TREE_ASKED         JOHTO_STORY_FLAG(541)
#define FLAG_JOHTO_WISH_DONE_TREE          JOHTO_STORY_FLAG(542)
#define FLAG_JOHTO_WISH_LETTER_CARRIED     JOHTO_STORY_FLAG(543)
#define FLAG_JOHTO_WISH_LETTER_ANSWERED    JOHTO_STORY_FLAG(544)
#define FLAG_JOHTO_WISH_DONE_LETTER        JOHTO_STORY_FLAG(545)
#define FLAG_JOHTO_WISH_FLOWERS_ASKED      JOHTO_STORY_FLAG(546)
#define FLAG_JOHTO_WISH_DONE_FLOWERS       JOHTO_STORY_FLAG(547)
#define FLAG_JOHTO_WISH_DONE_BATTLE        JOHTO_STORY_FLAG(548)
#define FLAG_JOHTO_WISH_BELL_ASKED         JOHTO_STORY_FLAG(549)
#define FLAG_JOHTO_WISH_BELL_FOUND         JOHTO_STORY_FLAG(550)
#define FLAG_JOHTO_WISH_DONE_BELL          JOHTO_STORY_FLAG(551)
#define FLAG_JOHTO_WISH_DONE_SONG          JOHTO_STORY_FLAG(552)
#define FLAG_JOHTO_WISH_CHART_ASKED        JOHTO_STORY_FLAG(553)
#define FLAG_JOHTO_WISH_CHART_KANTO        JOHTO_STORY_FLAG(554)
#define FLAG_JOHTO_WISH_CHART_JOHTO        JOHTO_STORY_FLAG(555)
#define FLAG_JOHTO_WISH_DONE_SKIES         JOHTO_STORY_FLAG(556)
#define FLAG_JOHTO_WISH_CAUGHT_JIRACHI     JOHTO_STORY_FLAG(557)
#define FLAG_JOHTO_WISH_HIDE_TREE          JOHTO_STORY_FLAG(558)
#define FLAG_JOHTO_WISH_HIDE_BELL          JOHTO_STORY_FLAG(559)
#define FLAG_JOHTO_WISH_HIDE_JIRACHI       JOHTO_STORY_FLAG(560)

// ---- Johto's BATTLE TOWER, leading to Emerald's (flags 605-614) ----
#define FLAG_JOHTO_TOWER_RODE                    JOHTO_STORY_FLAG(605) // rode to the Frontier once: the way back is there
// The elevator ride's state, kept in VAR_0x800B (not saved) across its warps. Below 0x4000, or a
// frame script table would read the value as a var.
#define DITTO_TOWER_GOING_UP                     0x3C01
#define DITTO_TOWER_GOING_DOWN                   0x3C02
#define DITTO_TOWER_ARRIVED_DOWN                 0x3C03
#define DITTO_TOWER_ARRIVED_UP                   0x3C04


// ---- The thread between the regions, "said once" (flags 493-499; docs/ditto/story_thread.md) ----
#define FLAG_DITTO_SAID_OAK_PHONE                JOHTO_STORY_FLAG(493) // NORMAN's phone call, in OAK's lab after Indigo
#define FLAG_DITTO_SAID_OAK_SILVER               JOHTO_STORY_FLAG(494) // OAK on MT. SILVER, after HOENN's league
#define FLAG_DITTO_SAID_RAILWAY                  JOHTO_STORY_FLAG(495) // an attendant announced the line
#define FLAG_DITTO_SAID_NORMAN_HOME              JOHTO_STORY_FLAG(496) // NORMAN's welcome home

// Kanto's Safari Zone (slots 471-480): set on the way out, read and cleared by the entrance's scene.
#define FLAG_KANTO_SAFARI_GAME_OVER              JOHTO_STORY_FLAG(471)
#define FLAG_KANTO_SAFARI_OUT_OF_BALLS           JOHTO_STORY_FLAG(472)

// ---- Mew and Moonlight (flags 452-470) ----
#define FLAG_DITTO_MEW_SEEN_KANTO                JOHTO_STORY_FLAG(452) // by the truck at Vermilion's harbor
#define FLAG_DITTO_MEW_SEEN_JOHTO                JOHTO_STORY_FLAG(453) // Lake of Rage
#define FLAG_DITTO_MEW_SEEN_HOENN                JOHTO_STORY_FLAG(454) // Mt. Pyre's summit
#define FLAG_DITTO_MIRAGE_SOLID                  JOHTO_STORY_FLAG(455) // MOONLIGHT made MIRAGE ISLAND solid
#define FLAG_DITTO_HIDE_MEW_GLIMPSE              JOHTO_STORY_FLAG(456) // the glimpse's Mew; set except while it shows
#define FLAG_DITTO_HIDE_FARAWAY_SHIP             JOHTO_STORY_FLAG(457) // no ship or sailor at FARAWAY ISLAND
#define FLAG_DITTO_TUTOR_MOONLIGHT               JOHTO_STORY_FLAG(458) // lesson count, low bit
#define FLAG_DITTO_TUTOR2_MOONLIGHT              JOHTO_STORY_FLAG(459) // lesson count, high bit
#define FLAG_DITTO_MOON_SECRET_KANTO             JOHTO_STORY_FLAG(460) // Mt. Moon
#define FLAG_DITTO_MOON_SECRET_JOHTO             JOHTO_STORY_FLAG(461) // Ilex Forest
#define FLAG_DITTO_MOON_SECRET_HOENN             JOHTO_STORY_FLAG(462) // Petalburg Woods

// ---- Route 12 Fishing House: FireRed's MAGIKARP size record ----
#define FLAG_KANTO_STORY_MAGIKARP_RECORD         JOHTO_STORY_FLAG(473) // the first MAGIKARP has been measured
#define VAR_KANTO_MAGIKARP_SIZE_RECORD           JOHTO_STORY_VAR(89)   // FireRed's size hash; 0 is the default size

// ---- Navel Rock (flags 474-478) ----
#define FLAG_DITTO_HEARD_NAVEL_RUMOUR            JOHTO_STORY_FLAG(474) // the old fisherman told of it: the ferry sails there

// ---- Contest prizes at the LILYCOVE MUSEUM (flags 565-569, the unused end of Jirachi's) ----
#define FLAG_DITTO_PRIZE_COOL                    JOHTO_STORY_FLAG(565)
#define FLAG_DITTO_PRIZE_BEAUTY                  JOHTO_STORY_FLAG(566)
#define FLAG_DITTO_PRIZE_CUTE                    JOHTO_STORY_FLAG(567)
#define FLAG_DITTO_PRIZE_SMART                   JOHTO_STORY_FLAG(568)
#define FLAG_DITTO_PRIZE_TOUGH                   JOHTO_STORY_FLAG(569)

// KIYO's training in Mt. Mortar (src/ditto_master.c)
#define FLAG_DITTO_MASTER_OFFERED                JOHTO_STORY_FLAG(570) // he has offered to train a Pokemon
#define FLAG_DITTO_MASTER_HAS_PUPIL              JOHTO_STORY_FLAG(571) // his one pupil before the Indigo league is chosen
#define FLAG_DITTO_MASTER_TAKES_ALL              JOHTO_STORY_FLAG(572) // he has said he takes anyone now
#define VAR_DITTO_MASTER_PUPIL                   JOHTO_STORY_VAR(94)   // the pupil: its personality's halves, XORed

// PROF. OAK's aide on Kanto's Route 15 (Kanto's own flags are full). FLAG_KANTO_GOT_EXP_SHARE_FROM_OAKS_AIDE is
// his old reward: a save that has it still gets the EGG.
#define FLAG_DITTO_GOT_AIDE_DITTO_EGG            JOHTO_STORY_FLAG(573)

#endif // GUARD_CONSTANTS_DITTO_JOHTO_STORY_H
