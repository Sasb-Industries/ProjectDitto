@ Project Ditto: FireRed's Cape Brink tutor: a lead VENUSAUR, CHARIZARD or BLASTOISE with full
@ friendship learns FRENZY PLANT, BLAST BURN or HYDRO CANNON, three times each (src/ditto_tutors.c).
TwoIsland_CapeBrink_House_EventScript_StarterTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_FRENZY_PLANT
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_ne VAR_RESULT, 0, TwoIsland_CapeBrink_House_EventScript_NotAll
	setvar VAR_0x8005, TUTOR_MOVE_BLAST_BURN
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_ne VAR_RESULT, 0, TwoIsland_CapeBrink_House_EventScript_NotAll
	setvar VAR_0x8005, TUTOR_MOVE_HYDRO_CANNON
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_ne VAR_RESULT, 0, TwoIsland_CapeBrink_House_EventScript_NotAll
	msgbox DittoKanto_Tutor_Text_FeelRejuvenated, MSGBOX_DEFAULT
	release
	end

TwoIsland_CapeBrink_House_EventScript_NotAll::
	goto_if_set FLAG_TEMP_2, TwoIsland_CapeBrink_House_EventScript_JustTaught
	bufferleadmonspeciesname STR_VAR_1
	msgbox DittoKanto_Tutor_Text_UltimateMoveThatMon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, DittoCapeBrinkMoveForLead
	goto_if_eq VAR_RESULT, FALSE, TwoIsland_CapeBrink_House_EventScript_Mistaken
	call TwoIsland_CapeBrink_House_EventScript_Jump
	copyvar VAR_0x8009, VAR_0x8005
	msgbox DittoKanto_Tutor_Text_AllowMeToTeachMonUltimateMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TwoIsland_CapeBrink_House_EventScript_Declined
	copyvar VAR_0x8005, VAR_0x8009
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, TwoIsland_CapeBrink_House_EventScript_Declined
	msgbox DittoKanto_Tutor_Text_LetMeConferUltimateMove, MSGBOX_DEFAULT
	copyvar VAR_0x8005, VAR_0x8009
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, TwoIsland_CapeBrink_House_EventScript_Declined
	copyvar VAR_0x8005, VAR_0x8009
	special DittoTutorCountLesson
	setflag FLAG_TEMP_2
	setvar VAR_0x8005, TUTOR_MOVE_FRENZY_PLANT
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_ne VAR_RESULT, 0, TwoIsland_CapeBrink_House_EventScript_Taught
	setvar VAR_0x8005, TUTOR_MOVE_BLAST_BURN
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_ne VAR_RESULT, 0, TwoIsland_CapeBrink_House_EventScript_Taught
	setvar VAR_0x8005, TUTOR_MOVE_HYDRO_CANNON
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_ne VAR_RESULT, 0, TwoIsland_CapeBrink_House_EventScript_Taught
	msgbox DittoKanto_Tutor_Text_PassedOnEverythingIKnow, MSGBOX_DEFAULT
	release
	end

TwoIsland_CapeBrink_House_EventScript_Taught::
	msgbox DittoKanto_Tutor_Text_TaughtMove, MSGBOX_DEFAULT
	copyvar VAR_0x8005, VAR_0x8009
	call MoveTutor_EventScript_SayIfSpent
	release
	end

TwoIsland_CapeBrink_House_EventScript_JustTaught::
	msgbox DittoKanto_Tutor_Text_MakeBestUseOfMove, MSGBOX_DEFAULT
	release
	end

TwoIsland_CapeBrink_House_EventScript_Declined::
	msgbox DittoKanto_Tutor_Text_YouRejectIt, MSGBOX_DEFAULT
	release
	end

TwoIsland_CapeBrink_House_EventScript_Mistaken::
	msgbox DittoKanto_Tutor_Text_JustMistaken, MSGBOX_DEFAULT
	release
	end

TwoIsland_CapeBrink_House_EventScript_Jump::
	applymovement VAR_LAST_TALKED, TwoIsland_CapeBrink_House_Movement_Jump
	waitmovement 0
	return

TwoIsland_CapeBrink_House_Movement_Jump:
	jump_in_place_down
	step_end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TwoIsland_CapeBrink_House, translated by tools/ditto/import_frlg_events.py.

TwoIsland_CapeBrink_House_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
