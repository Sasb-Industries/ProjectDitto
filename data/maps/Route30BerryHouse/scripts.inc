@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route30BerryHouse, translated by tools/ditto/import_crystal_events.py.

Route30BerryHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route30BerryHousePokefanMScript)
Route30BerryHouse_PokefanMScript::
	msgbox Route30BerryHouse_Route30BerrySpeechHouseMonEatBerriesText_Placeholder, MSGBOX_NPC
	end

Route30BerryHouse_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

Route30BerryHouse_Route30BerrySpeechHouseMonEatBerriesText_Placeholder:
	.string "You know, POKéMON eat BERRIES.$"
@ END ditto:import_crystal_events
