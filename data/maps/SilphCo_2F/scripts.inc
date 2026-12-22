@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 6). Card-key doors: the doors
@ not yet unlocked are closed when the floor loads (shared code in data/scripts/ditto_silph.inc).
SilphCo_2F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_2F_OnLoad
	.byte 0

SilphCo_2F_OnLoad::
	call_if_unset FLAG_KANTO_STORY_SILPH_2F_DOOR_1, SilphCo_EventScript_Close2F1
	call_if_unset FLAG_KANTO_STORY_SILPH_2F_DOOR_2, SilphCo_EventScript_Close2F2
	end

SilphCo_2F_EventScript_Door1::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_2F_DOOR_1, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open2F1
	setflag FLAG_KANTO_STORY_SILPH_2F_DOOR_1
	goto SilphCo_EventScript_DoorOpened
	end

SilphCo_2F_EventScript_Door2::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_2F_DOOR_2, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open2F2
	setflag FLAG_KANTO_STORY_SILPH_2F_DOOR_2
	goto SilphCo_EventScript_DoorOpened
	end


@ FireRed's one-time ThunderWave tutor (Emerald's tutor system; texts in data/scripts/ditto_kanto_tutors.inc).
SilphCo_2F_EventScript_ThunderWaveTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_THUNDER_WAVE
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, SilphCo_2F_EventScript_ThunderWaveTutor_Taught
	msgbox DittoKanto_Tutor_Text_ThunderWaveTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SilphCo_2F_EventScript_ThunderWaveTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_THUNDER_WAVE
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, SilphCo_2F_EventScript_ThunderWaveTutor_Declined
	msgbox DittoKanto_Tutor_Text_ThunderWaveWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_THUNDER_WAVE
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, SilphCo_2F_EventScript_ThunderWaveTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_THUNDER_WAVE
	special DittoTutorCountLesson
SilphCo_2F_EventScript_ThunderWaveTutor_Taught::
	msgbox DittoKanto_Tutor_Text_ThunderWaveTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_THUNDER_WAVE
	call MoveTutor_EventScript_SayIfSpent
	release
	end

SilphCo_2F_EventScript_ThunderWaveTutor_Declined::
	msgbox DittoKanto_Tutor_Text_ThunderWaveDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_2F_OnLoad

SilphCo_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_24, SilphCo_2F_Text_Grunt2Intro, SilphCo_2F_Text_Grunt2Defeat
	msgbox SilphCo_2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Jerry::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_JERRY, SilphCo_2F_Text_JerryIntro, SilphCo_2F_Text_JerryDefeat
	msgbox SilphCo_2F_Text_JerryPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_23, SilphCo_2F_Text_Grunt1Intro, SilphCo_2F_Text_Grunt1Defeat
	msgbox SilphCo_2F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Connor::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_CONNOR, SilphCo_2F_Text_ConnorIntro, SilphCo_2F_Text_ConnorDefeat
	msgbox SilphCo_2F_Text_ConnorPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_FloorSign::
	msgbox SilphCo_2F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_2F_Text_Grunt2Intro:
	.string "Hey, kid!\n"
	.string "What are you wandering here for?$"

SilphCo_2F_Text_Grunt2Defeat:
	.string "I goofed!$"

SilphCo_2F_Text_Grunt2PostBattle:
	.string "SILPH CO. will be associated with\n"
	.string "TEAM ROCKET!$"

SilphCo_2F_Text_JerryIntro:
	.string "It's off-limits here!\n"
	.string "Go home!$"

SilphCo_2F_Text_JerryDefeat:
	.string "You're good.$"

SilphCo_2F_Text_JerryPostBattle:
	.string "Can you solve the maze in here?\n"
	.string "It's not easy, I tell you!$"

SilphCo_2F_Text_Grunt1Intro:
	.string "No kids are allowed in here!$"

SilphCo_2F_Text_Grunt1Defeat:
	.string "Tough!$"

SilphCo_2F_Text_Grunt1PostBattle:
	.string "Diamond-shaped tiles are teleport\n"
	.string "blocks.\p"
	.string "They're transporters for this\n"
	.string "high-tech building.$"

SilphCo_2F_Text_ConnorIntro:
	.string "Help!\n"
	.string "I'm a SILPH employee.$"

SilphCo_2F_Text_ConnorDefeat:
	.string "How did you know\n"
	.string "I was a ROCKET?$"

SilphCo_2F_Text_ConnorPostBattle:
	.string "I work for both SILPH and TEAM\n"
	.string "ROCKET.$"

SilphCo_2F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "2F$"
@ END ditto:import_frlg_events
