@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4).
@ The gift EEVEE, at the top of this area's wild band (tools/ditto/kanto_levels.py,
@ stage "erika": 38-41), rounded to a multiple of 5 (Sasha, 2026-12-21), instead of FireRed's level 25.
CeladonCity_Condominiums_RoofRoom_EventScript_EeveeBall::
	lock
	faceplayer
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_EEVEE
	givemon SPECIES_EEVEE, 40
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, CeladonCity_Condominiums_RoofRoom_EventScript_GetEeveeParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, CeladonCity_Condominiums_RoofRoom_EventScript_GetEeveePC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

CeladonCity_Condominiums_RoofRoom_EventScript_GetEeveeParty::
	call CeladonCity_Condominiums_RoofRoom_EventScript_ObtainedEeveeFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeladonCity_Condominiums_RoofRoom_EventScript_GotEevee
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto CeladonCity_Condominiums_RoofRoom_EventScript_GotEevee
	end

CeladonCity_Condominiums_RoofRoom_EventScript_GetEeveePC::
	call CeladonCity_Condominiums_RoofRoom_EventScript_ObtainedEeveeFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeladonCity_Condominiums_RoofRoom_EventScript_EeveeTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto CeladonCity_Condominiums_RoofRoom_EventScript_EeveeTransferredToPC
	end

CeladonCity_Condominiums_RoofRoom_EventScript_EeveeTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto CeladonCity_Condominiums_RoofRoom_EventScript_GotEevee
	end

CeladonCity_Condominiums_RoofRoom_EventScript_ObtainedEeveeFanfare::
	removeobject LOCALID_EEVEE_POKEBALL
	playfanfare MUS_LEVEL_UP
	message CeladonCity_Condominiums_RoofRoom_Text_ObtainedAnEevee
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_EEVEE
	return

CeladonCity_Condominiums_RoofRoom_EventScript_GotEevee::
	release
	end

CeladonCity_Condominiums_RoofRoom_Text_ObtainedAnEevee:
	.string "{PLAYER} obtained an EEVEE!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Condominiums_RoofRoom, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Condominiums_RoofRoom_MapScripts::
	.byte 0

CeladonCity_Condominiums_RoofRoom_EventScript_BlackBelt::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_TheresNothingIDontKnow, MSGBOX_NPC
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
