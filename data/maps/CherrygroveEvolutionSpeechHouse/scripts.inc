@ Project Ditto: NEW LINE for Sasha's review
CherrygroveEvolutionSpeechHouse_YoungsterScript::
	lock
	msgbox CherrygroveEvolutionSpeechHouse_Text_MyEevee, MSGBOX_DEFAULT
	release
	end

CherrygroveEvolutionSpeechHouse_Text_MyEevee:
	.string "My EEVEE grew up one morning and\n"
	.string "turned into an ESPEON!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveEvolutionSpeechHouse, translated by tools/ditto/import_crystal_events.py.

CherrygroveEvolutionSpeechHouse_MapScripts::
	.byte 0

CherrygroveEvolutionSpeechHouse_LassScript::
	lock
	msgbox CherrygroveEvolutionSpeechHouse_LassText, MSGBOX_DEFAULT
	release
	end

CherrygroveEvolutionSpeechHouse_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

CherrygroveEvolutionSpeechHouse_LassText:
	.string "POKéMON change?\p"
	.string "I would be shocked if one did that!$"
@ END ditto:import_crystal_events
