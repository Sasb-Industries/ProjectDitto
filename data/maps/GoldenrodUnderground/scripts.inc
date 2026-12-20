@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUnderground, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodUndergroundResetSwitchesCallback
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodUndergroundCheckBasementKeyCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodUndergroundCheckDayOfWeekCallback

GoldenrodUnderground_MapScripts::
	.byte 0

GoldenrodUnderground_TrainerSupernerdEric::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_ERIC, GoldenrodUnderground_SupernerdEricSeenText, GoldenrodUnderground_SupernerdEricBeatenText
	msgbox GoldenrodUnderground_SupernerdEricAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUnderground_TrainerSupernerdTeru::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_TERU, GoldenrodUnderground_SupernerdTeruSeenText, GoldenrodUnderground_SupernerdTeruBeatenText
	msgbox GoldenrodUnderground_SupernerdTeruAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUnderground_TrainerPokemaniacIssac::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_ISSAC, GoldenrodUnderground_PokemaniacIssacSeenText, GoldenrodUnderground_PokemaniacIssacBeatenText
	msgbox GoldenrodUnderground_PokemaniacIssacAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUnderground_TrainerPokemaniacDonald::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_DONALD, GoldenrodUnderground_PokemaniacDonaldSeenText, GoldenrodUnderground_PokemaniacDonaldBeatenText
	msgbox GoldenrodUnderground_PokemaniacDonaldAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUnderground_CoinCase::
	finditem ITEM_COIN_CASE
	end

@ Project Ditto placeholder: needs hand script (shop: pokemart MARTTYPE_BARGAIN; Crystal BargainMerchantScript)
GoldenrodUnderground_BargainMerchantScript::
	msgbox GoldenrodUnderground_WeAreNotOpenTodayText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special PlaceMoneyTopRight; Crystal OlderHaircutBrotherScript)
GoldenrodUnderground_OlderHaircutBrotherScript::
	msgbox GoldenrodUnderground_OlderHaircutBrotherOfferHaircutText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special PlaceMoneyTopRight; Crystal YoungerHaircutBrotherScript)
GoldenrodUnderground_YoungerHaircutBrotherScript::
	msgbox GoldenrodUnderground_YoungerHaircutBrotherOfferHaircutText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (shop: pokemart MARTTYPE_BITTER; Crystal BitterMerchantScript)
GoldenrodUnderground_BitterMerchantScript::
	msgbox GoldenrodUnderground_WeAreNotOpenTodayText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: checkitem; Crystal BasementDoorScript)
GoldenrodUnderground_BasementDoorScript::
	msgbox GoldenrodUnderground_TheDoorsLockedText_Placeholder, MSGBOX_SIGN
	end

GoldenrodUnderground_NoEntrySign::
	msgbox GoldenrodUnderground_NoEntryText, MSGBOX_SIGN
	end

GoldenrodUnderground_SupernerdEricSeenText:
	.string "I got booted out of the GAME COR-NER.\p"
	.string "I was trying to cheat using my POKéMON…$"

GoldenrodUnderground_SupernerdEricBeatenText:
	.string "…Grumble…$"

GoldenrodUnderground_SupernerdEricAfterBattleText:
	.string "I guess I have to do things fair and\n"
	.string "square…$"

GoldenrodUnderground_SupernerdTeruSeenText:
	.string "Do you consider type alignments in\n"
	.string "battle?\p"
	.string "If you know your type advantages,\n"
	.string "you'll do better in battle.$"

GoldenrodUnderground_SupernerdTeruBeatenText:
	.string "Ow, ow, ow!$"

GoldenrodUnderground_SupernerdTeruAfterBattleText:
	.string "I know my POKéMON type alignments.\p"
	.string "But I only use one type of POKéMON.$"

GoldenrodUnderground_PokemaniacIssacSeenText:
	.string "My POKéMON just got a haircut!\p"
	.string "I'll show you how strong it is!$"

GoldenrodUnderground_PokemaniacIssacBeatenText:
	.string "Aiyeeee!$"

GoldenrodUnderground_PokemaniacIssacAfterBattleText:
	.string "Your POKéMON will like you more if you\n"
	.string "give them haircuts.$"

GoldenrodUnderground_PokemaniacDonaldSeenText:
	.string "I think you have some rare POKéMON with\n"
	.string "you.\p"
	.string "Let me see them!$"

GoldenrodUnderground_PokemaniacDonaldBeatenText:
	.string "Gaah! I lost! That makes me mad!$"

GoldenrodUnderground_PokemaniacDonaldAfterBattleText:
	.string "Are you making a POKéDEX? Here's a hot\n"
	.string "tip.\p"
	.string "The HIKER on ROUTE 33, ANTHONY, is a\n"
	.string "good guy.\p"
	.string "He'll phone you if he sees any rare\n"
	.string "POKéMON.$"

GoldenrodUnderground_WeAreNotOpenTodayText_Placeholder:
	.string "We're not open today.$"

GoldenrodUnderground_OlderHaircutBrotherOfferHaircutText_Placeholder:
	.string "Welcome!$"

GoldenrodUnderground_YoungerHaircutBrotherOfferHaircutText_Placeholder:
	.string "Welcome to the POKéMON SALON!$"

GoldenrodUnderground_TheDoorsLockedText_Placeholder:
	.string "The door's locked…$"

GoldenrodUnderground_NoEntryText:
	.string "NO ENTRY BEYOND THIS POINT$"
@ END ditto:import_crystal_events
