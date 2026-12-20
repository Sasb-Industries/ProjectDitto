@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_1F_Room6, translated by tools/ditto/import_frlg_events.py.

SSAnne_1F_Room6_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (heals the party: special HealPlayerParty; FireRed SSAnne_1F_Room6_EventScript_Woman)
SSAnne_1F_Room6_EventScript_Woman::
	msgbox SSAnne_1F_Room6_Text_TakeAShortRest_Placeholder, MSGBOX_NPC
	end

SSAnne_1F_Room6_Text_TakeAShortRest_Placeholder:
	.string "You look tired. Would you like to\n"
	.string "take a short rest?$"
@ END ditto:import_frlg_events
