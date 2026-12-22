@ Project Ditto: FireRed's SAFARI GAME (¥500, 30 SAFARI BALLS, 600 steps). The engine is Emerald's
@ (src/safari_zone.c, src/ditto_safari.c); data/scripts/safari_zone.inc sends Kanto's time up, out of
@ balls and retire here. VAR_TEMP_0 picks the leaving scene, VAR_TEMP_1 stops the counter asking.
FuchsiaCity_SafariZone_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FuchsiaCity_SafariZone_Entrance_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FuchsiaCity_SafariZone_Entrance_OnFrame
	.byte 0

@ VAR_TEMP_0: 1 the game ended, 2 came back with a game running, 3 out of balls in a battle.
FuchsiaCity_SafariZone_Entrance_OnTransition:
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	call_if_lt VAR_TEMP_3, 3, FuchsiaCity_SafariZone_Entrance_EventScript_CameFromInside
	goto_if_set FLAG_KANTO_SAFARI_OUT_OF_BALLS, FuchsiaCity_SafariZone_Entrance_EventScript_SetOutOfBalls
	goto_if_set FLAG_KANTO_SAFARI_GAME_OVER, FuchsiaCity_SafariZone_Entrance_EventScript_SetGameOver
	goto_if_set FLAG_SYS_SAFARI_MODE, FuchsiaCity_SafariZone_Entrance_EventScript_SetEarly
	end

FuchsiaCity_SafariZone_Entrance_EventScript_CameFromInside:
	setvar VAR_TEMP_1, 1
	return

FuchsiaCity_SafariZone_Entrance_EventScript_SetOutOfBalls:
	setvar VAR_TEMP_0, 3
	end

FuchsiaCity_SafariZone_Entrance_EventScript_SetGameOver:
	setvar VAR_TEMP_0, 1
	end

FuchsiaCity_SafariZone_Entrance_EventScript_SetEarly:
	setvar VAR_TEMP_0, 2
	end

FuchsiaCity_SafariZone_Entrance_OnFrame:
	map_script_2 VAR_TEMP_0, 1, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWarpIn
	map_script_2 VAR_TEMP_0, 2, FuchsiaCity_SafariZone_Entrance_EventScript_ExitEarly
	map_script_2 VAR_TEMP_0, 3, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWalkIn
	.2byte 0

@ Out of SAFARI BALLS in the middle of a battle.
FuchsiaCity_SafariZone_Entrance_EventScript_ExitWalkIn::
	lockall
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_ApproachCounter
	waitmovement 0
	msgbox FuchsiaCity_SafariZone_Entrance_Text_CatchFairShare
	closemessage
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_Exit
	waitmovement 0
	goto FuchsiaCity_SafariZone_Entrance_EventScript_EndGame

@ Out of steps, retired, or out of balls after a catch.
FuchsiaCity_SafariZone_Entrance_EventScript_ExitWarpIn::
	lockall
	msgbox FuchsiaCity_SafariZone_Entrance_Text_CatchFairShare
	closemessage
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_Exit
	waitmovement 0
	goto FuchsiaCity_SafariZone_Entrance_EventScript_EndGame

@ Walked back into the building with the game running.
FuchsiaCity_SafariZone_Entrance_EventScript_ExitEarly::
	lockall
	msgbox FuchsiaCity_SafariZone_Entrance_Text_LeaveEarly, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FuchsiaCity_SafariZone_Entrance_EventScript_ReturnToSafariZone
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ReturnSafariBalls
	closemessage
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_Exit
	waitmovement 0
	goto FuchsiaCity_SafariZone_Entrance_EventScript_EndGame

FuchsiaCity_SafariZone_Entrance_EventScript_EndGame::
	special ExitSafariMode
	clearflag FLAG_KANTO_SAFARI_GAME_OVER
	clearflag FLAG_KANTO_SAFARI_OUT_OF_BALLS
	setvar VAR_TEMP_0, 0
	setvar VAR_TEMP_1, 0
	releaseall
	end

FuchsiaCity_SafariZone_Entrance_EventScript_ReturnToSafariZone::
	msgbox FuchsiaCity_SafariZone_Entrance_Text_GoodLuck
	closemessage
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_ReEnter
	waitmovement 0
	setvar VAR_TEMP_0, 0
	warp MAP_SAFARI_ZONE_CENTER, 26, 30
	waitstate
	releaseall
	end

