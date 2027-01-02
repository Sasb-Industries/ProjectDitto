@ Hand-written (Project Ditto, Johto area 3): see GoldenrodNameRater for the radio.
GoldenrodPPSpeechHouse_Radio::
	@ Project Ditto: NEW LINE for Sasha's review (Crystal's radio shows a live broadcast; this game has no radio)
	msgbox GoldenrodPPSpeechHouse_Text_Radio, MSGBOX_SIGN
	end

GoldenrodPPSpeechHouse_Text_Radio:
	.string "It's a radio. It's only playing static.$"

@ Project Ditto: NEW LINE for Sasha's review (no PP lesson)
GoldenrodPPSpeechHouse_FisherText:
	.string "I once battled so long that my POKéMON\n"
	.string "ran clean out of PP.\p"
	.string "We both just stood there, staring.$"

@ Project Ditto: NEW LINE for Sasha's review (no PP lesson)
GoldenrodPPSpeechHouse_LassText:
	.string "His stories get longer every time.\p"
	.string "Yesterday that battle lasted three\n"
	.string "days!$"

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
@ END ditto:import_crystal_events
