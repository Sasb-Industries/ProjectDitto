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

@ Project Ditto placeholder: needs hand script (standard script Radio2Script; Crystal GoldenrodPPSpeechHouseRadio)
GoldenrodPPSpeechHouse_Radio::
	end

GoldenrodPPSpeechHouse_FisherText:
	.string "Once while I was battling, my\p"
	.string "POKéMON couldn't make any moves.\p"
	.string "The POWER POINTS, or PP, of its\p"
	.string "moves were all gone.$"

GoldenrodPPSpeechHouse_LassText:
	.string "Sometimes, a healthy POKéMON\p"
	.string "may be unable to use its moves.\p"
	.string "If that happens, heal it at a POKé MON\n"
	.string "CENTER or use an item.$"
@ END ditto:import_crystal_events
