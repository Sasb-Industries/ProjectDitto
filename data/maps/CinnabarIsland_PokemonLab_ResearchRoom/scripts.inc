
@ FireRed's one-time Metronome tutor (Emerald's tutor system; texts in data/scripts/ditto_kanto_tutors.inc).
CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_METRONOME
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor_Taught
	msgbox DittoKanto_Tutor_Text_MetronomeTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_METRONOME
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor_Declined
	msgbox DittoKanto_Tutor_Text_MetronomeWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_METRONOME
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_METRONOME
	special DittoTutorCountLesson
CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor_Taught::
	msgbox DittoKanto_Tutor_Text_MetronomeTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_METRONOME
	call MoveTutor_EventScript_SayIfSpent
	release
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor_Declined::
	msgbox DittoKanto_Tutor_Text_MetronomeDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonLab_ResearchRoom, translated by tools/ditto/import_frlg_events.py.

CinnabarIsland_PokemonLab_ResearchRoom_MapScripts::
	.byte 0

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Scientist::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_AmberPipe::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Computer::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons:
	.string "EEVEE can evolve into one of three\n"
	.string "kinds of POKéMON.$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe:
	.string "An amber pipe!$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail:
	.string "There's an e-mail message.\p"
	.string "… … …\p"
	.string "There are three legendary bird\n"
	.string "POKéMON.\p"
	.string "They are ARTICUNO, ZAPDOS, and\n"
	.string "MOLTRES.\p"
	.string "Their whereabouts are unknown.\p"
	.string "We plan to explore the cavern\n"
	.string "close to CERULEAN.\p"
	.string "From: POKéMON RESEARCH TEAM…$"
@ END ditto:import_frlg_events
