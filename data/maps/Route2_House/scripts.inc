
@ In-game trade (FireRed Route2_House_EventScript_Reyley), INGAME_TRADE_MR_MIME; subroutines in data/scripts/ditto_kanto_trades.inc.
Route2_House_EventScript_Reyley::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_MR_MIME
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_MIMIEN, Route2_House_EventScript_Reyley_Done
	msgbox DittoKanto_Trade_Text_LookingFor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route2_House_EventScript_Reyley_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, Route2_House_EventScript_Reyley_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, Route2_House_EventScript_Reyley_Wrong
	msgbox DittoKanto_Trade_Text_HeyThanks, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_MIMIEN
	release
	end

Route2_House_EventScript_Reyley_Declined::
	msgbox DittoKanto_Trade_Text_AwwOhWell, MSGBOX_DEFAULT
	release
	end

Route2_House_EventScript_Reyley_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_WhatThatsNoMon, MSGBOX_DEFAULT
	release
	end

Route2_House_EventScript_Reyley_Done::
	msgbox DittoKanto_Trade_Text_IsntMyOldMonGreat, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route2_House, translated by tools/ditto/import_frlg_events.py.

Route2_House_MapScripts::
	.byte 0

Route2_House_EventScript_Scientist::
	msgbox Route2_House_Text_FaintedMonsCanUseFieldMoves, MSGBOX_NPC
	end

Route2_House_Text_FaintedMonsCanUseFieldMoves:
	.string "A fainted POKéMON just has no\n"
	.string "energy left to battle.\p"
	.string "It can still use moves like CUT\n"
	.string "outside of battle.$"
@ END ditto:import_frlg_events
