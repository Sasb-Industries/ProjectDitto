@ Project Ditto: FireRed's sailor takes the player back to Vermilion (data/scripts/ditto_seagallop.inc
@ brings them here).
Kanto_NavelRock_Harbor_EventScript_Sailor::
	lock
	faceplayer
	message DittoSeagallop_Text_WhereTo
	waitmessage
	multichoice 17, 8, MULTI_KANTO_SEA_VERMILION, FALSE
	switch VAR_RESULT
	case 0, Kanto_NavelRock_Harbor_EventScript_ToVermilion
	release
	end

Kanto_NavelRock_Harbor_EventScript_ToVermilion::
	setvar VAR_0x8004, DITTO_SEA_NAVEL
	setvar VAR_0x8006, DITTO_SEA_VERMILION
	goto DittoSeagallop_Sail
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for NavelRock_Harbor, translated by tools/ditto/import_frlg_events.py.

Kanto_NavelRock_Harbor_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
