@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PewterCity_House1, translated by tools/ditto/import_frlg_events.py.

PewterCity_House1_MapScripts::
	.byte 0

PewterCity_House1_EventScript_BaldingMan::
	msgbox PewterCity_House1_Text_TradeMonsAreFinicky, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: copyvar; FireRed PewterCity_House1_EventScript_LittleBoy)
PewterCity_House1_EventScript_LittleBoy::
	msgbox PewterCity_House1_Text_NidoranSit_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed PewterCity_House1_EventScript_Nidoran)
PewterCity_House1_EventScript_Nidoran::
	msgbox PewterCity_House1_Text_Nidoran_Placeholder, MSGBOX_NPC
	end

PewterCity_House1_Text_TradeMonsAreFinicky:
	.string "Our POKéMON's an outsider, so it's\n"
	.string "finicky and hard to handle.\p"
	.string "An outsider is a POKéMON that you\n"
	.string "get in a trade.\p"
	.string "It grows fast, but it may ignore an\n"
	.string "unskilled TRAINER in battle.\p"
	.string "If only we had some BADGES…$"

PewterCity_House1_Text_NidoranSit_Placeholder:
	.string "NIDORAN, sit!$"

PewterCity_House1_Text_Nidoran_Placeholder:
	.string "NIDORAN♂: Bowbow!$"
@ END ditto:import_frlg_events
