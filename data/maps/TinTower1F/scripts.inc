
@ Project Ditto, area 9: the Suicune meeting (Crystal's TinTower1FSuicuneBattleScript), the Wise Trio's
@ sages and the RAINBOW WING. Raikou and Entei are on NAVEL ROCK, not here, so their
@ objects stay hidden; they count as met at the Burned Tower (FLAG_JOHTO_STORY_BEASTS_RELEASED).
@ Which sages stand here: before SUICUNE, SUICUNE only; after it, the three who came in; once the player
@ holds the eighth badge and has met all three beasts, the three upstairs (the third gives the WING).
@ The stairs (10,2) are floor until the WING is given.
TinTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTower1F_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, TinTower1F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TinTower1F_OnFrame
	.byte 0

TinTower1F_OnTransition::
	call TinTower1F_EventScript_BeastsAndSages
	call TinTower1F_EventScript_SuicuneReturns
	end

@ Project Ditto (Sasha, 2026-12-21): SUICUNE, if it was not caught, stands here again after the Hoenn league.
TinTower1F_EventScript_SuicuneReturns::
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_SUICUNE, TinTower1F_EventScript_Return
	goto_if_set FLAG_JOHTO_STORY_CAUGHT_SUICUNE, TinTower1F_EventScript_Return
	goto_if_unset FLAG_SYS_GAME_CLEAR, TinTower1F_EventScript_Return
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_SUICUNE
	setobjectxyperm LOCALID_TIN_TOWER_1F_SUICUNE, 9, 12  @ outside the ropes, where the player can reach it
	return

TinTower1F_EventScript_BeastsAndSages::
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_RAIKOU
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_ENTEI
	goto_if_set FLAG_JOHTO_STORY_GOT_RAINBOW_WING, TinTower1F_EventScript_AfterWing
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_SUICUNE, TinTower1F_EventScript_FaceSuicune
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_SUICUNE
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_EUSINE
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, TinTower1F_EventScript_LowerSages
	goto_if_unset FLAG_JOHTO_STORY_BEASTS_RELEASED, TinTower1F_EventScript_LowerSages
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_WISE_TRIO_1
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_WISE_TRIO_2
	return

TinTower1F_EventScript_LowerSages::
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_WISE_TRIO_1
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_WISE_TRIO_2
	return

TinTower1F_EventScript_AfterWing::
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_SUICUNE
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_EUSINE
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_HO_OH, TinTower1F_EventScript_Return
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_EUSINE
TinTower1F_EventScript_Return::
	return

TinTower1F_EventScript_FaceSuicune::
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_SUICUNE
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_EUSINE
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_WISE_TRIO_1
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_WISE_TRIO_2
	setvar VAR_TEMP_1, 1
	return

TinTower1F_OnLoad::
	goto_if_set FLAG_JOHTO_STORY_GOT_RAINBOW_WING, TinTower1F_EventScript_OnLoadDone
	setmetatile 10, 2, METATILE_Johto_TinTower_FLOOR, FALSE  @ plain floor over the stairs
TinTower1F_EventScript_OnLoadDone::
	end

TinTower1F_OnFrame::
	map_script_2 VAR_TEMP_1, 1, TinTower1F_EventScript_Suicune
	.2byte 0

@ A blackout never gets past the battle, so the scene plays again. Beaten or caught, SUICUNE is gone and
@ its sightings are over.
TinTower1F_EventScript_Suicune::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_PLAYER, TinTower1F_Movement_PlayerEnters
	waitmovement 0
	delay 15
	applymovement LOCALID_PLAYER, TinTower1F_Movement_PlayerBacksUp
	waitmovement 0
	applymovement LOCALID_TIN_TOWER_1F_SUICUNE, TinTower1F_Movement_SuicuneApproaches
	waitmovement 0
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	delay 20
	waitmoncry
	setwildbattle SPECIES_SUICUNE, 70  @ below the bosses around it (Sasha, 2026-12-22)
	special DittoStartSuicuneBattle
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, TinTower1F_EventScript_CaughtSuicune
	removeobject LOCALID_TIN_TOWER_1F_SUICUNE
	setflag FLAG_JOHTO_STORY_FOUGHT_SUICUNE
	setflag FLAG_JOHTO_A6_SUICUNE_SEEN_42
	setflag FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_42
	setflag FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36
	setflag FLAG_JOHTO_HIDE_SAW_SUICUNE_AT_CIANWOOD_CITY
	setvar VAR_JOHTO_CIANWOOD_SCENE, 2
	setvar VAR_JOHTO_SUICUNE_CHASE, JOHTO_SUICUNE_SEEN_ON_ROUTE_36
	delay 20
	turnobject LOCALID_PLAYER, DIR_SOUTH
	playbgm MUS_GSC_MYSTICALMAN_ENCOUNTER, FALSE
	playse SE_EXIT
	setobjectxyperm LOCALID_TIN_TOWER_1F_EUSINE, 10, 15
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_EUSINE
	addobject LOCALID_TIN_TOWER_1F_EUSINE
	applymovement LOCALID_TIN_TOWER_1F_EUSINE, TinTower1F_Movement_EusineEnters
	waitmovement 0
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_1F_WISE_TRIO_1
	playse SE_EXIT
	setobjectxyperm LOCALID_TIN_TOWER_1F_SAGE1, 9, 15
	addobject LOCALID_TIN_TOWER_1F_SAGE1
	applymovement LOCALID_TIN_TOWER_1F_SAGE1, TinTower1F_Movement_Sage1Enters
	waitmovement 0
	setobjectxyperm LOCALID_TIN_TOWER_1F_SAGE1, 7, 13  @ Crystal's moveobject: they stay here
	playse SE_EXIT
	setobjectxyperm LOCALID_TIN_TOWER_1F_SAGE2, 9, 15
	addobject LOCALID_TIN_TOWER_1F_SAGE2
	applymovement LOCALID_TIN_TOWER_1F_SAGE2, TinTower1F_Movement_Sage2Enters
	waitmovement 0
	setobjectxyperm LOCALID_TIN_TOWER_1F_SAGE2, 9, 13  @ Crystal's moveobject: they stay here
	playse SE_EXIT
	setobjectxyperm LOCALID_TIN_TOWER_1F_SAGE3, 9, 15
	addobject LOCALID_TIN_TOWER_1F_SAGE3
	applymovement LOCALID_TIN_TOWER_1F_SAGE3, TinTower1F_Movement_Sage3Enters
	waitmovement 0
	setobjectxyperm LOCALID_TIN_TOWER_1F_SAGE3, 11, 13  @ Crystal's moveobject: they stay here
	turnobject LOCALID_PLAYER, DIR_EAST
	msgbox TinTower1F_Text_EusineSuicune, MSGBOX_DEFAULT
	msgbox TinTower1F_Text_DittoEusineOtherTwo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TIN_TOWER_1F_EUSINE, TinTower1F_Movement_EusineLeaves
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_TIN_TOWER_1F_EUSINE
	delay 20
	fadedefaultbgm
	releaseall
	end

TinTower1F_Sage4Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_HO_OH, TinTower1F_EventScript_Sage4After
	msgbox TinTower1F_Text_Sage4Before, MSGBOX_DEFAULT
	release
	end

TinTower1F_EventScript_Sage4After::
	msgbox TinTower1F_Text_Sage4After, MSGBOX_DEFAULT
	release
	end

@ After the eighth badge: the RAINBOW WING, an earthquake and the stairs.
TinTower1F_Sage5Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_HO_OH, TinTower1F_EventScript_Sage5After
	goto_if_set FLAG_JOHTO_STORY_GOT_RAINBOW_WING, TinTower1F_EventScript_Sage5Go
	msgbox TinTower1F_Text_Sage5Take, MSGBOX_DEFAULT
	giveitem ITEM_RAINBOW_WING
	goto_if_eq VAR_RESULT, FALSE, TinTower1F_EventScript_Sage5NoRoom
	setflag FLAG_JOHTO_STORY_GOT_RAINBOW_WING
	closemessage
	setvar VAR_0x8004, 0  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 12  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	playse SE_M_STRENGTH
	setmetatile 10, 2, METATILE_Johto_TinTower_STAIRS, FALSE  @ the stairs
	special DrawWholeMapView
	delay 30
TinTower1F_EventScript_Sage5Go::
	msgbox TinTower1F_Text_Sage5Go, MSGBOX_DEFAULT
	release
	end

TinTower1F_EventScript_Sage5NoRoom::
	release
	end

TinTower1F_EventScript_Sage5After::
	msgbox TinTower1F_Text_Sage5Feared, MSGBOX_DEFAULT
	release
	end

TinTower1F_Sage6Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_HO_OH, TinTower1F_EventScript_Sage6After
	msgbox TinTower1F_Text_Sage6Before, MSGBOX_DEFAULT
	release
	end

TinTower1F_EventScript_Sage6After::
	msgbox TinTower1F_Text_Sage6After, MSGBOX_DEFAULT
	release
	end

@ Only SUICUNE is ever seen standing here (RAIKOU's and ENTEI's objects are always hidden).
TinTower1F_ObjectEvent::
	lock
	faceplayer
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	delay 15
	waitmoncry
	setwildbattle SPECIES_SUICUNE, 70  @ below the bosses around it (Sasha, 2026-12-22)
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, TinTower1F_EventScript_CaughtSuicune
	removeobject LOCALID_TIN_TOWER_1F_SUICUNE
	release
	end

TinTower1F_EventScript_CaughtSuicune::
	setflag FLAG_JOHTO_STORY_CAUGHT_SUICUNE
	return

TinTower1F_Movement_PlayerEnters:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

TinTower1F_Movement_PlayerBacksUp:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

TinTower1F_Movement_SuicuneApproaches:
	jump_2_down
	step_end

TinTower1F_Movement_EusineEnters:
	walk_up
	walk_up
	walk_up
	face_left
	step_end

TinTower1F_Movement_EusineLeaves:
	walk_down
	walk_down
	walk_down
	step_end

TinTower1F_Movement_Sage1Enters:
	walk_up
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TinTower1F_Movement_Sage2Enters:
	walk_up
	walk_up
	step_end

TinTower1F_Movement_Sage3Enters:
	walk_up
	walk_right
	walk_right
	walk_up
	step_end

TinTower1F_Text_Sage4Before:
	.string "HO-OH appears to have descended upon\n"
	.string "this, the TIN TOWER!$"

TinTower1F_Text_Sage4After:
	.string "The legendary POKéMON are said to\n"
	.string "embody three powers…\p"
	.string "The lightning that struck the TOWER.\p"
	.string "The fire that burned the TOWER.\p"
	.string "And the rain that put out the fire…$"

TinTower1F_Text_Sage5Take:
	.string "This will protect you. Take it.$"

TinTower1F_Text_Sage5Go:
	.string "Now, go.$"

TinTower1F_Text_Sage5Feared:
	.string "When the legendary POKéMON appeared…\p"
	.string "They struck terror in those who saw\n"
	.string "their rise.\p"
	.string "And…\p"
	.string "Some even took to futile attacks.\p"
	.string "The legendary POKéMON, knowing their\n"
	.string "own power, fled, ignoring the frightened\l"
	.string "people.$"

TinTower1F_Text_Sage6Before:
	.string "I believe you are being tested.\p"
	.string "Free your mind from uncertainty, and\n"
	.string "advance.$"

TinTower1F_Text_Sage6After:
	.string "Of the legendary POKéMON, SUICUNE is\n"
	.string "said to be the closest to HO-OH.\p"
	.string "I hear there may also be a link to\n"
	.string "POKéMON known as UNOWN.\p"
	.string "The POKéMON UNOWN must be sharing a\n"
	.string "cooperative bond with SUICUNE.$"

@ Project Ditto: NEW LINE for Sasha's review
TinTower1F_Text_DittoEusineOtherTwo:
	.string "EUSINE: One more thing, {PLAYER}.\p"
	.string "The other two from the BURNED TOWER\n"
	.string "didn't stay in JOHTO.\p"
	.string "I'm told they crossed the sea, off to\n"
	.string "the south-east. So they're still out\l"
	.string "there somewhere, running free.$"

TinTower1F_Text_EusineSuicune:
	.string "EUSINE: Awesome! Too awesome, even!\p"
	.string "I've never seen a battle that great.\p"
	.string "That was truly inspiring to see.\p"
	.string "SUICUNE was tough, but you were even\n"
	.string "more incredible, {PLAYER}.\p"
	.string "I heard SUICUNE's mystic power summons\n"
	.string "a rainbow-colored POKéMON.\p"
	.string "Maybe, just maybe, what went on today\n"
	.string "will cause that POKéMON to appear.\p"
	.string "I'm going to study the legends more.\p"
	.string "Thanks for showing me that fantastic\n"
	.string "battle.\p"
	.string "Later, {PLAYER}!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TinTower1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): TinTower1FSuicuneBattleScene, SCENE_TINTOWER1F_SUICUNE_BATTLE
@ Crystal scene script not ported (story state): TinTower1FNoopScene, SCENE_TINTOWER1F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, TinTower1FNPCsCallback
@ Crystal map callback not ported: MAPCALLBACK_TILES, TinTower1FStairsCallback

TinTower1F_Eusine::
	msgbox TinTower1F_EusineHoOhText, MSGBOX_NPC
	end

TinTower1F_Sage1Script::
	msgbox TinTower1F_Sage1Text, MSGBOX_NPC
	end

TinTower1F_Sage2Script::
	msgbox TinTower1F_Sage2Text, MSGBOX_NPC
	end

TinTower1F_Sage3Script::
	msgbox TinTower1F_Sage3Text, MSGBOX_NPC
	end

TinTower1F_EusineHoOhText:
	.string "I knew it.\p"
	.string "I knew you'd get to see the POKéMON of\n"
	.string "rainbow colors, {PLAYER}.\p"
	.string "It happened just as I envisioned.\p"
	.string "My research isn't bad, I might say.\p"
	.string "I'm going to keep studying POKéMON to\n"
	.string "become a famous POKéMANIAC!$"

TinTower1F_Sage1Text:
	.string "According to legend…\p"
	.string "When the souls of POKéMON and humans\n"
	.string "commune, from the heavens descends a\l"
	.string "POKéMON of rainbow colors…\p"
	.string "Could it mean the legendary POKéMON are\n"
	.string "testing us humans?$"

TinTower1F_Sage2Text:
	.string "When the BRASS TOWER burned down,\n"
	.string "three nameless POKéMON were said to\l"
	.string "have perished. It was tragic.\p"
	.string "However…\p"
	.string "A rainbow-colored POKéMON…\p"
	.string "In other words…\p"
	.string "HO-OH descended from the sky and gave\n"
	.string "new life to the three POKéMON.\p"
	.string "They are…\p"
	.string "SUICUNE, ENTEI and RAIKOU.\p"
	.string "That is what they say.$"

TinTower1F_Sage3Text:
	.string "The two TOWERS are said to have been\n"
	.string "built to foster friendship and hope\l"
	.string "between POKéMON and people.\p"
	.string "That was 700 years ago, but the ideal\n"
	.string "still remains important today.$"
@ END ditto:import_crystal_events