@ From data/scripts/safari_zone.inc, run inside the Safari Zone.
FuchsiaCity_SafariZone_EventScript_OutOfBallsMidBattle::
	setflag FLAG_KANTO_SAFARI_OUT_OF_BALLS
	special ExitSafariMode
	setwarp MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 1
	end

FuchsiaCity_SafariZone_EventScript_Exit::
	setflag FLAG_KANTO_SAFARI_GAME_OVER
	special ExitSafariMode
	warp MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 1
	waitstate
	releaseall
	end

FuchsiaCity_SafariZone_Entrance_Movement_Exit:
	walk_down
	walk_down
	step_end

FuchsiaCity_SafariZone_Entrance_Movement_ReEnter:
	walk_up
	step_end

FuchsiaCity_SafariZone_Entrance_Movement_ApproachCounter:
	walk_down
	delay_8
	step_end

FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerMid::
	lockall
	setvar VAR_TEMP_2, 0
	goto FuchsiaCity_SafariZone_Entrance_EventScript_AskEnter

FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerRight::
	lockall
	setvar VAR_TEMP_2, 1
	goto FuchsiaCity_SafariZone_Entrance_EventScript_AskEnter

FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerLeft::
	lockall
	setvar VAR_TEMP_2, 2
	goto FuchsiaCity_SafariZone_Entrance_EventScript_AskEnter

FuchsiaCity_SafariZone_Entrance_EventScript_AskEnter::
	msgbox FuchsiaCity_SafariZone_Entrance_Text_WelcomeToSafariZone
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	showmoneybox 0, 0
	msgbox FuchsiaCity_SafariZone_Entrance_Text_PlayFor500, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FuchsiaCity_SafariZone_Entrance_EventScript_Declined
	getpartysize
	goto_if_ne VAR_RESULT, PARTY_SIZE, FuchsiaCity_SafariZone_Entrance_EventScript_Pay
	specialvar VAR_RESULT, ScriptCheckFreePokemonStorageSpace
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_SafariZone_Entrance_EventScript_Pay
	msgbox FuchsiaCity_SafariZone_Entrance_Text_BoxIsFull
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ForceBack

FuchsiaCity_SafariZone_Entrance_EventScript_Declined::
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ComeAgain
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ForceBack

@ FireRed turns away a player without ¥500. Here the attendant takes what they have, so nobody is
@ locked out of the SECRET HOUSE or the WARDEN's teeth.
FuchsiaCity_SafariZone_Entrance_EventScript_Pay::
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_SafariZone_Entrance_EventScript_Short
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ThatllBe500
	goto FuchsiaCity_SafariZone_Entrance_EventScript_Admit

FuchsiaCity_SafariZone_Entrance_EventScript_Short::
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ALittleShort
	goto FuchsiaCity_SafariZone_Entrance_EventScript_Admit

FuchsiaCity_SafariZone_Entrance_EventScript_Admit::
	removemoney 500
	updatemoneybox
	playfanfare MUS_LEVEL_UP
	message FuchsiaCity_SafariZone_Entrance_Text_Received30
	waitfanfare
	msgbox FuchsiaCity_SafariZone_Entrance_Text_CallYouOnPA
	closemessage
	hidemoneybox
	call_if_eq VAR_TEMP_2, 0, FuchsiaCity_SafariZone_Entrance_EventScript_WalkInMid
	call_if_eq VAR_TEMP_2, 1, FuchsiaCity_SafariZone_Entrance_EventScript_WalkInRight
	call_if_eq VAR_TEMP_2, 2, FuchsiaCity_SafariZone_Entrance_EventScript_WalkInLeft
	special EnterKantoSafariMode
	warp MAP_SAFARI_ZONE_CENTER, 26, 30
	waitstate
	releaseall
	end

FuchsiaCity_SafariZone_Entrance_EventScript_WalkInMid::
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_WalkInMid
	waitmovement 0
	return

FuchsiaCity_SafariZone_Entrance_EventScript_WalkInRight::
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_WalkInRight
	waitmovement 0
	return

FuchsiaCity_SafariZone_Entrance_EventScript_WalkInLeft::
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_WalkInLeft
	waitmovement 0
	return

FuchsiaCity_SafariZone_Entrance_EventScript_ForceBack::
	closemessage
	hidemoneybox
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_Movement_ForceBack
	waitmovement 0
	releaseall
	end

FuchsiaCity_SafariZone_Entrance_Movement_ForceBack:
	walk_down
	step_end

