@ Project Ditto: the S.S. AQUA, hand-scripted from Crystal. It sails once the HOENN LEAGUE is beaten
@ (FLAG_SYS_GAME_CLEAR, checked at both ports). Trainers, bed and state: ditto_johto_story.h.
FastShip1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FastShip1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FastShip1F_OnFrame
	.byte 0

@ Coming aboard, the door walks the player a step in before any script runs: the sailor stands aside
@ already (he was drawn under the player for a moment otherwise).
FastShip1F_OnTransition:
	call_if_eq VAR_JOHTO_SHIP_SCENE, 1, FastShip1F_EventScript_SailorAside
	end

FastShip1F_EventScript_SailorAside:
	setobjectxyperm LOCALID_SHIP_DOOR_SAILOR, 24, 2
	setobjectmovementtype LOCALID_SHIP_DOOR_SAILOR, MOVEMENT_TYPE_FACE_RIGHT
	return

FastShip1F_OnFrame:
	map_script_2 VAR_JOHTO_SHIP_SCENE, 1, FastShip1F_EventScript_EnterShip
	.2byte 0

FastShip1F_EventScript_EnterShip::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_Movement_PlayerEnters
	waitmovement 0
	applymovement LOCALID_SHIP_DOOR_SAILOR, FastShip1F_Movement_SailorBlocksDoor
	waitmovement 0
	delay 30
	playse SE_SHIP
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 0  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	setrespawn HEAL_LOCATION_DITTO_FAST_SHIP
	clearflag FLAG_JOHTO_SHIP_HAS_ARRIVED
	setvar VAR_JOHTO_SHIP_SCENE, 0
	call_if_unset FLAG_JOHTO_SHIP_FIRST_TIME, FastShip1F_EventScript_ExpectGrandpa
	releaseall
	end

FastShip1F_EventScript_ExpectGrandpa::
	setvar VAR_JOHTO_SHIP_SCENE, 2
	return

FastShip1F_Sailor1Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_SHIP_HAS_ARRIVED, FastShip1F_EventScript_Arrived
	goto_if_set FLAG_JOHTO_SHIP_DESTINATION_OLIVINE, FastShip1F_EventScript_EnRouteOlivine
	msgbox FastShip1F_Text_FastShip1FSailor1Text_ToVermilion
	release
	end

FastShip1F_EventScript_EnRouteOlivine::
	msgbox FastShip1F_Text_FastShip1FSailor1Text_ToOlivine
	release
	end

FastShip1F_EventScript_Arrived::
	goto_if_set FLAG_JOHTO_SHIP_DESTINATION_OLIVINE, FastShip1F_EventScript_InOlivine
	msgbox FastShip1F_Text_FastShip1FSailor1Text_InVermilion
	closemessage
	call FastShip1F_EventScript_LetThePlayerOut
	setvar VAR_JOHTO_SHIP_SCENE, 4
	warp MAP_VERMILION_CITY, 23, 32
	waitstate
	releaseall
	end

FastShip1F_EventScript_InOlivine::
	msgbox FastShip1F_Text_FastShip1FSailor1Text_InOlivine
	closemessage
	call FastShip1F_EventScript_LetThePlayerOut
	setvar VAR_JOHTO_SHIP_SCENE, 3
	setflag FLAG_JOHTO_HIDE_OLIVINE_PORT_SAILOR_AT_GANGWAY
	warp MAP_OLIVINE_PORT, 7, 23
	waitstate
	releaseall
	end

FastShip1F_EventScript_LetThePlayerOut::
	goto_if_eq VAR_FACING, DIR_EAST, FastShip1F_EventScript_LetOutFacingRight
	applymovement LOCALID_SHIP_DOOR_SAILOR, FastShip1F_Movement_SailorStepsAside
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_Movement_PlayerLeaves
	waitmovement 0
	playse SE_EXIT
	return

FastShip1F_EventScript_LetOutFacingRight::
	applymovement LOCALID_SHIP_DOOR_SAILOR, FastShip1F_Movement_SailorStepsDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_Movement_PlayerLeavesRight
	waitmovement 0
	playse SE_EXIT
	return

FastShip1F_Sailor2Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_SHIP_FIRST_TIME, FastShip1F_EventScript_CabinLater
	msgbox FastShip1F_Text_FastShip1FSailor2Text_FirstTime
	release
	end

FastShip1F_EventScript_CabinLater::
	msgbox FastShip1F_Text_FastShip1FSailor2Text
	release
	end

@ The grandfather appears and disappears by script only.
FastShip1F_ObjectEvent::
	end

FastShip1F_EventScript_GrandpaRight::
	setobjectxyperm LOCALID_SHIP_RUNNING_GRANDPA, 20, 6
	goto FastShip1F_EventScript_GrandpaRuns

