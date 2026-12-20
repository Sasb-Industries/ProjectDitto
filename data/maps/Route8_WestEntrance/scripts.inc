@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4).
@ The thirsty guard closes the road to Saffron until he is given TEA. FireRed opens all
@ four Saffron gates at once (VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES); here the
@ shared state needs no var of its own: the gates are open once the player has had the
@ TEA (FLAG_KANTO_GOT_TEA, FireRed's flag, from the Celadon tea lady) and no longer
@ carries it, because the first guard to drink it takes it. The triggers fire while
@ VAR_TEMP_2 is 0; the map script sets it when the gates are open.
Route8_WestEntrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route8_WestEntrance_OnTransition
	.byte 0

Route8_WestEntrance_OnTransition::
	goto_if_unset FLAG_KANTO_GOT_TEA, Route8_WestEntrance_EventScript_GatesClosed
	checkitem ITEM_TEA
	goto_if_eq VAR_RESULT, TRUE, Route8_WestEntrance_EventScript_GatesClosed
	setvar VAR_TEMP_2, 1
	end

Route8_WestEntrance_EventScript_GatesClosed::
	end

Route8_WestEntrance_EventScript_GuardTriggerTop::
	lockall
	setvar VAR_TEMP_1, 0
	goto Route8_WestEntrance_EventScript_GuardTrigger
	end

Route8_WestEntrance_EventScript_GuardTriggerMid::
	lockall
	setvar VAR_TEMP_1, 1
	goto Route8_WestEntrance_EventScript_GuardTrigger
	end

Route8_WestEntrance_EventScript_GuardTriggerBottom::
	lockall
	setvar VAR_TEMP_1, 2
	goto Route8_WestEntrance_EventScript_GuardTrigger
	end

Route8_WestEntrance_EventScript_GuardTrigger::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	checkitem ITEM_TEA
	goto_if_eq VAR_RESULT, TRUE, Route8_WestEntrance_EventScript_GiveTea
	msgbox Route8_WestEntrance_Text_ThirstyOnGuardDuty, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route8_WestEntrance_Movement_BlockPlayerEntry
	waitmovement 0
	releaseall
	end

Route8_WestEntrance_EventScript_GiveTea::
	removeitem ITEM_TEA
	msgbox Route8_WestEntrance_Text_ThatTeaLooksTasty, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 0, Route8_WestEntrance_EventScript_WalkToGuardTop
	call_if_eq VAR_TEMP_1, 1, Route8_WestEntrance_EventScript_WalkToGuardMid
	call_if_eq VAR_TEMP_1, 2, Route8_WestEntrance_EventScript_WalkToGuardBottom
	msgbox Route8_WestEntrance_Text_ThanksIllShareTeaWithGuards, MSGBOX_DEFAULT
	setvar VAR_TEMP_2, 1
	releaseall
	end

Route8_WestEntrance_EventScript_WalkToGuardTop::
	applymovement LOCALID_PLAYER, Route8_WestEntrance_Movement_WalkToGuardTop
	waitmovement 0
	return

Route8_WestEntrance_EventScript_WalkToGuardMid::
	applymovement LOCALID_PLAYER, Route8_WestEntrance_Movement_WalkToGuardMid
	waitmovement 0
	return

Route8_WestEntrance_EventScript_WalkToGuardBottom::
	applymovement LOCALID_PLAYER, Route8_WestEntrance_Movement_WalkToGuardBottom
	waitmovement 0
	return

Route8_WestEntrance_Movement_WalkToGuardMid:
	walk_up
	step_end

Route8_WestEntrance_Movement_WalkToGuardBottom:
	walk_up
	walk_up
	step_end

Route8_WestEntrance_Movement_WalkToGuardTop:
	walk_in_place_up
	step_end

Route8_WestEntrance_Movement_BlockPlayerEntry:
	walk_right
	step_end

Route8_WestEntrance_Text_ThirstyOnGuardDuty:
	.string "I'm on guard duty.\n"
	.string "Gee, I'm thirsty, though!\p"
	.string "Oh, wait there, the road's closed.$"

Route8_WestEntrance_Text_ThatTeaLooksTasty:
	.string "Oh, that TEA…\n"
	.string "It looks awfully tasty…$"

Route8_WestEntrance_Text_ThanksIllShareTeaWithGuards:
	.string "Huh? I can have this drink?\n"
	.string "Gee, thanks!\l"
	.string "… …\l"
	.string "Glug, glug…\l"
	.string "… …\l"
	.string "Gulp…\l"
	.string "If you want to go to SAFFRON\l"
	.string "CITY…\l"
	.string "… …\l"
	.string "You can go on through.\p"
	.string "I'll share this TEA with the other\n"
	.string "guards!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route8_WestEntrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (6, 4) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route8_WestEntrance_EventScript_GuardTriggerTop
@ FireRed trigger not placed: (6, 5) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route8_WestEntrance_EventScript_GuardTriggerMid
@ FireRed trigger not placed: (6, 6) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route8_WestEntrance_EventScript_GuardTriggerBottom

Route8_WestEntrance_EventScript_Guard::
	msgbox Route8_WestEntrance_Text_HiHowsItGoing, MSGBOX_NPC
	end

Route8_WestEntrance_Text_HiHowsItGoing:
	.string "Hi, how's it going?$"
@ END ditto:import_frlg_events
