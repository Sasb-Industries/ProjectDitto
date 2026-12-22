
@ In-game trade (FireRed CeruleanCity_House3_EventScript_Dontae), INGAME_TRADE_JYNX; subroutines in data/scripts/ditto_kanto_trades.inc.
CeruleanCity_House3_EventScript_Dontae::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_JYNX
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_ZYNX, CeruleanCity_House3_EventScript_Dontae_Done
	msgbox DittoKanto_Trade_Text_DoYouHaveWould, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeruleanCity_House3_EventScript_Dontae_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, CeruleanCity_House3_EventScript_Dontae_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, CeruleanCity_House3_EventScript_Dontae_Wrong
	msgbox DittoKanto_Trade_Text_Thanks, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_ZYNX
	release
	end

CeruleanCity_House3_EventScript_Dontae_Declined::
	msgbox DittoKanto_Trade_Text_WellIfYouDont, MSGBOX_DEFAULT
	release
	end

CeruleanCity_House3_EventScript_Dontae_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_ThisIsntMon, MSGBOX_DEFAULT
	release
	end

CeruleanCity_House3_EventScript_Dontae_Done::
	msgbox DittoKanto_Trade_Text_HasGrownStronger, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity_House3, translated by tools/ditto/import_frlg_events.py.

CeruleanCity_House3_MapScripts::
	.byte 0

CeruleanCity_House3_EventScript_OldWoman::
	msgbox CeruleanCity_House3_Text_PleaseTradeWithMyHusband, MSGBOX_NPC
	end

CeruleanCity_House3_Text_PleaseTradeWithMyHusband:
	.string "My husband likes trading POKéMON.\p"
	.string "You're collecting POKéMON for your\n"
	.string "POKéDEX, aren't you?\p"
	.string "Would you please trade with him?$"
@ END ditto:import_frlg_events
