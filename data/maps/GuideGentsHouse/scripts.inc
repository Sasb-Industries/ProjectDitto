GuideGentsHouse_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GuideGentsHouse, translated by tools/ditto/import_crystal_events.py.

GuideGentsHouse_GuideGent::
	msgbox GuideGentsHouse_GuideGentText, MSGBOX_NPC
	end

GuideGentsHouse_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

GuideGentsHouse_GuideGentText:
	.string "When I was a wee lad, I was a hot-shot\n"
	.string "trainer!\p"
	.string "Here's a word of advice: Catch lots of\n"
	.string "POKéMON!\p"
	.string "Treat them all with kindness!$"
@ END ditto:import_crystal_events
