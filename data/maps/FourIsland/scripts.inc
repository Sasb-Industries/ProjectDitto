@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FourIsland, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION FourIsland_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE FourIsland_OnFrame

FourIsland_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special GetDaycareMonNicknames; FireRed FourIsland_EventScript_DaycareMan)
FourIsland_EventScript_DaycareMan::
	msgbox FourIsland_DayCare_Text_ImDaycareManSpeakToMyWife_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on FLAG_SYS_CAN_LINK_WITH_RS; FireRed FourIsland_EventScript_OldWoman)
FourIsland_EventScript_OldWoman::
	msgbox FourIsland_Text_LoreleiHasReturned_Placeholder, MSGBOX_NPC
	end

FourIsland_EventScript_ItemStarPiece::
	finditem ITEM_STAR_PIECE
	end

FourIsland_EventScript_ItemStardust::
	finditem ITEM_STARDUST
	end

FourIsland_EventScript_FatMan::
	msgbox FourIsland_Text_MadeSlushieUsingIcefallCaveIce, MSGBOX_NPC
	end

FourIsland_EventScript_LittleGirl::
	lock
	faceplayer
	msgbox FourIsland_Text_LoreleiHasLotsOfStuffedDolls
	release
	end

FourIsland_EventScript_IslandSign::
	msgbox FourIsland_Text_IslandSign, MSGBOX_SIGN
	end

FourIsland_EventScript_LoreleisHouseSign::
	msgbox FourIsland_Text_LoreleisHouse, MSGBOX_SIGN
	end

FourIsland_DayCare_Text_ImDaycareManSpeakToMyWife_Placeholder:
	.string "I'm the DAY-CARE MAN.$"

FourIsland_Text_LoreleiHasReturned_Placeholder:
	.string "LORELEI has returned.$"

FourIsland_Text_MadeSlushieUsingIcefallCaveIce:
	.string "Ooh, chilly!\p"
	.string "I made a slushie using ice I\n"
	.string "shaved inside ICEFALL CAVE.\p"
	.string "It's chilly and tasty!$"

FourIsland_Text_LoreleiHasLotsOfStuffedDolls:
	.string "Oh, you found me!\n"
	.string "Please don't tell LORELEI.\p"
	.string "Did you know that LORELEI has lots\n"
	.string "and lots of stuffed dolls?\p"
	.string "Every time she comes back to\n"
	.string "FOUR ISLAND, her collection grows!$"

FourIsland_Text_IslandSign:
	.string "FOUR ISLAND\n"
	.string "The Warm, Blue, Floe Island$"

FourIsland_Text_LoreleisHouse:
	.string "LORELEI'S HOUSE$"
@ END ditto:import_frlg_events
