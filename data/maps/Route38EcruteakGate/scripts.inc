@ Project Ditto: NEW LINE for Sasha's review
Route38EcruteakGate_OfficerText:
	.string "Where did you say you're from?\p"
	.string "LITTLEROOT TOWN? That's in HOENN,\n"
	.string "isn't it?\p"
	.string "You've come a long way to get here.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route38EcruteakGate, translated by tools/ditto/import_crystal_events.py.

Route38EcruteakGate_MapScripts::
	.byte 0

Route38EcruteakGate_OfficerScript::
	msgbox Route38EcruteakGate_OfficerText, MSGBOX_NPC
	end
@ END ditto:import_crystal_events
