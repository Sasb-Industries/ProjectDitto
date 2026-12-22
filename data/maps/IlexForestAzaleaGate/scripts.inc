@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for IlexForestAzaleaGate, translated by tools/ditto/import_crystal_events.py.

IlexForestAzaleaGate_MapScripts::
	.byte 0

IlexForestAzaleaGate_OfficerScript::
	msgbox IlexForestAzaleaGate_OfficerText, MSGBOX_NPC
	end

IlexForestAzaleaGate_GrannyScript::
	msgbox IlexForestAzaleaGate_GrannyText, MSGBOX_NPC
	end

IlexForestAzaleaGate_OfficerText:
	.string "ILEX FOREST is big. Be careful! Don't\n"
	.string "get lost.$"

IlexForestAzaleaGate_GrannyText:
	.string "The FOREST is watched over by its\n"
	.string "protector.\p"
	.string "Stay out of mischief!$"
@ END ditto:import_crystal_events