FastShip1F_EventScript_GrandpaLeft::
	setobjectxyperm LOCALID_SHIP_RUNNING_GRANDPA, 19, 6
FastShip1F_EventScript_GrandpaRuns::
	lockall
	addobject LOCALID_SHIP_RUNNING_GRANDPA
	applymovement LOCALID_SHIP_RUNNING_GRANDPA, FastShip1F_Movement_GrandpaRunsIn
	waitmovement 0
	playse SE_M_HEADBUTT
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_Movement_PlayerIsHit
	waitmovement 0
	applymovement LOCALID_SHIP_RUNNING_GRANDPA, FastShip1F_Movement_GrandpaApproaches
	waitmovement 0
	msgbox FastShip1F_Text_FastShip1FGrandpaText
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement LOCALID_SHIP_RUNNING_GRANDPA, FastShip1F_Movement_GrandpaRunsOut
	waitmovement 0
	removeobject LOCALID_SHIP_RUNNING_GRANDPA
	setvar VAR_JOHTO_SHIP_SCENE, 0
	releaseall
	end

FastShip1F_Movement_SailorStepsAside:
	walk_slow_left
	face_right
	step_end

FastShip1F_Movement_SailorBlocksDoor:
	walk_slow_right
	face_down
	step_end

FastShip1F_Movement_SailorStepsDown:
	walk_slow_down
	face_up
	step_end

@ Arriving on the door already walks the player one step in.
FastShip1F_Movement_PlayerEnters:
	walk_down
	step_end

FastShip1F_Movement_PlayerLeaves:
	walk_up
	walk_up
	step_end

FastShip1F_Movement_PlayerLeavesRight:
	walk_right
	walk_up
	step_end

FastShip1F_Movement_GrandpaRunsIn:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

FastShip1F_Movement_PlayerIsHit:
	walk_fast_right
	face_left
	step_end

FastShip1F_Movement_GrandpaApproaches:
	walk_right
	step_end

FastShip1F_Movement_GrandpaRunsOut:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

FastShip1F_Text_FastShip1FSailor1Text_ToVermilion:
	.string "FAST SHIP S.S.AQUA is en route to\n"
	.string "VERMILION CITY.\p"
	.string "We will make an announcement when we\n"
	.string "arrive.$"

FastShip1F_Text_FastShip1FSailor1Text_ToOlivine:
	.string "FAST SHIP S.S.AQUA is en route to\n"
	.string "OLIVINE CITY.\p"
	.string "We will make an announcement when we\n"
	.string "arrive.$"

FastShip1F_Text_FastShip1FSailor1Text_InVermilion:
	.string "FAST SHIP S.S.AQUA has arrived in\n"
	.string "VERMILION CITY.$"

FastShip1F_Text_FastShip1FSailor1Text_InOlivine:
	.string "FAST SHIP S.S.AQUA has arrived in\n"
	.string "OLIVINE CITY.$"

FastShip1F_Text_FastShip1FSailor2Text_FirstTime:
	.string "Here's your cabin.\p"
	.string "If your POKéMON are hurt, take a nap in\n"
	.string "the bed.\p"
	.string "That will heal them.$"

FastShip1F_Text_FastShip1FSailor2Text:
	.string "Here's your cabin.\p"
	.string "You can heal your POKéMON by taking a\n"
	.string "nap in the bed.\p"
	.string "The ship will arrive while you're\n"
	.string "sleeping.$"

FastShip1F_Text_FastShip1FGrandpaText:
	.string "Whoa! Excuse me. I was in a hurry!\p"
	.string "My granddaughter is missing!\p"
	.string "She's just a wee girl. If you see her,\n"
	.string "please let me know!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShip1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): FastShip1FNoop1Scene, SCENE_FASTSHIP1F_NOOP
@ Crystal scene script not ported (story state): FastShip1FEnterShipScene, SCENE_FASTSHIP1F_ENTER_SHIP
@ Crystal scene script not ported (story state): FastShip1FNoop2Scene, SCENE_FASTSHIP1F_MEET_GRANDPA
@ Crystal trigger not placed: (24, 6) SCENE_FASTSHIP1F_MEET_GRANDPA -> WorriedGrandpaSceneLeft
@ Crystal trigger not placed: (25, 6) SCENE_FASTSHIP1F_MEET_GRANDPA -> WorriedGrandpaSceneRight

FastShip1F_Sailor3Script::
	msgbox FastShip1F_Sailor3Text, MSGBOX_NPC
	end

FastShip1F_Sailor3Text:
	.string "The passengers are all trainers.\p"
	.string "They're all itching to battle in their\n"
	.string "cabins.$"
@ END ditto:import_crystal_events
