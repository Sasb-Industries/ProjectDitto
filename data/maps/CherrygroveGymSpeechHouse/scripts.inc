@ Project Ditto: NEW LINE for Sasha's review (Crystal tells a beginner what GYMs are)
CherrygroveGymSpeechHouse_PokefanMScript::
	msgbox CherrygroveGymSpeechHouse_Text_YourBadges, MSGBOX_NPC
	end

CherrygroveGymSpeechHouse_Text_YourBadges:
	.string "All those BADGES from HOENN and\n"
	.string "KANTO? My, my!\p"
	.string "JOHTO has GYMS of its own. I want to\n"
	.string "see how you stack up!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveGymSpeechHouse, translated by tools/ditto/import_crystal_events.py.

CherrygroveGymSpeechHouse_MapScripts::
	.byte 0

CherrygroveGymSpeechHouse_BugCatcherScript::
	msgbox CherrygroveGymSpeechHouse_BugCatcherText, MSGBOX_NPC
	end

CherrygroveGymSpeechHouse_Bookshelf::
	goto DittoJohto_EventScript_PictureBookshelf

CherrygroveGymSpeechHouse_BugCatcherText:
	.string "When I get older, I'm going to be a GYM\n"
	.string "LEADER!\p"
	.string "I make my POKéMON battle with my\n"
	.string "friend's to make them tougher!$"
@ END ditto:import_crystal_events
