@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SafariZone_North, translated by tools/ditto/import_frlg_events.py.

Kanto_SafariZone_North_MapScripts::
	.byte 0

Kanto_SafariZone_North_EventScript_ItemProtein::
	finditem ITEM_PROTEIN
	end

Kanto_SafariZone_North_EventScript_ItemTM47::
	finditem ITEM_TM47
	end

Kanto_SafariZone_North_EventScript_ItemQuickClaw::
	finditem ITEM_QUICK_CLAW
	end

Kanto_SafariZone_North_EventScript_TrainerTips1::
	msgbox Kanto_SafariZone_North_Text_SecretHouseStillAhead, MSGBOX_SIGN
	end

Kanto_SafariZone_North_EventScript_AreaSign::
	msgbox Kanto_SafariZone_North_Text_Area2, MSGBOX_SIGN
	end

Kanto_SafariZone_North_EventScript_TrainerTips2::
	msgbox Kanto_SafariZone_North_Text_ZigzagThroughTallGrass, MSGBOX_SIGN
	end

Kanto_SafariZone_North_EventScript_TrainerTips3::
	msgbox Kanto_SafariZone_North_Text_WinFreeHMFindSecretHouse, MSGBOX_SIGN
	end

Kanto_SafariZone_North_EventScript_RestHouseSign::
	msgbox Kanto_SafariZone_North_Text_RestHouse, MSGBOX_SIGN
	end

Kanto_SafariZone_North_Text_SecretHouseStillAhead:
	.string "TRAINER TIPS\p"
	.string "The SECRET HOUSE is still ahead.$"

Kanto_SafariZone_North_Text_Area2:
	.string "AREA 2$"

Kanto_SafariZone_North_Text_ZigzagThroughTallGrass:
	.string "TRAINER TIPS\p"
	.string "POKéMON hide in tall grass.\p"
	.string "Zigzag through grassy areas to\n"
	.string "flush them out.$"

Kanto_SafariZone_North_Text_WinFreeHMFindSecretHouse:
	.string "TRAINER TIPS\p"
	.string "Win a free HM for finding the\n"
	.string "SECRET HOUSE.$"

Kanto_SafariZone_North_Text_RestHouse:
	.string "REST HOUSE$"
@ END ditto:import_frlg_events
