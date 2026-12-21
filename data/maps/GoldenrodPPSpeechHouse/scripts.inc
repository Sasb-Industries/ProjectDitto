@ Hand-written (Project Ditto, Johto area 3): see GoldenrodNameRater for the radio.
GoldenrodPPSpeechHouse_Radio::
	@ Project Ditto: NEW LINE for Sasha's review (Crystal's radio shows a live broadcast; this game has no radio)
	msgbox GoldenrodPPSpeechHouse_Text_Radio, MSGBOX_SIGN
	end

GoldenrodPPSpeechHouse_Text_Radio:
	.string "It's a radio. It's only playing static.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodPPSpeechHouse, translated by tools/ditto/import_crystal_events.py.

GoldenrodPPSpeechHouse_MapScripts::
	.byte 0

GoldenrodPPSpeechHouse_FisherScript::
	msgbox GoldenrodPPSpeechHouse_FisherText, MSGBOX_NPC
	end

GoldenrodPPSpeechHouse_LassScript::
	msgbox GoldenrodPPSpeechHouse_LassText, MSGBOX_NPC
	end

GoldenrodPPSpeechHouse_Bookshelf1::
	goto DittoJohto_EventScript_MagazineBookshelf

GoldenrodPPSpeechHouse_Bookshelf2::
	goto DittoJohto_EventScript_DifficultBookshelf

GoldenrodPPSpeechHouse_FisherText:
	.string "Once while I was battling, my POKéMON\n"
	.string "couldn't make any moves.\p"
	.string "The POWER POINTS, or PP, of its moves\n"
	.string "were all gone.$"

GoldenrodPPSpeechHouse_LassText:
	.string "Sometimes, a healthy POKéMON may be\n"
	.string "unable to use its moves.\p"
	.string "If that happens, heal it at a POKé MON\n"
	.string "CENTER or use an item.$"
@ END ditto:import_crystal_events
