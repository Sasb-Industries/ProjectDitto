@ Project Ditto: Kyle's trade (johto_scripting.md, area 1): his ONIX for a BELLSPROUT, as Crystal's
@ NPC_TRADE_KYLE (INGAME_TRADE_KYLE in src/data/trade.h). The words are Crystal's "collector"
@ dialogue set (_NPCTradeIntroText1 and the three after it), shortened to fit Emerald's box.
VioletKylesHouse_Kyle::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_KYLE_TRADE_DONE, VioletKylesHouse_EventScript_TradeCompleted
	setvar VAR_0x8008, INGAME_TRADE_KYLE
	copyvar VAR_0x8004, VAR_0x8008
	specialvar VAR_RESULT, GetInGameTradeSpeciesInfo
	copyvar VAR_0x8009, VAR_RESULT
	msgbox VioletKylesHouse_Text_KyleIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VioletKylesHouse_EventScript_DeclineTrade
	special ChoosePartyMon
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, VioletKylesHouse_EventScript_DeclineTrade
	copyvar VAR_0x8005, VAR_0x800A
	specialvar VAR_RESULT, GetTradeSpecies
	copyvar VAR_0x800B, VAR_RESULT
	goto_if_ne VAR_RESULT, VAR_0x8009, VioletKylesHouse_EventScript_NotRequestedMon
	copyvar VAR_0x8004, VAR_0x8008
	copyvar VAR_0x8005, VAR_0x800A
	special CreateInGameTradePokemon
	special DoInGameTradeScene
	msgbox VioletKylesHouse_Text_KyleComplete, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A1_KYLE_TRADE_DONE
	release
	end

VioletKylesHouse_EventScript_DeclineTrade::
	msgbox VioletKylesHouse_Text_KyleCancel, MSGBOX_DEFAULT
	release
	end

VioletKylesHouse_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox VioletKylesHouse_Text_KyleWrong, MSGBOX_DEFAULT
	release
	end

VioletKylesHouse_EventScript_TradeCompleted::
	msgbox VioletKylesHouse_Text_KyleAfter, MSGBOX_DEFAULT
	release
	end

VioletKylesHouse_Text_KyleIntro:
	.string "I collect POKéMON. Do you have\n"
	.string "{STR_VAR_1}?\p"
	.string "Want to trade it for my {STR_VAR_2}?$"

VioletKylesHouse_Text_KyleCancel:
	.string "You don't want to trade? Aww…$"

VioletKylesHouse_Text_KyleWrong:
	.string "Huh? That's not {STR_VAR_1}.\n"
	.string "What a letdown…$"

VioletKylesHouse_Text_KyleComplete:
	.string "Yay! I got myself {STR_VAR_1}!\n"
	.string "Thanks!$"

VioletKylesHouse_Text_KyleAfter:
	.string "Hi, how's my old {STR_VAR_2} doing?$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal explains obedience)
VioletKylesHouse_PokefanMScript::
	msgbox VioletKylesHouse_Text_MyBoy, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review (no trading lesson)
VioletKylesHouse_Text_MyBoy:
	.string "My boy would swap his own shoes for a\n"
	.string "POKéMON if anybody asked.\p"
	.string "So watch your feet while he's around!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletKylesHouse, translated by tools/ditto/import_crystal_events.py.

VioletKylesHouse_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
