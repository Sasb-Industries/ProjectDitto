@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SafariZone_East, translated by tools/ditto/import_frlg_events.py.

SafariZone_East_MapScripts::
	.byte 0

SafariZone_East_EventScript_ItemMaxPotion::
	finditem ITEM_MAX_POTION
	end

SafariZone_East_EventScript_ItemFullRestore::
	finditem ITEM_FULL_RESTORE
	end

SafariZone_East_EventScript_ItemTM11::
	finditem ITEM_TM11
	end

SafariZone_East_EventScript_ItemLeafStone::
	finditem ITEM_LEAF_STONE
	end

SafariZone_East_EventScript_AreaSign::
	msgbox SafariZone_East_Text_AreaSign, MSGBOX_SIGN
	end

SafariZone_East_EventScript_RestHouseSign::
	msgbox SafariZone_East_Text_RestHouse, MSGBOX_SIGN
	end

SafariZone_East_EventScript_TrainerTips::
	msgbox SafariZone_East_Text_TimeDeclinesOnlyWhileYouWalk, MSGBOX_SIGN
	end

SafariZone_East_Text_AreaSign:
	.string "AREA 1\n"
	.string "WEST: CENTER AREA$"

SafariZone_East_Text_RestHouse:
	.string "REST HOUSE$"

SafariZone_East_Text_TimeDeclinesOnlyWhileYouWalk:
	.string "TRAINER TIPS\p"
	.string "The remaining time declines only\n"
	.string "while you walk.$"

SafariZone_East_Text_HowManyDidYouCatch:
	.string "How many did you catch?\n"
	.string "I'm bushed from the effort!$"

SafariZone_East_Text_CaughtChanseyAllWorthwhile:
	.string "I caught a CHANSEY!\p"
	.string "That makes this all worthwhile.$"

SafariZone_East_Text_TiredFromAllTheFun:
	.string "Whew!\n"
	.string "I'm tired from all the fun!$"

SafariZone_East_Text_MyEeveeEvolvedIntoFlareon:
	.string "My EEVEE evolved into FLAREON.\p"
	.string "But, a friend's EEVEE turned into a\n"
	.string "VAPOREON. I wonder why?$"

SafariZone_East_Text_KeepAnyItemFoundOnSafari:
	.string "You can keep any item you find in\n"
	.string "the SAFARI ZONE.\p"
	.string "But, you'll run out of time if you\n"
	.string "try for all of them at once.$"

SafariZone_East_Text_PrizeInDeepestPartOfSafariZone:
	.string "Go to the deepest part of the\n"
	.string "SAFARI ZONE. You will win a prize!$"
@ END ditto:import_frlg_events
