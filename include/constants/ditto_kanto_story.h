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
// slice; add new names inside your area's slice only. Slices: shared 0-15, areas 1-7 from 16 to 295,
// groundwork (town map and Fly) 296-325.

#define KANTO_STORY_FLAG(n) (DITTO_KANTO_FLAGS_START + DITTO_KANTO_FLAGS_BUDGET - 1 - (n))

// ---- Shared by several areas (0-15) ----
#define FLAG_KANTO_STORY_GOT_STARTER            KANTO_STORY_FLAG(0)  // chose a Kanto starter in Oak's lab
#define FLAG_KANTO_STORY_HIDEOUT_CLEARED        KANTO_STORY_FLAG(1)  // beat Giovanni in the Rocket Hideout
#define FLAG_KANTO_STORY_SILPH_CLEARED          KANTO_STORY_FLAG(2)  // beat Giovanni at Silph Co.; lifts the Route 21 blockade
#define FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE      KANTO_STORY_FLAG(3)  // hide flag for the Rocket blockade objects (set with SILPH_CLEARED)

// ---- Area 1: arrival, Pallet, Oak's lab, Route 1, Viridian, Route 22, Route 2, Viridian Forest, Pewter (16-55) ----
#define FLAG_KANTO_STORY_BOULDER_GUARD_OK       KANTO_STORY_FLAG(16) // Route 22 north gate guard has seen the BOULDERBADGE
#define FLAG_KANTO_STORY_HIDE_VIRIDIAN_GARDENER KANTO_STORY_FLAG(18) // hide flag: the garden blocker in Viridian (set when the parcel is delivered)
#define FLAG_KANTO_STORY_GOT_TM39_FROM_BROCK    KANTO_STORY_FLAG(17) // Pewter Gym: Brock's TM39 Rock Tomb
#define FLAG_KANTO_STORY_GOT_ROUTE1_POTION      KANTO_STORY_FLAG(19) // Route 1: the Poke Mart clerk's free Potion

// ---- Area 2: Route 3, Mt. Moon, Route 4, Cerulean, Routes 24-25, Bill (56-95) ----
// Area 2's vars (8-11) are listed here with its flags:
#define VAR_KANTO_SCENE_MT_MOON_B2F             (DITTO_VARS_START + 8)   // 0 Miguel not met, 1 beaten
#define VAR_KANTO_SCENE_CERULEAN_RIVAL          (DITTO_VARS_START + 9)   // 0 rival waiting at the north exit, 1 beaten
#define VAR_KANTO_SCENE_CERULEAN_ROCKET         (DITTO_VARS_START + 10)  // 0 grunt not met in the burgled house, 1 beaten
#define VAR_KANTO_SCENE_ROUTE24                 (DITTO_VARS_START + 11)  // 0 Nugget Bridge Rocket not met, 1 beaten
#define FLAG_KANTO_STORY_HELPED_BILL            KANTO_STORY_FLAG(56) // FireRed's FLAG_HELPED_BILL_IN_SEA_COTTAGE: lets the player through the burgled house
#define FLAG_KANTO_STORY_DEFEATED_MISTY         KANTO_STORY_FLAG(57) // FireRed's FLAG_DEFEATED_MISTY
#define FLAG_KANTO_STORY_GOT_TM03_FROM_MISTY    KANTO_STORY_FLAG(58) // FireRed's FLAG_GOT_TM03_FROM_MISTY

