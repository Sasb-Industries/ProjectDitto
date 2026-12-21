@ Project Ditto: the berry house gives one ORAN BERRY (Crystal's BERRY).
Route30BerryHouse_PokefanMScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_BERRY, Route30BerryHouse_EventScript_GotBerry
	msgbox Route30BerryHouse_EatBerries, MSGBOX_DEFAULT
	checkitemspace ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, Route30BerryHouse_EventScript_NoRoom
	giveitem ITEM_ORAN_BERRY
	setflag FLAG_JOHTO_A1_GOT_BERRY
Route30BerryHouse_EventScript_GotBerry::
	msgbox Route30BerryHouse_CheckTrees, MSGBOX_DEFAULT
	release
	end

Route30BerryHouse_EventScript_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

Route30BerryHouse_EatBerries:
	.string "You know, POKéMON eat BERRIES.\p"
	.string "Well, my POKéMON got healthier by eating\n"
	.string "a BERRY.\p"
	.string "Here. I'll share one with you!$"

Route30BerryHouse_CheckTrees:
	.string "Check trees for BERRIES. They just\n"
	.string "drop right off.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route30BerryHouse, translated by tools/ditto/import_crystal_events.py.

Route30BerryHouse_MapScripts::
	.byte 0

Route30BerryHouse_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf
@ END ditto:import_crystal_events
