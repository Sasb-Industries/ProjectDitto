@ Project Ditto: Crystal's Celebrity, once. A PP MAX, not her TM (STEEL WING is sold in GOLDENROD
@ and lies free in KANTO's SAFARI ZONE).
Route28SteelWingHouse_Celebrity::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_LEFTOVER_GOT_STEEL_WING, Route28SteelWingHouse_CelebrityDone
	msgbox Route28SteelWingHouse_Text_Celebrity1, MSGBOX_DEFAULT
	checkitemspace ITEM_PP_MAX
	goto_if_eq VAR_RESULT, FALSE, Route28SteelWingHouse_CelebrityNoRoom
	giveitem ITEM_PP_MAX
	setflag FLAG_JOHTO_LEFTOVER_GOT_STEEL_WING
	release
	end

Route28SteelWingHouse_CelebrityNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

Route28SteelWingHouse_CelebrityDone::
	msgbox Route28SteelWingHouse_Text_Celebrity2, MSGBOX_DEFAULT
	release
	end

Route28SteelWingHouse_Text_Celebrity1:
	.string "Oh, dear. You've found me.\p"
	.string "Please don't tell anyone about me.\p"
	.string "I'll give you this for keeping my secret.\n"
	.string "Please?$"

Route28SteelWingHouse_Text_Celebrity2:
	.string "It's tough being a top celebrity.\p"
	.string "Everywhere I go, people chase me.\p"
	.string "I just want to be left alone…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route28SteelWingHouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route28SteelWingHouseNoopScene

Route28SteelWingHouse_MapScripts::
	.byte 0

Route28SteelWingHouse_CelebritysFearow::
	lock
	playmoncry SPECIES_FEAROW, CRY_MODE_NORMAL
	msgbox Route28SteelWingHouse_CelebritysFearowText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route28SteelWingHouse_CelebrityHouseBookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

Route28SteelWingHouse_CelebritysFearowText:
	.string "FEAROW: Feero!$"
@ END ditto:import_crystal_events