// ---- Area 3: Routes 5-6, Vermilion, S.S. Anne, Route 11, Diglett's Cave (96-135) ----
// FireRed kept these in vars; here they are (vars 12-15 are area 3's; the defines sit in this
// slice so the shared var line near the end of the file stays untouched):
//   VAR_KANTO_STORY_SAFFRON_GATES   FireRed's VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES: the
//                                   thirsty guards. 0 shut, 1 open (a guard has had the TEA,
//                                   FLAG_KANTO_GOT_TEA / ITEM_TEA). Areas 4 and 6 read it.
//   VAR_KANTO_STORY_VERMILION_SCENE FireRed's VAR_MAP_SCENE_VERMILION_CITY: 0 before the captain's
//                                   gift, 1 gift given (the ship leaves when the player steps
//                                   off it), 2 just back in Vermilion, 3 the ship has sailed.
//   VAR_KANTO_STORY_VERMILION_TICKET FireRed's VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER: 1 once
//                                   the dock sailor has seen the ticket; reset on the way back.
//   VAR_KANTO_STORY_SSANNE_RIVAL    FireRed's VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR: 0 rival waiting, 1 beaten.
#define VAR_KANTO_STORY_SAFFRON_GATES           (DITTO_VARS_START + 12)
#define VAR_KANTO_STORY_VERMILION_SCENE         (DITTO_VARS_START + 13)
#define VAR_KANTO_STORY_VERMILION_TICKET        (DITTO_VARS_START + 14)
#define VAR_KANTO_STORY_SSANNE_RIVAL            (DITTO_VARS_START + 15)
// FireRed flags that no generated script uses (so they are not in ditto_kanto_flags.h):
#define FLAG_KANTO_STORY_VERMILION_GYM_SWITCHES KANTO_STORY_FLAG(96)  // both trash-can switches found
#define FLAG_KANTO_STORY_GOT_TM34               KANTO_STORY_FLAG(97)  // Lt. Surge's TM34 given
#define FLAG_KANTO_STORY_VERMILION_AIDE_TALKED  KANTO_STORY_FLAG(98)  // Oak's aide in Vermilion has spoken (he then leaves)

// ---- Area 4: Routes 9-10, Rock Tunnel, Lavender, Routes 7-8, Celadon, Rocket Hideout, Pokemon Tower (136-175) ----
#define FLAG_KANTO_STORY_MAROWAK_CALMED         KANTO_STORY_FLAG(136) // FireRed VAR_MAP_SCENE_POKEMON_TOWER_6F: the Marowak ghost is laid to rest

// ---- Area 5: Routes 12-18, Fuchsia, Safari Zone (176-215) ----
#define FLAG_KANTO_STORY_GOT_TM06_FROM_KOGA     KANTO_STORY_FLAG(176)  // FireRed's FLAG_GOT_TM06_FROM_KOGA (not in the generated flags)

// ---- Area 6: Saffron, Silph Co. (216-255) ----
// FireRed's Silph Co. card-key door flags (FLAG_SILPH_*_DOOR*), set when a door has been opened.
// FireRed's VAR_MAP_SCENE_SILPH_CO_11F (Giovanni beaten, Rockets gone) is FLAG_KANTO_STORY_SILPH_CLEARED.
#define FLAG_KANTO_STORY_SILPH_2F_DOOR_1             KANTO_STORY_FLAG(216)
#define FLAG_KANTO_STORY_SILPH_2F_DOOR_2             KANTO_STORY_FLAG(217)
#define FLAG_KANTO_STORY_SILPH_3F_DOOR_1             KANTO_STORY_FLAG(218)
#define FLAG_KANTO_STORY_SILPH_3F_DOOR_2             KANTO_STORY_FLAG(219)
#define FLAG_KANTO_STORY_SILPH_4F_DOOR_1             KANTO_STORY_FLAG(220)
#define FLAG_KANTO_STORY_SILPH_4F_DOOR_2             KANTO_STORY_FLAG(221)
#define FLAG_KANTO_STORY_SILPH_5F_DOOR_1             KANTO_STORY_FLAG(222)
#define FLAG_KANTO_STORY_SILPH_5F_DOOR_2             KANTO_STORY_FLAG(223)
#define FLAG_KANTO_STORY_SILPH_5F_DOOR_3             KANTO_STORY_FLAG(224)
#define FLAG_KANTO_STORY_SILPH_6F_DOOR               KANTO_STORY_FLAG(225)
#define FLAG_KANTO_STORY_SILPH_7F_DOOR_1             KANTO_STORY_FLAG(226)
#define FLAG_KANTO_STORY_SILPH_7F_DOOR_2             KANTO_STORY_FLAG(227)
#define FLAG_KANTO_STORY_SILPH_7F_DOOR_3             KANTO_STORY_FLAG(228)
#define FLAG_KANTO_STORY_SILPH_8F_DOOR               KANTO_STORY_FLAG(229)
#define FLAG_KANTO_STORY_SILPH_9F_DOOR_1             KANTO_STORY_FLAG(230)
#define FLAG_KANTO_STORY_SILPH_9F_DOOR_2             KANTO_STORY_FLAG(231)
#define FLAG_KANTO_STORY_SILPH_9F_DOOR_3             KANTO_STORY_FLAG(232)
#define FLAG_KANTO_STORY_SILPH_9F_DOOR_4             KANTO_STORY_FLAG(233)
#define FLAG_KANTO_STORY_SILPH_10F_DOOR              KANTO_STORY_FLAG(234)
#define FLAG_KANTO_STORY_SILPH_11F_DOOR              KANTO_STORY_FLAG(235)
#define FLAG_KANTO_STORY_DEFEATED_SABRINA            KANTO_STORY_FLAG(236) // FireRed's FLAG_DEFEATED_SABRINA
#define FLAG_KANTO_STORY_GOT_TM04_FROM_SABRINA       KANTO_STORY_FLAG(237) // FireRed's FLAG_GOT_TM04_FROM_SABRINA
// Vars 24-27 are area 6's:
//   VAR_KANTO_STORY_SILPH_7F_RIVAL  FireRed's VAR_MAP_SCENE_SILPH_CO_7F: 0 rival waiting, 1 beaten.
//   VAR_KANTO_STORY_DOJO_SCENE      FireRed's VAR_MAP_SCENE_SAFFRON_CITY_DOJO: 1 once the master has turned to the player.
#define VAR_KANTO_STORY_SILPH_7F_RIVAL          (DITTO_VARS_START + 24)
#define VAR_KANTO_STORY_DOJO_SCENE              (DITTO_VARS_START + 25)
//   VAR_KANTO_STORY_SILPH_11F       FireRed's VAR_MAP_SCENE_SILPH_CO_11F, trigger half only: 0 Giovanni waiting, 1 beaten
//                                   (the Rockets-gone dialogue reads FLAG_KANTO_STORY_SILPH_CLEARED).
#define VAR_KANTO_STORY_SILPH_11F               (DITTO_VARS_START + 26)

