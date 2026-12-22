@ Project Ditto: FireRed's sailor, back to Vermilion only. Nothing sails here yet, but whoever
@ arrives must be able to leave.
Kanto_BirthIsland_Harbor_EventScript_Sailor::
	lock
	faceplayer
	message DittoSeagallop_Text_WhereTo
	waitmessage
	multichoice 17, 8, MULTI_KANTO_SEA_VERMILION, FALSE
	switch VAR_RESULT
	case 0, Kanto_BirthIsland_Harbor_EventScript_ToVermilion
	release
	end

Kanto_BirthIsland_Harbor_EventScript_ToVermilion::
	setvar VAR_0x8006, DITTO_SEA_VERMILION
	goto DittoSeagallop_Sail
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for BirthIsland_Harbor, translated by tools/ditto/import_frlg_events.py.

Kanto_BirthIsland_Harbor_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
