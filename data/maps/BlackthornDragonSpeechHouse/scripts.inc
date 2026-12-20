@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornDragonSpeechHouse, translated by tools/ditto/import_crystal_events.py.

BlackthornDragonSpeechHouse_MapScripts::
	.byte 0

BlackthornDragonSpeechHouse_GrannyScript::
	msgbox BlackthornDragonSpeechHouse_GrannyText, MSGBOX_NPC
	end

BlackthornDragonSpeechHouse_DratiniScript::
	lock
	playmoncry SPECIES_DRATINI, CRY_MODE_NORMAL
	msgbox BlackthornDragonSpeechHouse_DratiniText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BlackthornDragonSpeechHouse_GrannyText:
	.string "A clan of trainers who can freely\n"
	.string "command dragons live right here in\l"
	.string "BLACKTHORN.\p"
	.string "As a result, there are many legends\n"
	.string "about dragons in this town.$"

BlackthornDragonSpeechHouse_DratiniText:
	.string "DRATINI: Draa!$"
@ END ditto:import_crystal_events