// ---- Area 7: Routes 19-20, Seafoam, Cinnabar, Mansion, Power Plant (256-295) ----
#define FLAG_KANTO_STORY_CINNABAR_QUIZ_1        KANTO_STORY_FLAG(257)  // FireRed's FLAG_CINNABAR_GYM_QUIZ_1: quiz door 1 is open
#define FLAG_KANTO_STORY_CINNABAR_QUIZ_2        KANTO_STORY_FLAG(258)  // FireRed's FLAG_CINNABAR_GYM_QUIZ_2: quiz door 2 is open
#define FLAG_KANTO_STORY_CINNABAR_QUIZ_3        KANTO_STORY_FLAG(259)  // FireRed's FLAG_CINNABAR_GYM_QUIZ_3: quiz door 3 is open
#define FLAG_KANTO_STORY_CINNABAR_QUIZ_4        KANTO_STORY_FLAG(260)  // FireRed's FLAG_CINNABAR_GYM_QUIZ_4: quiz door 4 is open
#define FLAG_KANTO_STORY_CINNABAR_QUIZ_5        KANTO_STORY_FLAG(261)  // FireRed's FLAG_CINNABAR_GYM_QUIZ_5: quiz door 5 is open
#define FLAG_KANTO_STORY_CINNABAR_QUIZ_6        KANTO_STORY_FLAG(262)  // FireRed's FLAG_CINNABAR_GYM_QUIZ_6: quiz door 6 is open
#define FLAG_KANTO_STORY_GOT_TM38               KANTO_STORY_FLAG(263) // FireRed's FLAG_GOT_TM38_FROM_BLAINE
#define FLAG_KANTO_STORY_REVIVED_HELIX          KANTO_STORY_FLAG(264) // FireRed's FLAG_REVIVED_HELIX: the Helix Fossil has been revived (Omanyte given)
#define FLAG_KANTO_STORY_REVIVED_DOME           KANTO_STORY_FLAG(265) // FireRed's FLAG_REVIVED_DOME: the Dome Fossil has been revived (Kabuto given)
#define FLAG_KANTO_STORY_REVIVED_AMBER          KANTO_STORY_FLAG(266) // FireRed's FLAG_REVIVED_AMBER: the Old Amber has been revived (Aerodactyl given)
#define FLAG_KANTO_STORY_MANSION_SWITCH_STATE   KANTO_STORY_FLAG(256) // FireRed's FLAG_POKEMON_MANSION_SWITCH_STATE: the statue switch is on
#define FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT KANTO_STORY_FLAG(270) // FireRed's FLAG_STOPPED_SEAFOAM_B3F_CURRENT: both boulders are in B3F's holes, the current is still
#define FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT KANTO_STORY_FLAG(271) // FireRed's FLAG_STOPPED_SEAFOAM_B4F_CURRENT: both boulders are in B4F's holes, the current is still

