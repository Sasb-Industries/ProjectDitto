ElmsHouse_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for ElmsHouse, translated by tools/ditto/import_crystal_events.py.

ElmsHouse_ElmsWife::
	msgbox ElmsHouse_ElmsWifeText, MSGBOX_NPC
	end

ElmsHouse_ElmsSon::
	msgbox ElmsHouse_ElmsSonText, MSGBOX_NPC
	end

ElmsHouse_PC::
	msgbox ElmsHouse_PCText, MSGBOX_SIGN
	end

ElmsHouse_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

ElmsHouse_ElmsWifeText:
	.string "Hi, {PLAYER}! My husband's always\p"
	.string "so busy--I hope he's OK.\p"
	.string "When he's caught up in his POKéMON\p"
	.string "research, he even forgets to eat.$"

ElmsHouse_ElmsSonText:
	.string "When I grow up, I'm going to help my dad!\p"
	.string "I'm going to be a great POKéMON\n"
	.string "professor!$"

ElmsHouse_PCText:
	.string "POKéMON. Where do they come from?\p"
	.string "Where are they going?\p"
	.string "Why has no one ever witnessed a\n"
	.string "POKéMON's birth?\p"
	.string "I want to know! I will dedicate my\p"
	.string "life to the study of POKéMON!\p"
	.string "…\p"
	.string "It's a part of PROF.ELM's re-search\n"
	.string "papers.$"
@ END ditto:import_crystal_events
