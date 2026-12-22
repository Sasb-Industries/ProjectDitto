@ Hand-written (Project Ditto, Johto area 3): the Name Rater is Emerald's (Slateport's), with its own lines.
GoldenrodNameRater::
	goto SlateportCity_NameRatersHouse_EventScript_NameRater
	end

GoldenrodNameRater_Radio::
	@ Project Ditto: NEW LINE for Sasha's review (Crystal's radio shows a live broadcast; this game has no radio)
	msgbox GoldenrodNameRater_Text_Radio, MSGBOX_SIGN
	end

GoldenrodNameRater_Text_Radio:
	.string "It's a radio. It's only playing static.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodNameRater, translated by tools/ditto/import_crystal_events.py.

GoldenrodNameRater_MapScripts::
	.byte 0

GoldenrodNameRater_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf
@ END ditto:import_crystal_events
