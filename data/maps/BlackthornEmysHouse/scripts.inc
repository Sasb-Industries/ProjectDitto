@ Project Ditto: Emy's trade, hand-scripted from Crystal (johto_scripting.md, area 8): a female
@ DRAGONAIR for DORIS the DODRIO.
BlackthornEmysHouse_Emy::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A8_EMY_TRADE_DONE, BlackthornEmysHouse_TradeCompleted
	setvar VAR_0x8008, INGAME_TRADE_EMY
	copyvar VAR_0x8004, VAR_0x8008
	specialvar VAR_RESULT, GetInGameTradeSpeciesInfo
	copyvar VAR_0x8009, VAR_RESULT
	msgbox BlackthornEmysHouse_Text_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BlackthornEmysHouse_DeclineTrade
	special ChoosePartyMon
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, BlackthornEmysHouse_DeclineTrade
	copyvar VAR_0x8005, VAR_0x800A
	specialvar VAR_RESULT, GetTradeSpecies
	copyvar VAR_0x800B, VAR_RESULT
	goto_if_ne VAR_RESULT, VAR_0x8009, BlackthornEmysHouse_NotRequestedMon
	copyvar VAR_0x8005, VAR_0x800A
	specialvar VAR_RESULT, DittoIsChosenMonFemale
	goto_if_eq VAR_RESULT, FALSE, BlackthornEmysHouse_NotRequestedMon
	copyvar VAR_0x8004, VAR_0x8008
	copyvar VAR_0x8005, VAR_0x800A
	special CreateInGameTradePokemon
	special DoInGameTradeScene
	msgbox BlackthornEmysHouse_Text_Complete, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A8_EMY_TRADE_DONE
	release
	end

BlackthornEmysHouse_DeclineTrade::
	msgbox BlackthornEmysHouse_Text_Cancel, MSGBOX_DEFAULT
	release
	end

BlackthornEmysHouse_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox BlackthornEmysHouse_Text_Wrong, MSGBOX_DEFAULT
	release
	end

BlackthornEmysHouse_TradeCompleted::
	msgbox BlackthornEmysHouse_Text_After, MSGBOX_DEFAULT
	release
	end

BlackthornEmysHouse_Text_Intro:
	.string "Hi! I'm looking for a female\n"
	.string "{STR_VAR_1}.\p"
	.string "Would you trade one for my\n"
	.string "{STR_VAR_2}?$"

BlackthornEmysHouse_Text_Cancel:
	.string "You don't want to trade?\n"
	.string "Oh, darn…$"

BlackthornEmysHouse_Text_Wrong:
	.string "That's not a female {STR_VAR_1}.\p"
	.string "Please trade with me if you get one.$"

BlackthornEmysHouse_Text_Complete:
	.string "Thank you! It's just what I wanted!$"

BlackthornEmysHouse_Text_After:
	.string "How is the {STR_VAR_2} I\n"
	.string "traded you doing?\p"
	.string "Your {STR_VAR_1}'s doing great!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornEmysHouse, translated by tools/ditto/import_crystal_events.py.

BlackthornEmysHouse_MapScripts::
	.byte 0

BlackthornEmysHouse_EmysHouseBookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf
@ END ditto:import_crystal_events
