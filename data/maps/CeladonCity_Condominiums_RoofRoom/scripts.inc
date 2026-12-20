@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Condominiums_RoofRoom, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Condominiums_RoofRoom_MapScripts::
	.byte 0

CeladonCity_Condominiums_RoofRoom_EventScript_BlackBelt::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_TheresNothingIDontKnow, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed CeladonCity_Condominiums_RoofRoom_EventScript_EeveeBall)
CeladonCity_Condominiums_RoofRoom_EventScript_EeveeBall::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_ObtainedAnEevee_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed CeladonCity_Condominiums_RoofRoom_EventScript_Blackboard)
CeladonCity_Condominiums_RoofRoom_EventScript_Blackboard::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_WirelessAdapterLecture_Placeholder, MSGBOX_SIGN
	end

CeladonCity_Condominiums_RoofRoom_EventScript_TMsPamphlet::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_PamphletOnTMs, MSGBOX_SIGN
	end

CeladonCity_Condominiums_RoofRoom_Text_TheresNothingIDontKnow:
	.string "There is nothing that I don't know,\n"
	.string "like I wrote on the blackboard.\p"
	.string "I know about the world of POKéMON\n"
	.string "in your GAME BOY ADVANCE!\p"
	.string "Get together with your friends and\n"
	.string "enjoy trading POKéMON!$"

CeladonCity_Condominiums_RoofRoom_Text_ObtainedAnEevee_Placeholder:
	.string "{PLAYER} obtained an EEVEE!$"

CeladonCity_Condominiums_RoofRoom_Text_WirelessAdapterLecture_Placeholder:
	.string "POKéMON Lecture$"

CeladonCity_Condominiums_RoofRoom_Text_PamphletOnTMs:
	.string "It's a pamphlet on TMs.\p"
	.string "… …\p"
	.string "There are fifty TMs in all.\p"
	.string "There are also seven HMs that\n"
	.string "can be used repeatedly.\p"
	.string "SILPH CO.$"
@ END ditto:import_frlg_events
