@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SafariZone_Center, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SafariZone_Center_OnTransition

SafariZone_Center_MapScripts::
	.byte 0

SafariZone_Center_EventScript_ItemNugget::
	finditem ITEM_NUGGET
	end

SafariZone_Center_EventScript_RestHouseSign::
	msgbox SafariZone_Center_Text_RestHouse, MSGBOX_SIGN
	end

SafariZone_Center_EventScript_TrainerTips::
	msgbox SafariZone_Center_Text_PressStartToCheckTime, MSGBOX_SIGN
	end

SafariZone_Center_EventScript_AreaSign::
	msgbox SafariZone_Center_Text_CenterArea, MSGBOX_SIGN
	end

SafariZone_Center_Text_RestHouse:
	.string "REST HOUSE$"

SafariZone_Center_Text_PressStartToCheckTime:
	.string "TRAINER TIPS\p"
	.string "Press START to check\n"
	.string "remaining time.$"

SafariZone_Center_Text_CenterArea:
	.string "CENTER AREA$"

SafariZone_Center_Text_CatchingMonsAsGifts:
	.string "I'm catching POKéMON to take home\n"
	.string "as gifts.$"

SafariZone_Center_Text_WhereDidErikGo:
	.string "SARA: Where did my boyfriend,\n"
	.string "ERIK, go?$"
@ END ditto:import_frlg_events
