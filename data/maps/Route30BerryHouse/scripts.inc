@ Project Ditto: the berry house gives one LUM BERRY (Crystal's BERRY, upgraded for a level 50 team).
Route30BerryHouse_PokefanMScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_BERRY, Route30BerryHouse_EventScript_GotBerry
	msgbox Route30BerryHouse_EatBerries, MSGBOX_DEFAULT
	checkitemspace ITEM_LUM_BERRY
	goto_if_eq VAR_RESULT, FALSE, Route30BerryHouse_EventScript_NoRoom
	giveitem ITEM_LUM_BERRY
	setflag FLAG_JOHTO_A1_GOT_BERRY
Route30BerryHouse_EventScript_GotBerry::
	msgbox Route30BerryHouse_CheckTrees, MSGBOX_DEFAULT
	release
	end

Route30BerryHouse_EventScript_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
Route30BerryHouse_EatBerries:
	.string "My POKéMON was badly poisoned, and a\n"
	.string "LUM BERRY fixed it right up!\p"
	.string "Here. I'll share one with you!$"

@ Project Ditto: NEW LINE for Sasha's review
Route30BerryHouse_CheckTrees:
	.string "The trees around here bear again every\n"
	.string "day. Don't be a stranger!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route30BerryHouse, translated by tools/ditto/import_crystal_events.py.

Route30BerryHouse_MapScripts::
	.byte 0

Route30BerryHouse_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf
@ END ditto:import_crystal_events