// ---- Groundwork: town map and Fly (296-325), above every area's slice ----
// Set on entering the town's map (DittoSetVisitedFlagForCurrentMap in region_map.c, called on every map
// load; Routes 4 and 10 on entering their Pokemon Center, as in FireRed). 296-308 are used, 309-325 are free.
#define FLAG_KANTO_VISITED_PALLET_TOWN          KANTO_STORY_FLAG(296)
#define FLAG_KANTO_VISITED_VIRIDIAN_CITY        KANTO_STORY_FLAG(297)
#define FLAG_KANTO_VISITED_PEWTER_CITY          KANTO_STORY_FLAG(298)
#define FLAG_KANTO_VISITED_CERULEAN_CITY        KANTO_STORY_FLAG(299)
#define FLAG_KANTO_VISITED_LAVENDER_TOWN        KANTO_STORY_FLAG(300)
#define FLAG_KANTO_VISITED_VERMILION_CITY       KANTO_STORY_FLAG(301)
#define FLAG_KANTO_VISITED_CELADON_CITY         KANTO_STORY_FLAG(302)
#define FLAG_KANTO_VISITED_FUCHSIA_CITY         KANTO_STORY_FLAG(303)
#define FLAG_KANTO_VISITED_CINNABAR_ISLAND      KANTO_STORY_FLAG(304)
#define FLAG_KANTO_VISITED_INDIGO_PLATEAU       KANTO_STORY_FLAG(305)
#define FLAG_KANTO_VISITED_SAFFRON_CITY         KANTO_STORY_FLAG(306)
#define FLAG_KANTO_VISITED_ROUTE4_POKECENTER    KANTO_STORY_FLAG(307)
#define FLAG_KANTO_VISITED_ROUTE10_POKECENTER   KANTO_STORY_FLAG(308)

// ---- Extras: in-game trades, tutors, Game Corner, small talkers (366-405) ----
#define FLAG_KANTO_STORY_TRADE_MIMIEN                   KANTO_STORY_FLAG(366)  // FireRed's FLAG_DID_MIMIEN_TRADE
#define FLAG_KANTO_STORY_TRADE_ZYNX                     KANTO_STORY_FLAG(367)  // FireRed's FLAG_DID_ZYNX_TRADE
#define FLAG_KANTO_STORY_TRADE_MS_NIDO                  KANTO_STORY_FLAG(368)  // FireRed's FLAG_DID_MS_NIDO_TRADE
#define FLAG_KANTO_STORY_TRADE_CHDING                   KANTO_STORY_FLAG(369)  // FireRed's FLAG_DID_CHDING_TRADE
#define FLAG_KANTO_STORY_TRADE_NINA                     KANTO_STORY_FLAG(370)  // FireRed's FLAG_DID_NINA_TRADE
#define FLAG_KANTO_STORY_TRADE_MARC                     KANTO_STORY_FLAG(371)  // FireRed's FLAG_DID_MARC_TRADE
#define FLAG_KANTO_STORY_TRADE_ESPHERE                  KANTO_STORY_FLAG(372)  // FireRed's FLAG_DID_ESPHERE_TRADE
#define FLAG_KANTO_STORY_TRADE_TANGENY                  KANTO_STORY_FLAG(373)  // FireRed's FLAG_DID_TANGENY_TRADE
#define FLAG_KANTO_STORY_TRADE_SEELOR                   KANTO_STORY_FLAG(374)  // FireRed's FLAG_DID_SEELOR_TRADE
#define FLAG_KANTO_STORY_TUTOR_MIMIC            KANTO_STORY_FLAG(375)  // FireRed's FLAG_TUTOR_MIMIC (not in the generated flags)
#define FLAG_KANTO_STORY_GOT_DAISY_GIFT         KANTO_STORY_FLAG(376)  // Daisy's Soothe Bell (for FireRed's Town Map)
#define FLAG_KANTO_STORY_TUTOR_FRENZY_PLANT     KANTO_STORY_FLAG(377)  // Cape Brink taught FRENZY PLANT
#define FLAG_KANTO_STORY_TUTOR_BLAST_BURN       KANTO_STORY_FLAG(378)  // Cape Brink taught BLAST BURN
#define FLAG_KANTO_STORY_TUTOR_HYDRO_CANNON     KANTO_STORY_FLAG(379)  // Cape Brink taught HYDRO CANNON
// ---- Sevii Islands 1-3 (406-445) ----
#define FLAG_KANTO_STORY_GOT_SEVII_FULL_RESTORE KANTO_STORY_FLAG(406) // Three Island: the islander's Full Restore
#define FLAG_KANTO_STORY_GOT_SEVII_MOON_STONE   KANTO_STORY_FLAG(407) // Two Island: Lostelle's daddy's Moon Stone
#define FLAG_KANTO_STORY_FOUGHT_MOLTRES         KANTO_STORY_FLAG(408) // beaten or caught
#define FLAG_KANTO_STORY_GOT_EMBER_SPA_GIFT     KANTO_STORY_FLAG(409) // Ember Spa: Hard Stone (FireRed: HM06)
#define FLAG_KANTO_STORY_GOT_DUNSPARCE_NUGGET   KANTO_STORY_FLAG(410) // Three Island's Dunsparce Tunnel prospector
// Set at the end of the quest, when the player is home at Cinnabar. The same line as in the Kanto return's
// slice (330), which reads it.
#define FLAG_KANTO_STORY_SEVII_QUEST_DONE       KANTO_STORY_FLAG(330)
// VAR_KANTO_SEVII: 0 not invited, 1 Bill waits in Cinnabar's Pokemon Center, 2 sailing to One Island,
// 3 Celio not yet met, 4 Meteorite and Tri-Pass, 5 asked to find Lostelle, 6 Lostelle found (thanks
// scene), 7 her daddy waits for the Meteorite, 8 delivered, Bill ready to leave, 9 sailing home, 10 done.
#define VAR_KANTO_SEVII                         (DITTO_VARS_START + 22)
// VAR_KANTO_SEVII_BIKERS (FireRed's VAR_MAP_SCENE_THREE_ISLAND): 0 quiet, 2 the biker boss arrives,
// 3 the gang can be fought, 4 gone.
#define VAR_KANTO_SEVII_BIKERS                  (DITTO_VARS_START + 23)