FuchsiaCity_SafariZone_Entrance_Movement_WalkInMid:
	walk_up
	walk_up
	step_end

FuchsiaCity_SafariZone_Entrance_Movement_WalkInRight:
	walk_up
	walk_left
	walk_up
	step_end

FuchsiaCity_SafariZone_Entrance_Movement_WalkInLeft:
	walk_up
	walk_right
	walk_up
	step_end

FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant::
	lock
	faceplayer
	msgbox FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FuchsiaCity_SafariZone_Entrance_EventScript_ExplainSafariZone
	msgbox FuchsiaCity_SafariZone_Entrance_Text_SorryYoureARegularHere
	release
	end

FuchsiaCity_SafariZone_Entrance_EventScript_ExplainSafariZone::
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ExplainSafariZone
	release
	end

FuchsiaCity_SafariZone_Entrance_Text_WelcomeToSafariZone:
	.string "Welcome to the SAFARI ZONE!$"

FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone:
	.string "Hi! Is it your first time here at\n"
	.string "the SAFARI ZONE?$"

FuchsiaCity_SafariZone_Entrance_Text_ExplainSafariZone:
	.string "The SAFARI ZONE actually has\n"
	.string "four zones in it.\p"
	.string "Each zone has different kinds of\n"
	.string "POKéMON, even some rare ones.\p"
	.string "Use the supplied SAFARI BALLS to\n"
	.string "catch them.\p"
	.string "You can also throw BAIT or ROCKS\n"
	.string "besides the SAFARI BALLS.\p"
	.string "If you throw BAIT, the POKéMON\n"
	.string "becomes less likely to flee, but\l"
	.string "harder to catch.\p"
	.string "If you throw ROCKS, the POKéMON\n"
	.string "becomes more likely to flee, but\l"
	.string "easier to catch.\p"
	.string "When you run out of time or SAFARI\n"
	.string "BALLS, it's game over for you!$"

FuchsiaCity_SafariZone_Entrance_Text_SorryYoureARegularHere:
	.string "Sorry, you're a regular here!$"

FuchsiaCity_SafariZone_Entrance_Text_PlayFor500:
	.string "For just ¥500, you can play the\n"
	.string "SAFARI GAME.\p"
	.string "You can roam the wide-open safari\n"
	.string "and catch what you like.\p"
	.string "Would you like to play?$"

FuchsiaCity_SafariZone_Entrance_Text_ThatllBe500:
	.string "That'll be ¥500, please!\p"
	.string "We only use a special kind of\n"
	.string "POKé BALLS here.$"

FuchsiaCity_SafariZone_Entrance_Text_ALittleShort:
	.string "Oh, a little short, are you?\p"
	.string "Well, hand over what you have.\n"
	.string "In you go!$"

FuchsiaCity_SafariZone_Entrance_Text_Received30:
	.string "{PLAYER} received 30 SAFARI BALLS\n"
	.string "from the attendant.$"

FuchsiaCity_SafariZone_Entrance_Text_CallYouOnPA:
	.string "We'll call you on the PA when you\n"
	.string "run out of time or SAFARI BALLS.\p"
	.string "Well, I'll wish you the best of\n"
	.string "luck!$"

FuchsiaCity_SafariZone_Entrance_Text_ComeAgain:
	.string "Okay.\n"
	.string "Please come again!$"

FuchsiaCity_SafariZone_Entrance_Text_BoxIsFull:
	.string "Excuse me!\n"
	.string "Your PC BOX is full.$"

FuchsiaCity_SafariZone_Entrance_Text_LeaveEarly:
	.string "Are you going to leave the\n"
	.string "SAFARI ZONE early?$"

FuchsiaCity_SafariZone_Entrance_Text_ReturnSafariBalls:
	.string "Please return any SAFARI BALLS\n"
	.string "you may have left.$"

FuchsiaCity_SafariZone_Entrance_Text_GoodLuck:
	.string "Good luck!$"

FuchsiaCity_SafariZone_Entrance_Text_CatchFairShare:
	.string "Did you catch your fair share?\n"
	.string "Come again!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity_SafariZone_Entrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE FuchsiaCity_SafariZone_Entrance_OnFrame
@ FireRed trigger not placed: (4, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerMid
@ FireRed trigger not placed: (5, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerRight
@ FireRed trigger not placed: (3, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerLeft
@ END ditto:import_frlg_events
