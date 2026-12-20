@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route15_WestEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route15_WestEntrance_2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (text with buffered strings; FireRed Route15_WestEntrance_2F_EventScript_Aide)
Route15_WestEntrance_2F_EventScript_Aide::
	msgbox Route15_WestEntrance_2F_Text_GiveItemIfCaughtEnough_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed Route15_WestEntrance_2F_EventScript_LeftBinoculars)
Route15_WestEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route15_WestEntrance_2F_Text_LargeShiningBird_Placeholder, MSGBOX_SIGN
	end

Route15_WestEntrance_2F_EventScript_RightBinoculars::
	msgbox Route15_WestEntrance_2F_Text_SmallIslandOnHorizon, MSGBOX_SIGN
	end

Route15_WestEntrance_2F_Text_GiveItemIfCaughtEnough_Placeholder:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.$"

Route15_WestEntrance_2F_Text_LargeShiningBird_Placeholder:
	.string "Let's see what the binoculars have\n"
	.string "to show…$"

Route15_WestEntrance_2F_Text_SmallIslandOnHorizon:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "It looks like a small island on\n"
	.string "the horizon!$"
@ END ditto:import_frlg_events
