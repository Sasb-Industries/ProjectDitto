CherrygroveGymSpeechHouse_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveGymSpeechHouse, translated by tools/ditto/import_crystal_events.py.

CherrygroveGymSpeechHouse_PokefanMScript::
	msgbox CherrygroveGymSpeechHouse_PokefanMText, MSGBOX_NPC
	end

CherrygroveGymSpeechHouse_BugCatcherScript::
	msgbox CherrygroveGymSpeechHouse_BugCatcherText, MSGBOX_NPC
	end

CherrygroveGymSpeechHouse_Bookshelf::
	goto DittoJohto_EventScript_PictureBookshelf

CherrygroveGymSpeechHouse_PokefanMText:
	.string "You're trying to see how good you\p"
	.string "are as a POKéMON trainer?\p"
	.string "You better visit the POKéMON GYMS\p"
	.string "all over JOHTO and collect BADGES.$"

CherrygroveGymSpeechHouse_BugCatcherText:
	.string "When I get older, I'm going to be a GYM\n"
	.string "LEADER!\p"
	.string "I make my POKéMON battle with my\p"
	.string "friend's to make them tougher!$"
@ END ditto:import_crystal_events
