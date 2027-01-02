IlexForestAzaleaGate_OfficerScript::
	msgbox IlexForestAzaleaGate_Text_Officer, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
IlexForestAzaleaGate_Text_Officer:
	.string "ILEX FOREST is big. Don't get lost.\p"
	.string "After dark, something glints in there.\n"
	.string "Some MOONLIGHT might show you what.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for IlexForestAzaleaGate, translated by tools/ditto/import_crystal_events.py.

IlexForestAzaleaGate_MapScripts::
	.byte 0

IlexForestAzaleaGate_GrannyScript::
	msgbox IlexForestAzaleaGate_GrannyText, MSGBOX_NPC
	end

IlexForestAzaleaGate_GrannyText:
	.string "The FOREST is watched over by its\n"
	.string "protector.\p"
	.string "Stay out of mischief!$"
@ END ditto:import_crystal_events
