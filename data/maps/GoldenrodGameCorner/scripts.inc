@ Hand-written (Project Ditto, Johto area 3): Goldenrod Game Corner.
@ - Slot machines are Emerald's (the same machine layout table as Mauville's, picked per spot; one in six
@   Goldenrod machines is the "lucky" one in Crystal, here that is machine slot 7's table entry).
@ - The coin vendor is Celadon's (50 coins for 1000, 500 for 10000).
@ - Prizes: three TMs (Thunder, Blizzard, Fire Blast, 5500 coins each) and three Pokémon (Abra 100, Cubone
@   800, Wobbuffet 1500), each asked one at a time with a yes/no. Pokémon come at the stage's top wild
@   level, as the area brief says gifts do.
@ - Card flip stays a marked placeholder; the pharmacist, the Pokéfan M and cooltrainer M talkers whose
@   Crystal text the importer could not convert, the second Pokéfan M and the Game Corner move tutor
@   are still stubs.
GoldenrodGameCorner_SlotsMachineScript::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_NoCoinCase
	random 6
	goto_if_eq VAR_RESULT, 0, GoldenrodGameCorner_LuckySlotsMachineScript
	setvar VAR_0x8004, 1
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

GoldenrodGameCorner_LuckySlotsMachineScript::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_NoCoinCase
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

GoldenrodGameCorner_NoCoinCase::
	msgbox GoldenrodGameCorner_Text_NoCoinCase, MSGBOX_DEFAULT
	releaseall
	end

GoldenrodGameCorner_CoinVendorScript::
	goto CeladonCity_GameCorner_EventScript_CoinsClerk
	end

GoldenrodGameCorner_TMVendorScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_PrizeIntro, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_Prize_NoCoinCase
	showcoinsbox 0, 0
	msgbox GoldenrodGameCorner_Text_PrizeWhich, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_TM25
	call GoldenrodGameCorner_Prize_OfferTM
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, ITEM_TM14
	call GoldenrodGameCorner_Prize_OfferTM
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, ITEM_TM38
	call GoldenrodGameCorner_Prize_OfferTM
GoldenrodGameCorner_Prize_Done::
	hidecoinsbox 0, 0
	msgbox GoldenrodGameCorner_Text_PrizeQuit, MSGBOX_DEFAULT
	release
	end

GoldenrodGameCorner_Prize_NoCoinCase::
	msgbox GoldenrodGameCorner_Text_PrizeNoCoinCase, MSGBOX_DEFAULT
	release
	end

@ Offers the TM in VAR_0x8004 for 5500 coins. VAR_RESULT is TRUE once one was bought, FALSE if declined.
GoldenrodGameCorner_Prize_OfferTM::
	copyvar VAR_0x8005, VAR_0x8004
	bufferitemname STR_VAR_1, VAR_0x8005
	msgbox GoldenrodGameCorner_Text_PrizeOfferTM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodGameCorner_Prize_OfferDeclined
	checkcoins VAR_RESULT
	goto_if_lt VAR_RESULT, 5500, GoldenrodGameCorner_Prize_NotEnough
	checkitemspace VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_Prize_NoRoom
	giveitem VAR_0x8005
	removecoins 5500
	playse SE_SHOP
	msgbox GoldenrodGameCorner_Text_PrizeHereYouGo, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

GoldenrodGameCorner_Prize_OfferDeclined::
	setvar VAR_RESULT, FALSE
	return

GoldenrodGameCorner_Prize_NotEnough::
	msgbox GoldenrodGameCorner_Text_PrizeNeedMore, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

GoldenrodGameCorner_Prize_NoRoom::
	msgbox GoldenrodGameCorner_Text_PrizeNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

GoldenrodGameCorner_PrizeMonVendorScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_PrizeIntro, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_Prize_NoCoinCase
	showcoinsbox 0, 0
	msgbox GoldenrodGameCorner_Text_PrizeWhich, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_ABRA
	setvar VAR_0x8006, 100
	call GoldenrodGameCorner_Prize_OfferMon
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, SPECIES_CUBONE
	setvar VAR_0x8006, 800
	call GoldenrodGameCorner_Prize_OfferMon
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, SPECIES_WOBBUFFET
	setvar VAR_0x8006, 1500
	call GoldenrodGameCorner_Prize_OfferMon
	goto GoldenrodGameCorner_Prize_Done

