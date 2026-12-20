@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUnderground, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodUndergroundResetSwitchesCallback
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodUndergroundCheckBasementKeyCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodUndergroundCheckDayOfWeekCallback

GoldenrodUnderground_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSupernerdEric)
GoldenrodUnderground_TrainerSupernerdEric::
	msgbox GoldenrodUnderground_SupernerdEricSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSupernerdTeru)
GoldenrodUnderground_TrainerSupernerdTeru::
	msgbox GoldenrodUnderground_SupernerdTeruSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacIssac)
GoldenrodUnderground_TrainerPokemaniacIssac::
	msgbox GoldenrodUnderground_PokemaniacIssacSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacDonald)
GoldenrodUnderground_TrainerPokemaniacDonald::
	msgbox GoldenrodUnderground_PokemaniacDonaldSeenText_Placeholder, MSGBOX_NPC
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

GoldenrodUnderground_SupernerdEricSeenText_Placeholder:
	.string "I got booted out of the GAME COR-NER.$"

GoldenrodUnderground_SupernerdTeruSeenText_Placeholder:
	.string "Do you consider type alignments in\n"
	.string "battle?$"

GoldenrodUnderground_PokemaniacIssacSeenText_Placeholder:
	.string "My POKéMON just got a haircut!$"

GoldenrodUnderground_PokemaniacDonaldSeenText_Placeholder:
	.string "I think you have some rare POKéMON with\n"
	.string "you.$"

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