// Fly: the Sevii towns seen (set on map load, src/region_map.c).
#define FLAG_KANTO_VISITED_ONE_ISLAND       KANTO_STORY_FLAG(411)
#define FLAG_KANTO_VISITED_TWO_ISLAND       KANTO_STORY_FLAG(412)
#define FLAG_KANTO_VISITED_THREE_ISLAND     KANTO_STORY_FLAG(413)
#define FLAG_KANTO_VISITED_FOUR_ISLAND      KANTO_STORY_FLAG(414)
#define FLAG_KANTO_VISITED_FIVE_ISLAND      KANTO_STORY_FLAG(415)
#define FLAG_KANTO_VISITED_SIX_ISLAND       KANTO_STORY_FLAG(416)
#define FLAG_KANTO_VISITED_SEVEN_ISLAND     KANTO_STORY_FLAG(417)
// ---- Sevii Islands 4-7 (446-475) ----
#define FLAG_KANTO_STORY_FOUR_ISLAND_RIVAL         KANTO_STORY_FLAG(446) // the rival's Four Island scene is over
#define FLAG_KANTO_STORY_SIX_ISLAND_RIVAL          KANTO_STORY_FLAG(447) // the rival's Six Island scene is over
#define FLAG_KANTO_STORY_LEARNED_YES_NAH_CHANSEY   KANTO_STORY_FLAG(448) // the thief gave away the warehouse's second password
#define FLAG_KANTO_STORY_CUT_RUIN_VALLEY_DOOR      KANTO_STORY_FLAG(449) // Dotted Hole is open
#define FLAG_KANTO_STORY_RECOVERED_SAPPHIRE        KANTO_STORY_FLAG(450) // GIDEON handed over the SAPPHIRE (CELIO reads it)
#define FLAG_KANTO_STORY_UNLOCKED_TANOBY           KANTO_STORY_FLAG(451) // the Tanoby Key is solved (FireRed's FLAG_SYS_UNLOCKED_TANOBY_RUINS)
// SELPHY's requested species: an Emerald var nothing else uses.
#define VAR_RESORT_GORGEOUS_REQUEST                VAR_UNUSED_0x40F7
// ---- Kanto return: Viridian Gym, Route 22/23, Victory Road, the Indigo League, legendaries (326-365) ----
#define FLAG_KANTO_STORY_DEFEATED_LORELEI       KANTO_STORY_FLAG(326) // cleared on entering the Indigo building
#define FLAG_KANTO_STORY_DEFEATED_BRUNO         KANTO_STORY_FLAG(327)
#define FLAG_KANTO_STORY_DEFEATED_AGATHA        KANTO_STORY_FLAG(328)
#define FLAG_KANTO_STORY_DEFEATED_LANCE         KANTO_STORY_FLAG(329)
// 330: FLAG_KANTO_STORY_SEVII_QUEST_DONE, defined with the Sevii flags
#define FLAG_KANTO_STORY_FOUGHT_ARTICUNO        KANTO_STORY_FLAG(331) // beaten or caught
#define FLAG_KANTO_STORY_FOUGHT_MEWTWO          KANTO_STORY_FLAG(332) // beaten or caught
#define FLAG_KANTO_STORY_VR_SWITCH_1F           KANTO_STORY_FLAG(333) // VICTORY ROAD barriers lifted (reset by Route 23)
#define FLAG_KANTO_STORY_VR_SWITCH_2F_A         KANTO_STORY_FLAG(334)
#define FLAG_KANTO_STORY_VR_SWITCH_2F_B         KANTO_STORY_FLAG(335)
#define FLAG_KANTO_STORY_VR_SWITCH_3F           KANTO_STORY_FLAG(336)
#define FLAG_KANTO_STORY_GOT_TM26               KANTO_STORY_FLAG(337) // GIOVANNI's TM26
#define VAR_KANTO_LEAGUE_ROOM                   (DITTO_VARS_START + 16) // rooms entered this league run (0-4)
#define VAR_KANTO_ROUTE22_LATE                  (DITTO_VARS_START + 17) // 1 GIOVANNI beaten: the rival waits, 2 beaten
#define VAR_KANTO_ROUTE23                       (DITTO_VARS_START + 18) // highest badge number a Route 23 guard has seen

