@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route28SteelWingHouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route28SteelWingHouseNoopScene

Route28SteelWingHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Celebrity)
Route28SteelWingHouse_Celebrity::
	msgbox Route28SteelWingHouse_CelebrityText1_Placeholder, MSGBOX_NPC
	end

Route28SteelWingHouse_CelebritysFearow::
	lock
	playmoncry SPECIES_FEAROW, CRY_MODE_NORMAL
	msgbox Route28SteelWingHouse_CelebritysFearowText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route28SteelWingHouse_CelebrityHouseBookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

Route28SteelWingHouse_CelebrityText1_Placeholder:
	.string "Oh, dear. You've found me.$"

Route28SteelWingHouse_CelebritysFearowText:
	.string "FEAROW: Feero!$"
@ END ditto:import_crystal_events
