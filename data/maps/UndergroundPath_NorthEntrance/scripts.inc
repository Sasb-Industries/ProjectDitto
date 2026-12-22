
@ In-game trade (FireRed UndergroundPath_NorthEntrance_EventScript_Saige), INGAME_TRADE_NIDORAN; subroutines in data/scripts/ditto_kanto_trades.inc.
UndergroundPath_NorthEntrance_EventScript_Saige::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_NIDORAN
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_MS_NIDO, UndergroundPath_NorthEntrance_EventScript_Saige_Done
	msgbox DittoKanto_Trade_Text_DoYouHaveWant, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, UndergroundPath_NorthEntrance_EventScript_Saige_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, UndergroundPath_NorthEntrance_EventScript_Saige_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, UndergroundPath_NorthEntrance_EventScript_Saige_Wrong
	msgbox DittoKanto_Trade_Text_YoureAPal, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_MS_NIDO
	release
	end

UndergroundPath_NorthEntrance_EventScript_Saige_Declined::
	msgbox DittoKanto_Trade_Text_ThatsTooBad, MSGBOX_DEFAULT
	release
	end

UndergroundPath_NorthEntrance_EventScript_Saige_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_ThisIsNoMon, MSGBOX_DEFAULT
	release
	end

UndergroundPath_NorthEntrance_EventScript_Saige_Done::
	msgbox DittoKanto_Trade_Text_HowIsMyOldMon, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for UndergroundPath_NorthEntrance, translated by tools/ditto/import_frlg_events.py.

UndergroundPath_NorthEntrance_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
