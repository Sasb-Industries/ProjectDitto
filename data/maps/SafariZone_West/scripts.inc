@ Project Ditto: the GOLD TEETH lay here in FireRed; now they are the SECRET HOUSE's prize (Sasha, 2026-12-30).
SafariZone_West_EventScript_ItemGoldTeeth::
	finditem ITEM_PP_UP, 3
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SafariZone_West, translated by tools/ditto/import_frlg_events.py.

SafariZone_West_MapScripts::
	.byte 0

SafariZone_West_EventScript_ItemTM32::
	finditem ITEM_TM32
	end

SafariZone_West_EventScript_ItemMaxPotion::
	finditem ITEM_MAX_POTION
	end

SafariZone_West_EventScript_ItemMaxRevive::
	finditem ITEM_MAX_REVIVE
	end

SafariZone_West_EventScript_LostTeethNotice::
	msgbox SafariZone_West_Text_PleaseFindWardensLostTeeth, MSGBOX_SIGN
	end

SafariZone_West_EventScript_TrainerTips::
	msgbox SafariZone_West_Text_SearchForSecretHouse, MSGBOX_SIGN
	end

SafariZone_West_EventScript_AreaSign::
	msgbox SafariZone_West_Text_AreaSign, MSGBOX_SIGN
	end

SafariZone_West_EventScript_RestHouseSign::
	msgbox SafariZone_West_Text_RestHouse, MSGBOX_SIGN
	end

SafariZone_West_Text_KogaPatrolsSafariEverySoOften:
	.string "The SAFARI ZONE's huge, wouldn't\n"
	.string "you say?\p"
	.string "FUCHSIA's GYM LEADER, KOGA, \n"
	.string "patrols the grounds every so often.\p"
	.string "Thanks to him, we can play here\n"
	.string "knowing that we're safe.$"

SafariZone_West_Text_PleaseFindWardensLostTeeth:
	.string "REQUEST NOTICE\p"
	.string "Please find the SAFARI WARDEN's\n"
	.string "lost GOLD TEETH.\l"
	.string "They're around here somewhere.\p"
	.string "Reward offered!\n"
	.string "Contact: WARDEN$"

SafariZone_West_Text_SearchForSecretHouse:
	.string "TRAINER TIPS\p"
	.string "Zone Exploration Campaign!\n"
	.string "The Search for the SECRET HOUSE!$"

SafariZone_West_Text_AreaSign:
	.string "AREA 3\n"
	.string "EAST: CENTER AREA$"

SafariZone_West_Text_RestHouse:
	.string "REST HOUSE$"

SafariZone_West_Text_RocksMakeMonRunButEasierCatch:
	.string "Tossing ROCKS at POKéMON might\n"
	.string "make them run, but they'll be\l"
	.string "easier to catch.$"

SafariZone_West_Text_BaitMakesMonStickAround:
	.string "Using BAIT will make POKéMON more\n"
	.string "likely to stick around if they get\l"
	.string "busy eating.$"

SafariZone_West_Text_HikedLotsDidntSeeMonIWanted:
	.string "I hiked a lot, but I didn't see any\n"
	.string "POKéMON I wanted.$"
@ END ditto:import_frlg_events