// ---- Starters (476-482) ----
#define FLAG_KANTO_STORY_GOT_RIVAL_EGG          KANTO_STORY_FLAG(476) // the rival's starter EGG, after Indigo
#define FLAG_KANTO_STORY_GOT_THIRD_STARTER      KANTO_STORY_FLAG(477) // Oak's last starter, after Indigo

// Saved vars, from the 64 at DITTO_VARS_START. Kanto's hand scripts own the first 32.
// ---- Shared (0-3) ----
#define VAR_KANTO_STARTER                       (DITTO_VARS_START + 0)  // 0 none, 1 Bulbasaur, 2 Squirtle, 3 Charmander
// ---- Area 1 (4-7) ----
#define VAR_KANTO_OAKS_LAB_SCENE                (DITTO_VARS_START + 4)  // see below
#define VAR_KANTO_PEWTER_SCENE                  (DITTO_VARS_START + 5)  // 0 gym guide stops you going east, 1 Brock beaten: aide waits, 2 done
#define VAR_KANTO_PEWTER_MUSEUM_SCENE           (DITTO_VARS_START + 6)  // 1 paid the museum fee (reset on entering Pewter)
#define KANTO_STARTER_BULBASAUR                 1  // values of VAR_KANTO_STARTER
#define KANTO_STARTER_SQUIRTLE                  2
#define KANTO_STARTER_CHARMANDER                3
// VAR_KANTO_OAKS_LAB_SCENE: 0 not met Oak, 2 choosing a starter, 3 starter chosen (rival battle
// on the way out), 4 rival beaten, 5 has Oak's Parcel, 6 parcel delivered and Pokedex upgraded,
// 7 rival beaten on Route 22 (first visit).
// ---- Area 2 (8-11) ---- Area 3 (12-15) ---- Area 4 (16-19) ----
// ---- Area 5 (20-23) ---- Area 6 (24-27) ---- Area 7 (28-31) ----

// Area 7 vars (28-31)
#define VAR_KANTO_STORY_FOSSIL_STATE            (DITTO_VARS_START + 28) // FireRed's REVIVE_STATE: 0 nothing at the machine, 1 reviving (visit the lab entrance to finish), 2 ready
#define VAR_KANTO_STORY_FOSSIL_WHICH            (DITTO_VARS_START + 29) // FireRed's WHICH_FOSSIL: 1 Helix, 2 Dome, 3 Old Amber
#define VAR_KANTO_STORY_SEAFOAM_B4F_SCENE      (DITTO_VARS_START + 30) // FireRed's VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F: 1 carried in from B3F by the current (ride it, then 0)

#endif // GUARD_CONSTANTS_DITTO_KANTO_STORY_H
