
@ Hand scripts (Project Ditto, Johto area 6). Crystal's Route43Gate.asm. Local ids: 1 officer,
@ 2 and 3 the Rockets. While the base stands, every visit to Route 43 means paying the toll on
@ the way through the gate (Route 43's OnTransition sets VAR_JOHTO_A6_ROUTE43_TOLL back to 0).
Route43Gate_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route43Gate_OnFrame
	.byte 0

Route43Gate_OnFrame:
	map_script_2 VAR_JOHTO_A6_ROUTE43_TOLL, 0, Route43Gate_RocketTollScene
	.2byte 0

Route43Gate_RocketTollScene::
	lockall
	setvar VAR_JOHTO_A6_ROUTE43_TOLL, 1
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, Route43Gate_TollSceneEnd
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	@ Crystal's two shakedowns: heading south the ROCKETS close in from below, heading north from above
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8005, 4, Route43Gate_Northbound
	@ Crystal steps the player in from the doorway; the door's own step has usually done it already
	call_if_eq VAR_0x8005, 0, Route43Gate_StepIn
	applymovement 3, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement 3, Route43Gate_Movement_Rocket2BlocksSouth
	waitmovement 0
	applymovement 2, Common_Movement_FaceUp
	waitmovement 0
	applymovement 2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement 2, Route43Gate_Movement_Rocket1BlocksSouth
	waitmovement 0
	call Route43Gate_TakeToll
	closemessage
	applymovement 2, Route43Gate_Movement_Rocket1PassSouth
	applymovement 3, Route43Gate_Movement_Rocket2PassSouth
	waitmovement 0
	goto Route43Gate_TollTaken

Route43Gate_StepIn::
	applymovement OBJ_EVENT_ID_PLAYER, Route43Gate_Movement_PlayerStepsIn
	waitmovement 0
	return

Route43Gate_Northbound::
	applymovement 2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement 2, Route43Gate_Movement_Rocket1BlocksNorth
	waitmovement 0
	applymovement 3, Common_Movement_FaceDown
	waitmovement 0
	applymovement 3, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement 3, Route43Gate_Movement_Rocket2BlocksNorth
	waitmovement 0
	call Route43Gate_TakeToll
	closemessage
	applymovement 3, Route43Gate_Movement_Rocket2PassNorth
	applymovement 2, Route43Gate_Movement_Rocket1PassNorth
	waitmovement 0
Route43Gate_TollTaken::
	fadedefaultbgm
Route43Gate_TollSceneEnd::
	releaseall
	end

Route43Gate_TakeToll::
	msgbox Route43Gate_Text_RocketTextTollFee, MSGBOX_DEFAULT
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, Route43Gate_TollBroke
	removemoney 1000
	msgbox Route43Gate_Text_RocketTextThankYou, MSGBOX_DEFAULT
	return

@ Crystal takes everything the player has when they cannot pay in full.
Route43Gate_TollBroke::
	special DittoTakeAllMoney
	msgbox Route43Gate_Text_RocketTextAllYouGot, MSGBOX_DEFAULT
	return

Route43Gate_Movement_PlayerStepsIn:
	walk_down
	step_end

Route43Gate_Movement_Rocket1BlocksSouth:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	face_up
	step_end

Route43Gate_Movement_Rocket1PassSouth:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	step_end

Route43Gate_Movement_Rocket2BlocksSouth:
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	face_up
	step_end

Route43Gate_Movement_Rocket2PassSouth:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	face_up
	step_end

Route43Gate_Movement_Rocket1BlocksNorth:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	face_down
	step_end

Route43Gate_Movement_Rocket1PassNorth:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	face_down
	step_end

Route43Gate_Movement_Rocket2BlocksNorth:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	face_down
	step_end

Route43Gate_Movement_Rocket2PassNorth:
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

Route43Gate_OfficerScript_GuardWithSludgeBomb::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A6_GOT_SLUDGE_BOMB, Route43Gate_OfficerAvoidGrass
	msgbox Route43Gate_Text_OfficerTextFoundTM, MSGBOX_DEFAULT
	giveitem ITEM_TM36
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_JOHTO_A6_GOT_SLUDGE_BOMB
	release
	end

Route43Gate_OfficerAvoidGrass::
	msgbox Route43Gate_Text_OfficerTextAvoidGrass, MSGBOX_DEFAULT
	release
	end

Route43Gate_Text_RocketTextTollFee:
	.string "Hold it there, kiddo!\p"
	.string "The toll is ¥1000 to go through.$"

Route43Gate_Text_RocketTextThankYou:
	.string "Thank you very much!$"

Route43Gate_Text_RocketTextAllYouGot:
	.string "Then pay what you have, please.$"

Route43Gate_Text_OfficerTextFoundTM:
	.string "I got chased from my post by these\n"
	.string "thugs in black.\p"
	.string "They left this behind.\p"
	.string "It makes me uncomfortable. Could you\n"
	.string "take it away?$"

Route43Gate_Text_OfficerTextAvoidGrass:
	.string "Use this gate to avoid walking in the\n"
	.string "grass.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route43Gate, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route43GateRocketShakedownScene, SCENE_ROUTE43GATE_ROCKET_SHAKEDOWN
@ Crystal scene script not ported (story state): Route43GateNoopScene, SCENE_ROUTE43GATE_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route43GateCheckIfRocketsCallback

Route43Gate_RocketScript_MakingABundle::
	msgbox Route43Gate_RocketText_MakingABundle, MSGBOX_NPC
	end

Route43Gate_RocketText_MakingABundle:
	.string "He-he-he. We're making a bundle.\p"
	.string "Everyone wants to see what's going on\n"
	.string "up at LAKE OF RAGE.$"
@ END ditto:import_crystal_events
