
@ FireRed's Nidoran house.
PewterCity_House1_EventScript_LittleBoy::
	lock
	faceplayer
	msgbox PewterCity_House1_Text_Sit, MSGBOX_DEFAULT
	call PewterCity_House1_EventScript_Cry
	release
	end

PewterCity_House1_EventScript_Nidoran::
	lock
	faceplayer
	call PewterCity_House1_EventScript_Cry
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PewterCity_House1_EventScript_Cry::
	playmoncry SPECIES_NIDORAN_M, CRY_MODE_NORMAL
	msgbox PewterCity_House1_Text_Bowbow, MSGBOX_DEFAULT
	waitmoncry
	return

PewterCity_House1_Text_Sit:
	.string "NIDORAN, sit!$"

PewterCity_House1_Text_Bowbow:
	.string "NIDORAN♂: Bowbow!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PewterCity_House1, translated by tools/ditto/import_frlg_events.py.

PewterCity_House1_MapScripts::
	.byte 0

PewterCity_House1_EventScript_BaldingMan::
	msgbox PewterCity_House1_Text_TradeMonsAreFinicky, MSGBOX_NPC
	end

PewterCity_House1_Text_TradeMonsAreFinicky:
	.string "Our POKéMON's an outsider, so it's\n"
	.string "finicky and hard to handle.\p"
	.string "An outsider is a POKéMON that you\n"
	.string "get in a trade.\p"
	.string "It grows fast, but it may ignore an\n"
	.string "unskilled TRAINER in battle.\p"
	.string "If only we had some BADGES…$"
@ END ditto:import_frlg_events
