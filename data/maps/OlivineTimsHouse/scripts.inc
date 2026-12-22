@ Project Ditto: Tim's trade, hand-scripted from Crystal (johto_scripting.md, area 5), through Emerald's
@ in-game trade (INGAME_TRADE_VOLTORB in include/constants/trade.h and src/data/trade.h):
@ a KRABBY for VOLTY the VOLTORB (OT TIM, ID 29189, holding a CHERI BERRY). Texts are Crystal's.
OlivineTimsHouse_Tim::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_TIM_TRADE_DONE, OlivineTimsHouse_TradeCompleted
	setvar VAR_0x8008, INGAME_TRADE_VOLTORB
	copyvar VAR_0x8004, VAR_0x8008
	specialvar VAR_RESULT, GetInGameTradeSpeciesInfo
	copyvar VAR_0x8009, VAR_RESULT
	msgbox OlivineTimsHouse_Text_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OlivineTimsHouse_DeclineTrade
	special ChoosePartyMon
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, OlivineTimsHouse_DeclineTrade
	copyvar VAR_0x8005, VAR_0x800A
	specialvar VAR_RESULT, GetTradeSpecies
	copyvar VAR_0x800B, VAR_RESULT
	goto_if_ne VAR_RESULT, VAR_0x8009, OlivineTimsHouse_NotRequestedMon
	copyvar VAR_0x8004, VAR_0x8008
	copyvar VAR_0x8005, VAR_0x800A
	special CreateInGameTradePokemon
	special DoInGameTradeScene
	msgbox OlivineTimsHouse_Text_Complete, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_TIM_TRADE_DONE
	release
	end

OlivineTimsHouse_DeclineTrade::
	msgbox OlivineTimsHouse_Text_Cancel, MSGBOX_DEFAULT
	release
	end

OlivineTimsHouse_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox OlivineTimsHouse_Text_Wrong, MSGBOX_DEFAULT
	release
	end

OlivineTimsHouse_TradeCompleted::
	msgbox OlivineTimsHouse_Text_After, MSGBOX_DEFAULT
	release
	end

OlivineTimsHouse_Text_Intro:
	.string "Hi, I'm looking for this POKéMON.\p"
	.string "If you have {STR_VAR_1}, would you\n"
	.string "trade it for my {STR_VAR_2}?$"

OlivineTimsHouse_Text_Cancel:
	.string "You don't have one either?\p"
	.string "Gee, that's really disappointing…$"

OlivineTimsHouse_Text_Wrong:
	.string "You don't have {STR_VAR_1}?\n"
	.string "That's too bad, then.$"

OlivineTimsHouse_Text_Complete:
	.string "Great! Thank you!\p"
	.string "I finally got my KRABBY.$"

OlivineTimsHouse_Text_After:
	.string "Hi! The KRABBY you traded me is\n"
	.string "doing great!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineTimsHouse, translated by tools/ditto/import_crystal_events.py.

OlivineTimsHouse_MapScripts::
	.byte 0

OlivineTimsHouse_TimsHouseBookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf
@ END ditto:import_crystal_events
