@ Project Ditto: hand-written so the line fits this game.
CeruleanCity_House2_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_TM28_FROM_ROCKET, CeruleanCity_House2_EventScript_HikerGotTM28
	msgbox CeruleanCity_House2_Text_RocketsStoleMyTM
	release
	end

CeruleanCity_House2_EventScript_HikerGotTM28::
	msgbox CeruleanCity_House2_Text_TeachDiglettDigWithoutTM
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
CeruleanCity_House2_Text_RocketsStoleMyTM:
	.string "Those miserable ROCKETS!\p"
	.string "Look what they've done to my\n"
	.string "house!\p"
	.string "They dug a hole right through the\n"
	.string "wall and stole one of my TMs!\p"
	.string "That cost me a bundle, it did!$"

CeruleanCity_House2_Text_TeachDiglettDigWithoutTM:
	.string "I figure what's lost is lost.\p"
	.string "I decided to teach DIGLETT how to\n"
	.string "DIG without a TM.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity_House2, translated by tools/ditto/import_frlg_events.py.

CeruleanCity_House2_MapScripts::
	.byte 0

CeruleanCity_House2_EventScript_Lass::
	msgbox CeruleanCity_House2_Text_TeamRocketTryingToDigIntoNoGood, MSGBOX_NPC
	end

CeruleanCity_House2_EventScript_WallHole::
	msgbox CeruleanCity_House2_Text_TeamRocketLeftWayOut, MSGBOX_SIGN
	end

CeruleanCity_House2_Text_TeamRocketTryingToDigIntoNoGood:
	.string "TEAM ROCKET must be trying to DIG\n"
	.string "their way into no good!$"

CeruleanCity_House2_Text_TeamRocketLeftWayOut:
	.string "TEAM ROCKET left a way out!$"
@ END ditto:import_frlg_events
