@ Project Ditto: FireRed's one-time BodySlam tutor (Emerald's tutor system, as Kanto's other tutors).
FourIsland_House1_EventScript_BodySlamTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_BODY_SLAM
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, FourIsland_House1_EventScript_BodySlamTutor_Taught
	msgbox DittoKanto_Tutor_Text_BodySlamTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FourIsland_House1_EventScript_BodySlamTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_BODY_SLAM
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, FourIsland_House1_EventScript_BodySlamTutor_Declined
	msgbox DittoKanto_Tutor_Text_BodySlamWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_BODY_SLAM
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, FourIsland_House1_EventScript_BodySlamTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_BODY_SLAM
	special DittoTutorCountLesson
FourIsland_House1_EventScript_BodySlamTutor_Taught::
	msgbox DittoKanto_Tutor_Text_BodySlamTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_BODY_SLAM
	call MoveTutor_EventScript_SayIfSpent
	release
	end

FourIsland_House1_EventScript_BodySlamTutor_Declined::
	msgbox DittoKanto_Tutor_Text_BodySlamDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FourIsland_House1, translated by tools/ditto/import_frlg_events.py.

FourIsland_House1_MapScripts::
	.byte 0

FourIsland_House1_EventScript_FatMan::
	msgbox FourIsland_House1_Text_YoureAwfullyHeavy, MSGBOX_NPC
	end

FourIsland_House1_Text_YoureAwfullyHeavy:
	.string "There! Boing!\n"
	.string "You're awfully heavy!$"
@ END ditto:import_frlg_events
