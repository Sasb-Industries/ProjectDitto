@ Project Ditto: the Boulder Badge guard, hand-scripted from FireRed's shared badge-guard
@ script (data/scripts/route23.inc) for the one badge this gate checks. VAR_TEMP_2 turns off
@ the trigger at (7, 2) once the guard has seen the Boulder Badge. The guard is object 1.
Route22_NorthEntrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route22_NorthEntrance_OnTransition
	.byte 0

Route22_NorthEntrance_OnTransition::
	call_if_set FLAG_KANTO_STORY_BOULDER_GUARD_OK, Route22_NorthEntrance_EventScript_TriggerOff
	end

Route22_NorthEntrance_EventScript_TriggerOff::
	setvar VAR_TEMP_2, 1
	return

Route22_NorthEntrance_EventScript_BoulderBadgeGuard::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_BOULDER_GUARD_OK, Route22_NorthEntrance_EventScript_GoRightAhead
	goto_if_set FLAG_BADGE_KANTO_1_GET, Route22_NorthEntrance_EventScript_RecognizeBadge
	msgbox Route22_NorthEntrance_Text_OnlySkilledTrainersAllowedThrough
	playse SE_BOO
	msgbox Route22_NorthEntrance_Text_CantLetYouPass
	release
	end

Route22_NorthEntrance_EventScript_GoRightAhead::
	msgbox Route22_NorthEntrance_Text_OhThatsBadgeGoRightAhead
	release
	end

Route22_NorthEntrance_EventScript_RecognizeBadge::
	message Route22_NorthEntrance_Text_OhThatsBadgeGoRightAhead
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	setflag FLAG_KANTO_STORY_BOULDER_GUARD_OK
	setvar VAR_TEMP_2, 1
	release
	end

Route22_NorthEntrance_EventScript_BoulderBadgeGuardTrigger::
	lockall
	applymovement 1, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_1_GET, Route22_NorthEntrance_EventScript_RecognizeBadgeTrigger
	msgbox Route22_NorthEntrance_Text_OnlySkilledTrainersAllowedThrough
	playse SE_BOO
	msgbox Route22_NorthEntrance_Text_CantLetYouPass
	closemessage
	applymovement LOCALID_PLAYER, Route22_NorthEntrance_Movement_WalkDown
	applymovement 1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	releaseall
	end

Route22_NorthEntrance_EventScript_RecognizeBadgeTrigger::
	message Route22_NorthEntrance_Text_OhThatsBadgeGoRightAhead
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	setflag FLAG_KANTO_STORY_BOULDER_GUARD_OK
	setvar VAR_TEMP_2, 1
	releaseall
	end

Route22_NorthEntrance_Movement_WalkDown:
	walk_down
	step_end

Route22_NorthEntrance_Text_OnlySkilledTrainersAllowedThrough:
	.string "Only truly skilled TRAINERS are\n"
	.string "allowed through.\p"
	.string "You don't have the BOULDERBADGE\n"
	.string "yet!$"

Route22_NorthEntrance_Text_CantLetYouPass:
	.string "Rules are rules.\n"
	.string "I can't let you pass.$"

Route22_NorthEntrance_Text_OhThatsBadgeGoRightAhead:
	.string "Oh! That is the BOULDERBADGE!\n"
	.string "Go right ahead.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route22_NorthEntrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (7, 2) VAR_MAP_SCENE_ROUTE23 == 0 -> Route22_NorthEntrance_EventScript_BoulderBadgeGuardTrigger
@ END ditto:import_frlg_events
