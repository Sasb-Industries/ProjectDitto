
@ Hand script (Project Ditto, Johto area 6). Crystal's Route43MahoganyGateOfficer.
Route43MahoganyGate_Officer::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, Route43MahoganyGate_OfficerRocketsCleared
	msgbox Route43MahoganyGate_Text_OfficerText, MSGBOX_DEFAULT
	release
	end

Route43MahoganyGate_OfficerRocketsCleared::
	msgbox Route43MahoganyGate_Text_OfficerRocketsClearedText, MSGBOX_DEFAULT
	release
	end

Route43MahoganyGate_Text_OfficerText:
	.string "Only people headed up to LAKE OF RAGE\n"
	.string "have been through here lately.$"

Route43MahoganyGate_Text_OfficerRocketsClearedText:
	.string "Nobody goes up to LAKE OF RAGE these\n"
	.string "days.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route43MahoganyGate, translated by tools/ditto/import_crystal_events.py.

Route43MahoganyGate_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