@ Offers the Pokémon in VAR_0x8004 for VAR_0x8006 coins (a gift at the Whitney-stage top wild level).
GoldenrodGameCorner_Prize_OfferMon::
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox GoldenrodGameCorner_Text_PrizeOfferMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodGameCorner_Prize_OfferDeclined
	checkcoins VAR_RESULT
	goto_if_lt VAR_RESULT, VAR_0x8006, GoldenrodGameCorner_Prize_NotEnough
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, PARTY_SIZE, GoldenrodGameCorner_Prize_NoRoom
	copyvar VAR_0x8005, VAR_0x8004
	givemon VAR_0x8005, 59
	removecoins VAR_0x8006
	playse SE_SHOP
	msgbox GoldenrodGameCorner_Text_PrizeHereYouGo, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

GoldenrodGameCorner_Text_NoCoinCase:
	.string "You don't have a COIN CASE.$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal shows a menu of prizes with the price on each line; this asks one at a time)
GoldenrodGameCorner_Text_PrizeOfferTM:
	.string "{STR_VAR_1}\n"
	.string "for 5500 coins?$"

GoldenrodGameCorner_Text_PrizeOfferMon:
	.string "{STR_VAR_1}.\n"
	.string "Take it for the coins?$"

GoldenrodGameCorner_Text_PrizeIntro:
	.string "Welcome!\p"
	.string "We exchange your game coins for\n"
	.string "fabulous prizes!$"

GoldenrodGameCorner_Text_PrizeWhich:
	.string "Which prize would you like?$"

GoldenrodGameCorner_Text_PrizeHereYouGo:
	.string "Here you go!$"

GoldenrodGameCorner_Text_PrizeNeedMore:
	.string "Sorry! You need more coins.$"

GoldenrodGameCorner_Text_PrizeNoRoom:
	.string "Sorry. You can't carry any more.$"

GoldenrodGameCorner_Text_PrizeQuit:
	.string "OK. Please save your coins and come\n"
	.string "again!$"

GoldenrodGameCorner_Text_PrizeNoCoinCase:
	.string "Oh? You don't have a COIN CASE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodGameCorner, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodGameCornerMoveTutorCallback

GoldenrodGameCorner_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (time of day (DAY); Crystal GoldenrodGameCornerPharmacistScript)
GoldenrodGameCorner_PharmacistScript::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerPokefanM1Script)
GoldenrodGameCorner_PokefanM1Script::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerCooltrainerMScript)
GoldenrodGameCorner_CooltrainerMScript::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerPokefanFScript)
GoldenrodGameCorner_PokefanFScript::
	msgbox GoldenrodGameCorner_PokefanFText_Placeholder, MSGBOX_NPC
	end

GoldenrodGameCorner_CooltrainerFScript::
	msgbox GoldenrodGameCorner_CooltrainerFText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerGentlemanScript)
GoldenrodGameCorner_GentlemanScript::
	msgbox GoldenrodGameCorner_GentlemanText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (text with buffered strings; Crystal GoldenrodGameCornerPokefanM2Script)
GoldenrodGameCorner_PokefanM2Script::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal MoveTutorInsideScript)
GoldenrodGameCorner_MoveTutorInsideScript::
	msgbox GoldenrodGameCorner_MoveTutorInsideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special CardFlip; Crystal GoldenrodGameCornerCardFlipMachineScript)
GoldenrodGameCorner_CardFlipMachineScript::
	end

GoldenrodGameCorner_LeftTheirDrinkScript::
	msgbox GoldenrodGameCorner_LeftTheirDrinkText, MSGBOX_SIGN
	end

GoldenrodGameCorner_PokefanFText_Placeholder:
	.string "Card flip…$"

GoldenrodGameCorner_CooltrainerFText:
	.string "I won't quit until I win!$"

GoldenrodGameCorner_GentlemanText_Placeholder:
	.string "I taught BLIZZARD to my POKéMON.$"

GoldenrodGameCorner_MoveTutorInsideText_Placeholder:
	.string "Wahahah! The coins keep rolling in!$"

GoldenrodGameCorner_LeftTheirDrinkText:
	.string "Someone left their drink.\p"
	.string "It smells sweet.$"
@ END ditto:import_crystal_events
