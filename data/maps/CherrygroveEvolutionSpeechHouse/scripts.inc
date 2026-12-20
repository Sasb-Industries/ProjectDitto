@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveEvolutionSpeechHouse, translated by tools/ditto/import_crystal_events.py.

CherrygroveEvolutionSpeechHouse_MapScripts::
	.byte 0

CherrygroveEvolutionSpeechHouse_LassScript::
	lock
	msgbox CherrygroveEvolutionSpeechHouse_LassText, MSGBOX_DEFAULT
	release
	end

CherrygroveEvolutionSpeechHouse_YoungsterScript::
	lock
	msgbox CherrygroveEvolutionSpeechHouse_YoungsterText, MSGBOX_DEFAULT
	release
	end

CherrygroveEvolutionSpeechHouse_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

CherrygroveEvolutionSpeechHouse_LassText:
	.string "POKéMON change?\p"
	.string "I would be shocked if one did that!$"

CherrygroveEvolutionSpeechHouse_YoungsterText:
	.string "POKéMON gain expe-rience in battle\p"
	.string "and change their form.$"
@ END ditto:import_crystal_events
