@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FourIsland_House1, translated by tools/ditto/import_frlg_events.py.

FourIsland_House1_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed FourIsland_House1_EventScript_BodySlamTutor)
FourIsland_House1_EventScript_BodySlamTutor::
	msgbox FourIsland_House1_Text_BodySlamTeach_Placeholder, MSGBOX_NPC
	end

FourIsland_House1_EventScript_FatMan::
	msgbox FourIsland_House1_Text_YoureAwfullyHeavy, MSGBOX_NPC
	end

FourIsland_House1_Text_BodySlamTeach_Placeholder:
	.string "Ready?\n"
	.string "Boing!$"

FourIsland_House1_Text_YoureAwfullyHeavy:
	.string "There! Boing!\n"
	.string "You're awfully heavy!$"
@ END ditto:import_frlg_events
