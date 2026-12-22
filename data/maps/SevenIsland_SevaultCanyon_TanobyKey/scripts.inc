@ Project Ditto: hand-scripted from FireRed. Push a Strength boulder onto each of the seven switches
@ (coord events with value 99, run by DittoBoulderCheckSwitch) to open the Tanoby Ruins.
SevenIsland_SevaultCanyon_TanobyKey_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_SevaultCanyon_TanobyKey_OnTransition
	.byte 0

SevenIsland_SevaultCanyon_TanobyKey_OnTransition::
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 0
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	setvar VAR_TEMP_5, 0
	setvar VAR_TEMP_6, 0
	setvar VAR_TEMP_7, 0
	setvar VAR_TEMP_8, 0
	call_if_set FLAG_KANTO_STORY_UNLOCKED_TANOBY, SevenIsland_SevaultCanyon_TanobyKey_EventScript_MoveBouldersToSolvedPos
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_MoveBouldersToSolvedPos::
	setobjectxyperm LOCALID_TANOBY_KEY_BOULDER1, 7, 2
	setobjectxyperm LOCALID_TANOBY_KEY_BOULDER2, 4, 4
	setobjectxyperm LOCALID_TANOBY_KEY_BOULDER3, 10, 4
	setobjectxyperm LOCALID_TANOBY_KEY_BOULDER4, 5, 6
	setobjectxyperm LOCALID_TANOBY_KEY_BOULDER5, 9, 6
	setobjectxyperm LOCALID_TANOBY_KEY_BOULDER6, 5, 8
	setobjectxyperm LOCALID_TANOBY_KEY_BOULDER7, 9, 8
	return

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch1::
	lockall
	goto_if_eq VAR_TEMP_1, 100, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	call SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed
	setvar VAR_TEMP_1, 100
	goto_if_eq VAR_TEMP_8, 7, SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch2::
	lockall
	goto_if_eq VAR_TEMP_2, 100, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	call SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed
	setvar VAR_TEMP_2, 100
	goto_if_eq VAR_TEMP_8, 7, SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch3::
	lockall
	goto_if_eq VAR_TEMP_3, 100, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	call SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed
	setvar VAR_TEMP_3, 100
	goto_if_eq VAR_TEMP_8, 7, SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch4::
	lockall
	goto_if_eq VAR_TEMP_4, 100, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	call SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed
	setvar VAR_TEMP_4, 100
	goto_if_eq VAR_TEMP_8, 7, SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch5::
	lockall
	goto_if_eq VAR_TEMP_5, 100, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	call SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed
	setvar VAR_TEMP_5, 100
	goto_if_eq VAR_TEMP_8, 7, SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch6::
	lockall
	goto_if_eq VAR_TEMP_6, 100, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	call SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed
	setvar VAR_TEMP_6, 100
	goto_if_eq VAR_TEMP_8, 7, SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch7::
	lockall
	goto_if_eq VAR_TEMP_7, 100, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	call SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed
	setvar VAR_TEMP_7, 100
	goto_if_eq VAR_TEMP_8, 7, SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchPressed::
	addvar VAR_TEMP_8, 1
	playse SE_TRUCK_MOVE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	delay 30
	return

SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed::
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_PuzzleSolved::
	goto_if_set FLAG_KANTO_STORY_UNLOCKED_TANOBY, SevenIsland_SevaultCanyon_TanobyKey_EventScript_SwitchAlreadyPressed
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	delay 30
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	delay 30
	playse SE_M_EARTHQUAKE
	waitse
	msgbox SevenIsland_SevaultCanyon_TanobyKey_Text_MysteriousRumbleFarAway
	setflag FLAG_KANTO_STORY_UNLOCKED_TANOBY
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_Text_MysteriousRumbleFarAway:
    .string "A mysterious rumble echoed\n"
    .string "somewhere far away.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_SevaultCanyon_TanobyKey, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SevenIsland_SevaultCanyon_TanobyKey_OnTransition
@ FireRed trigger not placed: (7, 2) VAR_TEMP_1 == 99 -> SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch1
@ FireRed trigger not placed: (9, 8) VAR_TEMP_7 == 99 -> SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch7
@ FireRed trigger not placed: (5, 8) VAR_TEMP_6 == 99 -> SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch6
@ FireRed trigger not placed: (9, 6) VAR_TEMP_5 == 99 -> SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch5
@ FireRed trigger not placed: (5, 6) VAR_TEMP_4 == 99 -> SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch4
@ FireRed trigger not placed: (10, 4) VAR_TEMP_3 == 99 -> SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch3
@ FireRed trigger not placed: (4, 4) VAR_TEMP_2 == 99 -> SevenIsland_SevaultCanyon_TanobyKey_EventScript_Switch2
@ END ditto:import_frlg_events
