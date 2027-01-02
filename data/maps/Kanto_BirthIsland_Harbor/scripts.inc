
@ Project Ditto: the way back from Birth Island, always open.
@ Project Ditto: NEW LINE for Sasha's review.
Kanto_BirthIsland_Harbor_EventScript_Sailor::
	lock
	faceplayer
	msgbox Kanto_BirthIsland_Harbor_Text_SailBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Kanto_BirthIsland_Harbor_EventScript_Stay
	setvar VAR_0x8004, DITTO_SEA_BIRTH
	setvar VAR_0x8006, DITTO_SEA_SEVEN
	goto DittoSeagallop_Sail
	end

Kanto_BirthIsland_Harbor_EventScript_Stay::
	release
	end

Kanto_BirthIsland_Harbor_Text_SailBack:
	.string "Ahoy! Shall I take you back to\n"
	.string "SEVEN ISLAND?$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for BirthIsland_Harbor, translated by tools/ditto/import_frlg_events.py.

Kanto_BirthIsland_Harbor_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
