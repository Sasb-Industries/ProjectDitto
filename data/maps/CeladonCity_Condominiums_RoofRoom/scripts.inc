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

@ Project Ditto: NEW LINE for Sasha's review
CeladonCity_Condominiums_RoofRoom_EventScript_Blackboard::
	msgbox CeladonCity_Condominiums_RoofRoom_Blackboard_Line, MSGBOX_SIGN
	end

CeladonCity_Condominiums_RoofRoom_Blackboard_Line:
	.string "A lecture about link play was written\n"
	.string "here. It has been half rubbed out.$"

@ Project Ditto: the story teller in Celadon Mansion's roof house (Crystal's CeladonMansionRoofHouse),
@ who gives CURSE (TM58) after dark. Crystal's text, numbered for this game.
CeladonCity_Condominiums_RoofRoom_EventScript_StoryTeller::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_TM_GOT_CURSE, CeladonCity_Condominiums_RoofRoom_EventScript_GotCurse
	msgbox CeladonCity_Condominiums_RoofRoom_Text_StoryIntro, MSGBOX_DEFAULT
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, CeladonCity_Condominiums_RoofRoom_EventScript_NotNight
	msgbox CeladonCity_Condominiums_RoofRoom_Text_Story, MSGBOX_DEFAULT
	checkitemspace ITEM_TM58
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_Condominiums_RoofRoom_EventScript_NoRoomCurse
	giveitem ITEM_TM58
	setflag FLAG_JOHTO_TM_GOT_CURSE
CeladonCity_Condominiums_RoofRoom_EventScript_GotCurse::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_Curse, MSGBOX_DEFAULT
	release
	end

CeladonCity_Condominiums_RoofRoom_EventScript_NotNight::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_NotNight, MSGBOX_DEFAULT
	release
	end

CeladonCity_Condominiums_RoofRoom_EventScript_NoRoomCurse::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_NoRoomCurse, MSGBOX_DEFAULT
	release
	end

CeladonCity_Condominiums_RoofRoom_Text_StoryIntro:
	.string "Let me recount a terrifying tale…$"

CeladonCity_Condominiums_RoofRoom_Text_NotNight:
	.string "Then again, it's not as scary while\n"
	.string "it's still light outside.\p"
	.string "Come back after sunset, OK?$"

CeladonCity_Condominiums_RoofRoom_Text_Story:
	.string "Once upon a time, there was a little\n"
	.string "boy who was given a new BICYCLE…\p"
	.string "He wanted to try it right away…\p"
	.string "He was having so much fun that he\n"
	.string "didn't notice the sun had set…\p"
	.string "While riding home in the pitch-black\n"
	.string "night, the bike suddenly slowed!\p"
	.string "The pedals became heavy!\p"
	.string "When he stopped pedaling, the bike\n"
	.string "began slipping backwards!\p"
	.string "It was as if the bike were cursed and\n"
	.string "trying to drag him into oblivion!\p"
	.string "… … …\p"
	.string "SHRIEEEEK!\p"
	.string "The boy had been riding uphill on\n"
	.string "CYCLING ROAD!\p"
	.string "… Ba-dum ba-dum!\p"
	.string "For listening so patiently, you may\n"
	.string "take this!$"

CeladonCity_Condominiums_RoofRoom_Text_Curse:
	.string "TM58 is CURSE.\p"
	.string "It's a terrifying move that slowly\n"
	.string "whittles down the victim's HP.$"

@ Project Ditto: NEW LINE for Sasha's review
CeladonCity_Condominiums_RoofRoom_Text_NoRoomCurse:
	.string "Your BAG has no room for it.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Condominiums_RoofRoom, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Condominiums_RoofRoom_MapScripts::
	.byte 0

CeladonCity_Condominiums_RoofRoom_EventScript_BlackBelt::
	msgbox CeladonCity_Condominiums_RoofRoom_Text_TheresNothingIDontKnow, MSGBOX_NPC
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

CeladonCity_Condominiums_RoofRoom_Text_PamphletOnTMs:
	.string "It's a pamphlet on TMs.\p"
	.string "… …\p"
	.string "There are fifty TMs in all.\p"
	.string "There are also seven HMs that\n"
	.string "can be used repeatedly.\p"
	.string "SILPH CO.$"
@ END ditto:import_frlg_events
