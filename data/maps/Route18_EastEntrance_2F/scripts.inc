
@ In-game trade (FireRed Route18_EastEntrance_2F_EventScript_Haden), INGAME_TRADE_LICKITUNG; subroutines in data/scripts/ditto_kanto_trades.inc.
Route18_EastEntrance_2F_EventScript_Haden::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_LICKITUNG
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_MARC, Route18_EastEntrance_2F_EventScript_Haden_Done
	msgbox DittoKanto_Trade_Text_LookingFor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route18_EastEntrance_2F_EventScript_Haden_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, Route18_EastEntrance_2F_EventScript_Haden_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, Route18_EastEntrance_2F_EventScript_Haden_Wrong
	msgbox DittoKanto_Trade_Text_HeyThanks, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_MARC
	release
	end

Route18_EastEntrance_2F_EventScript_Haden_Declined::
	msgbox DittoKanto_Trade_Text_AwwOhWell, MSGBOX_DEFAULT
	release
	end

Route18_EastEntrance_2F_EventScript_Haden_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_WhatThatsNoMon, MSGBOX_DEFAULT
	release
	end

Route18_EastEntrance_2F_EventScript_Haden_Done::
	msgbox DittoKanto_Trade_Text_IsntMyOldMonGreat, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route18_EastEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route18_EastEntrance_2F_MapScripts::
	.byte 0

Route18_EastEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route18_EastEntrance_2F_Text_PalletTownInWest, MSGBOX_SIGN
	end

Route18_EastEntrance_2F_EventScript_RightBinoculars::
	msgbox Route18_EastEntrance_2F_Text_PeopleSwimming, MSGBOX_SIGN
	end

Route18_EastEntrance_2F_Text_PalletTownInWest:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "PALLET TOWN is in the west.$"

Route18_EastEntrance_2F_Text_PeopleSwimming:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "There are people swimming.$"
@ END ditto:import_frlg_events
