@ Project Ditto: FireRed's one-time SwordsDance tutor (Emerald's tutor system, as Kanto's other tutors).
SevenIsland_EventScript_SwordsDanceTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_SWORDS_DANCE
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, SevenIsland_EventScript_SwordsDanceTutor_Taught
	msgbox DittoKanto_Tutor_Text_SwordsDanceTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SevenIsland_EventScript_SwordsDanceTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_SWORDS_DANCE
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, SevenIsland_EventScript_SwordsDanceTutor_Declined
	msgbox DittoKanto_Tutor_Text_SwordsDanceWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_SWORDS_DANCE
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, SevenIsland_EventScript_SwordsDanceTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_SWORDS_DANCE
	special DittoTutorCountLesson
SevenIsland_EventScript_SwordsDanceTutor_Taught::
	msgbox DittoKanto_Tutor_Text_SwordsDanceTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_SWORDS_DANCE
	call MoveTutor_EventScript_SayIfSpent
	release
	end

SevenIsland_EventScript_SwordsDanceTutor_Declined::
	msgbox DittoKanto_Tutor_Text_SwordsDanceDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SevenIsland_OnTransition

SevenIsland_MapScripts::
	.byte 0

SevenIsland_EventScript_OldWoman::
	msgbox SevenIsland_Text_IslandsMadeInSevenDays, MSGBOX_NPC
	end

SevenIsland_EventScript_Scientist::
	msgbox SevenIsland_Text_IslandVirtuallyUntouched, MSGBOX_NPC
	end

SevenIsland_EventScript_IslandSign::
	msgbox SevenIsland_Text_IslandSign, MSGBOX_SIGN
	end

SevenIsland_Text_IslandsMadeInSevenDays:
	.string "These islands are called the SEVII\n"
	.string "ISLANDS because there are seven.\p"
	.string "…Or at least that's what the young\n"
	.string "people believe.\p"
	.string "The truth is, these islands are so\n"
	.string "named because they are said to\l"
	.string "have been made in seven days.$"

SevenIsland_Text_IslandVirtuallyUntouched:
	.string "This island has been left virtually\n"
	.string "untouched in its natural state.\p"
	.string "It could be a little difficult to\n"
	.string "hike around because of that.$"

SevenIsland_Text_IslandSign:
	.string "SEVEN ISLAND\n"
	.string "Quest Island of Infinity$"
@ END ditto:import_frlg_events
