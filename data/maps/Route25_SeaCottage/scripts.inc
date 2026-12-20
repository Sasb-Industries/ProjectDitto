@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route25_SeaCottage, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION Route25_SeaCottage_OnTransition

Route25_SeaCottage_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on RETURN_AFTER_SS_TICKET; FireRed Route25_SeaCottage_EventScript_Bill)
Route25_SeaCottage_EventScript_Bill::
	msgbox Route25_SeaCottage_Text_CheckOutRareMonsOnPC_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on RETURN_AFTER_SS_TICKET; FireRed Route25_SeaCottage_EventScript_Computer)
Route25_SeaCottage_EventScript_Computer::
	msgbox Route25_SeaCottage_Text_TeleporterIsDisplayed_Placeholder, MSGBOX_SIGN
	end

Route25_SeaCottage_Text_CheckOutRareMonsOnPC_Placeholder:
	.string "BILL: Feel like checking out some\n"
	.string "of my rare POKéMON on my PC?$"

Route25_SeaCottage_Text_TeleporterIsDisplayed_Placeholder:
	.string "TELEPORTER is displayed on the PC\n"
	.string "monitor.$"
@ END ditto:import_frlg_events
