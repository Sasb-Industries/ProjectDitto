@ Project Ditto: Olivine Port, hand-scripted from Crystal. The S.S. AQUA sails once the HOENN LEAGUE is
@ beaten: Mondays and Fridays after the first voyage (any day for that one). No S.S. TICKET: the sailor
@ lets the CHAMPION aboard. Port talkers stay facing the player afterwards (Crystal turns them back).
OlivinePort_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivinePort_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OlivinePort_OnFrame
	.byte 0

OlivinePort_OnTransition:
	call_if_set FLAG_SYS_GAME_CLEAR, OlivinePort_EventScript_ShowChampionPort
	end

OlivinePort_EventScript_ShowChampionPort::
	setflag FLAG_JOHTO_HIDE_OLIVINE_PORT_SPRITES_BEFORE_HALL_OF_FAME
	clearflag FLAG_JOHTO_HIDE_OLIVINE_PORT_SPRITES_AFTER_HALL_OF_FAME
	return

OlivinePort_OnFrame:
	map_script_2 VAR_JOHTO_SHIP_SCENE, 3, OlivinePort_EventScript_LeaveShip
	.2byte 0

OlivinePort_EventScript_LeaveShip::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePort_Movement_LeaveShip
	waitmovement 0
	clearflag FLAG_JOHTO_HIDE_OLIVINE_PORT_SAILOR_AT_GANGWAY
	addobject LOCALID_OLIVINE_PORT_GANGWAY_SAILOR
	setvar VAR_JOHTO_SHIP_SCENE, 0
	setflag FLAG_TEMP_1A  @ no sailing again until the port is left (Crystal's temporary event 1)
	setrespawn HEAL_LOCATION_JOHTO_OLIVINE_CITY
	releaseall
	end

OlivinePort_SailorAtGangwayScript::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, OlivinePort_EventScript_NotSailing
	goto_if_set FLAG_TEMP_1A, OlivinePort_EventScript_CantBoard
	goto OlivinePort_EventScript_GetOnBoard

OlivinePort_EventScript_GetOnBoard::
	msgbox OlivinePort_Text_OlivinePortSailorGetOnBoardText
	closemessage
	turnobject LOCALID_OLIVINE_PORT_GANGWAY_SAILOR, DIR_SOUTH
	delay 10
	playse SE_EXIT
	removeobject LOCALID_OLIVINE_PORT_GANGWAY_SAILOR
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePort_Movement_EnterShip
	waitmovement 0
	playse SE_EXIT
	clearflag FLAG_JOHTO_HIDE_OLIVINE_PORT_SAILOR_AT_GANGWAY
	call_if_set FLAG_JOHTO_SHIP_FIRST_TIME, DittoShip_EventScript_NewEastboundPassengers
	clearflag FLAG_JOHTO_SHIP_DESTINATION_OLIVINE
	setvar VAR_JOHTO_SHIP_SCENE, 1
	warp MAP_FAST_SHIP_1F, 25, 1
	waitstate
	releaseall
	end

DittoShip_EventScript_NewEastboundPassengers::
	clearflag FLAG_JOHTO_HIDE_FAST_SHIP_PASSENGERS_EASTBOUND
	setflag FLAG_JOHTO_HIDE_FAST_SHIP_PASSENGERS_WESTBOUND
	cleartrainerflag TRAINER_JOHTO_COOLTRAINERM_SEAN
	cleartrainerflag TRAINER_JOHTO_COOLTRAINERF_CAROL
	cleartrainerflag TRAINER_JOHTO_GENTLEMAN_EDWARD
	cleartrainerflag TRAINER_JOHTO_BEAUTY_CASSIE
	cleartrainerflag TRAINER_JOHTO_PSYCHIC_T_RODNEY
	cleartrainerflag TRAINER_JOHTO_SUPER_NERD_SHAWN
	cleartrainerflag TRAINER_JOHTO_SAILOR_GARRETT
	cleartrainerflag TRAINER_JOHTO_FISHER_JONAH
	cleartrainerflag TRAINER_JOHTO_BLACKBELT_T_WAI
	return

OlivinePort_EventScript_NotSailing::
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox OlivinePort_Text_ShipNotSailing
	release
	end

OlivinePort_EventScript_CantBoard::
	msgbox OlivinePort_Text_OlivinePortCantBoardText
	release
	end

@ Talking to the sailor on the quay.
OlivinePort_SailorAfterHOFScript::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, OlivinePort_EventScript_NotSailing
	goto_if_set FLAG_TEMP_1A, OlivinePort_EventScript_CantBoard
	call OlivinePort_EventScript_AskToBoard
	goto_if_eq VAR_RESULT, FALSE, OlivinePort_EventScript_Release
	setflag FLAG_TEMP_1B
	goto_if_eq VAR_FACING, DIR_EAST, OlivinePort_EventScript_ApproachFromLeft
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePort_Movement_Approach
	waitmovement 0
	goto OlivinePort_EventScript_GetOnBoard

OlivinePort_EventScript_ApproachFromLeft::
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePort_Movement_ApproachFromLeft
	waitmovement 0
	goto OlivinePort_EventScript_GetOnBoard

OlivinePort_EventScript_Release::
	release
	end

@ Walking past the sailor.
OlivinePort_EventScript_WalkUpToShip::
	lockall
	turnobject LOCALID_OLIVINE_PORT_SHIP_SAILOR, DIR_EAST
	goto_if_unset FLAG_SYS_GAME_CLEAR, OlivinePort_EventScript_Passed
	goto_if_set FLAG_TEMP_1A, OlivinePort_EventScript_Passed
	goto_if_set FLAG_TEMP_1B, OlivinePort_EventScript_Passed
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	call OlivinePort_EventScript_AskToBoard
	goto_if_eq VAR_RESULT, FALSE, OlivinePort_EventScript_TurnedBack
	setflag FLAG_TEMP_1B
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePort_Movement_ApproachWalkingUp
	waitmovement 0
	goto OlivinePort_EventScript_GetOnBoard

OlivinePort_EventScript_TurnedBack::
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePort_Movement_TurnBack
	waitmovement 0
OlivinePort_EventScript_Passed::
	releaseall
	end

@ VAR_RESULT: TRUE to board.
OlivinePort_EventScript_AskToBoard::
	goto_if_unset FLAG_JOHTO_SHIP_FIRST_TIME, OlivinePort_EventScript_Ask
	getweekday
	switch VAR_RESULT
	case WEEKDAY_MONDAY, OlivinePort_EventScript_Ask
	case WEEKDAY_FRIDAY, OlivinePort_EventScript_Ask
	case WEEKDAY_SATURDAY, OlivinePort_EventScript_NextMonday
	case WEEKDAY_SUNDAY, OlivinePort_EventScript_NextMonday
	msgbox OlivinePort_Text_OlivinePortFridayShipText
	setvar VAR_RESULT, FALSE
	return

OlivinePort_EventScript_NextMonday::
	msgbox OlivinePort_Text_OlivinePortMondayShipText
	setvar VAR_RESULT, FALSE
	return

OlivinePort_EventScript_Ask::
	msgbox OlivinePort_Text_OlivinePortAskBoardText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OlivinePort_EventScript_ComeAgain
	@ Project Ditto: NEW LINE for Sasha's review (in place of the S.S. TICKET)
	msgbox DittoShip_Text_ChampionAboard
	closemessage
	setvar VAR_RESULT, TRUE
	return

OlivinePort_EventScript_ComeAgain::
	msgbox OlivinePort_Text_OlivinePortComeAgainText
	setvar VAR_RESULT, FALSE
	return

OlivinePort_Movement_EnterShip:
	walk_down
	step_end

OlivinePort_Movement_LeaveShip:
	walk_up
	step_end

OlivinePort_Movement_TurnBack:
	walk_right
	face_left
	step_end

OlivinePort_Movement_ApproachFromLeft:
	walk_up
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OlivinePort_Movement_Approach:
	walk_right
	walk_down
OlivinePort_Movement_ApproachWalkingUp:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OlivinePort_FishingGuru1Script::
	msgbox OlivinePort_Text_FishingGuru1, MSGBOX_NPC
	end

OlivinePort_FishingGuru2Script::
	msgbox OlivinePort_Text_FishingGuru2, MSGBOX_NPC
	end

OlivinePort_YoungsterScript::
	msgbox OlivinePort_Text_Youngster, MSGBOX_NPC
	end

OlivinePort_CooltrainerFScript::
	msgbox OlivinePort_Text_CooltrainerF, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
OlivinePort_Text_ShipNotSailing:
	.string "Sorry. The FAST SHIP isn't sailing\n"
	.string "right now.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoShip_Text_ChampionAboard:
	.string "Why, it's the CHAMPION!\n"
	.string "Please, step aboard.$"

OlivinePort_Text_OlivinePortSailorGetOnBoardText:
	.string "We're departing soon. Please get on\n"
	.string "board.$"

OlivinePort_Text_OlivinePortCantBoardText:
	.string "Sorry. You can't board now.$"

OlivinePort_Text_OlivinePortAskBoardText:
	.string "Welcome to FAST SHIP S.S.AQUA.\p"
	.string "Will you be boarding today?$"

OlivinePort_Text_OlivinePortComeAgainText:
	.string "We hope to see you again!$"

OlivinePort_Text_OlivinePortMondayShipText:
	.string "The FAST SHIP will sail next Monday.$"

OlivinePort_Text_OlivinePortFridayShipText:
	.string "The FAST SHIP will sail next Friday.$"

OlivinePort_Text_FishingGuru1:
	.string "SHELLDER are easy to catch here.\p"
	.string "They're kind of rare elsewhere.$"

@ Project Ditto: NEW LINE for Sasha's review
OlivinePort_Text_FishingGuru2:
	.string "Got a SUPER ROD?\p"
	.string "Off OLIVINE, CORSOLA bite by day\n"
	.string "and STARYU at night.$"

OlivinePort_Text_Youngster:
	.string "S.S.AQUA uses jets to skim over the\n"
	.string "waves!$"

OlivinePort_Text_CooltrainerF:
	.string "There are lots of POKéMON in KANTO.\p"
	.string "I wish I could go…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivinePort, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): OlivinePortNoopScene, SCENE_OLIVINEPORT_ASK_ENTER_SHIP
@ Crystal scene script not ported (story state): OlivinePortLeaveShipScene, SCENE_OLIVINEPORT_LEAVE_SHIP
@ Crystal trigger not placed: (7, 15) SCENE_OLIVINEPORT_ASK_ENTER_SHIP -> OlivinePortWalkUpToShipScript

OlivinePort_SailorBeforeHOFScript::
	msgbox OlivinePort_SailorBeforeHOFText, MSGBOX_NPC
	end

OlivinePort_SailorBeforeHOFText:
	.string "We don't want you to fall into the sea,\n"
	.string "so you're not allowed in.$"
@ END ditto:import_crystal_events
