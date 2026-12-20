@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_1F_Room4, translated by tools/ditto/import_frlg_events.py.

SSAnne_1F_Room4_MapScripts::
	.byte 0

SSAnne_1F_Room4_EventScript_Woman::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, SSAnne_1F_Room4_EventScript_WomanPlayerMale
	msgbox SSAnne_1F_Room4_Text_WaitressCherryPiePlease
	release
	end

SSAnne_1F_Room4_EventScript_WomanPlayerMale::
	msgbox SSAnne_1F_Room4_Text_WaiterCherryPiePlease
	release
	end

SSAnne_1F_Room4_Text_WaitressCherryPiePlease:
	.string "Waitress, I would like a cherry\n"
	.string "pie, please!$"

SSAnne_1F_Room4_Text_WaiterCherryPiePlease:
	.string "Waiter, I would like a cherry pie,\n"
	.string "please!$"
@ END ditto:import_frlg_events
