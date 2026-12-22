
@ In-game trade (FireRed VermilionCity_House2_EventScript_Elyssa), INGAME_TRADE_FARFETCHD; subroutines in data/scripts/ditto_kanto_trades.inc.
VermilionCity_House2_EventScript_Elyssa::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_FARFETCHD
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_CHDING, VermilionCity_House2_EventScript_Elyssa_Done
	msgbox DittoKanto_Trade_Text_DoYouHaveWant, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VermilionCity_House2_EventScript_Elyssa_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, VermilionCity_House2_EventScript_Elyssa_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, VermilionCity_House2_EventScript_Elyssa_Wrong
	msgbox DittoKanto_Trade_Text_YoureAPal, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_CHDING
	release
	end

VermilionCity_House2_EventScript_Elyssa_Declined::
	msgbox DittoKanto_Trade_Text_ThatsTooBad, MSGBOX_DEFAULT
	release
	end

VermilionCity_House2_EventScript_Elyssa_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_ThisIsNoMon, MSGBOX_DEFAULT
	release
	end

VermilionCity_House2_EventScript_Elyssa_Done::
	msgbox DittoKanto_Trade_Text_HowIsMyOldMon, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VermilionCity_House2, translated by tools/ditto/import_frlg_events.py.

VermilionCity_House2_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
