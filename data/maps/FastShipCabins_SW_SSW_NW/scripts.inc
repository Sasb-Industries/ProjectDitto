@ Project Ditto: Crystal's bed. It heals and, once the ship may arrive, announces the port. It does not
@ touch the clock (not the game's own beds, which sleep until morning).
FastShipCabins_SW_SSW_NW_FastShipBed::
	lockall
	msgbox FastShipCabins_Text_FastShipBedText1
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	fadescreen FADE_FROM_BLACK
	msgbox FastShipCabins_Text_FastShipBedText2
	closemessage
	goto_if_set FLAG_JOHTO_SHIP_HAS_ARRIVED, FastShipCabins_EventScript_BedDone
	goto_if_set FLAG_JOHTO_SHIP_FOUND_GIRL, FastShipCabins_EventScript_Announce
	goto_if_unset FLAG_JOHTO_SHIP_FIRST_TIME, FastShipCabins_EventScript_BedDone
FastShipCabins_EventScript_Announce::
	playse SE_DING_DONG
	delay 30
	setflag FLAG_JOHTO_SHIP_HAS_ARRIVED
	goto_if_set FLAG_JOHTO_SHIP_DESTINATION_OLIVINE, FastShipCabins_EventScript_ArrivedOlivine
	msgbox FastShipCabins_Text_FastShipArrivedVermilionText
	releaseall
	end

FastShipCabins_EventScript_ArrivedOlivine::
	msgbox FastShipCabins_Text_FastShipArrivedOlivineText
FastShipCabins_EventScript_BedDone::
	releaseall
	end

FastShipCabins_Text_FastShipBedText1:
	.string "A comfy bed! Time to sleep…$"

FastShipCabins_Text_FastShipBedText2:
	.string "Ah, refreshed and restored!$"

FastShipCabins_Text_FastShipArrivedOlivineText:
	.string "FAST SHIP S.S.AQUA has arrived in\n"
	.string "OLIVINE CITY.$"

FastShipCabins_Text_FastShipArrivedVermilionText:
	.string "FAST SHIP S.S.AQUA has arrived in\n"
	.string "VERMILION CITY.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShipCabins_SW_SSW_NW, translated by tools/ditto/import_crystal_events.py.

FastShipCabins_SW_SSW_NW_MapScripts::
	.byte 0

FastShipCabins_SW_SSW_NW_TrainerFirebreatherLyle::
	trainerbattle_single TRAINER_JOHTO_FIREBREATHER_LYLE, FastShipCabins_SW_SSW_NW_FirebreatherLyleSeenText, FastShipCabins_SW_SSW_NW_FirebreatherLyleBeatenText
	msgbox FastShipCabins_SW_SSW_NW_FirebreatherLyleAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SW_SSW_NW_TrainerBugCatcherKen::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_KEN, FastShipCabins_SW_SSW_NW_BugCatcherKenSeenText, FastShipCabins_SW_SSW_NW_BugCatcherKenBeatenText
	msgbox FastShipCabins_SW_SSW_NW_BugCatcherKenAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SW_SSW_NW_TrainerBeautyCassie::
	trainerbattle_single TRAINER_JOHTO_BEAUTY_CASSIE, FastShipCabins_SW_SSW_NW_BeautyCassieSeenText, FastShipCabins_SW_SSW_NW_BeautyCassieBeatenText
	msgbox FastShipCabins_SW_SSW_NW_BeautyCassieAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SW_SSW_NW_TrainerGuitaristClyde::
	trainerbattle_single TRAINER_JOHTO_GUITARIST_CLYDE, FastShipCabins_SW_SSW_NW_GuitaristClydeSeenText, FastShipCabins_SW_SSW_NW_GuitaristClydeBeatenText
	msgbox FastShipCabins_SW_SSW_NW_GuitaristClydeAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SW_SSW_NW_FastShipCabinsNorthwestCabinTrashcan::
	goto DittoJohto_EventScript_TrashCan

FastShipCabins_SW_SSW_NW_FirebreatherLyleSeenText:
	.string "I'm going to KANTO to put on\n"
	.string "fire-breathing shows!$"

FastShipCabins_SW_SSW_NW_FirebreatherLyleBeatenText:
	.string "Fizzle… The flame's tiny…$"

FastShipCabins_SW_SSW_NW_FirebreatherLyleAfterBattleText:
	.string "I guess fire is weak on the sea.\p"
	.string "It doesn't matter? Really?$"

FastShipCabins_SW_SSW_NW_BugCatcherKenSeenText:
	.string "I'm visiting my grandma to catch me\n"
	.string "some bugs!$"

FastShipCabins_SW_SSW_NW_BugCatcherKenBeatenText:
	.string "Ooh, wow. You're tough!$"

FastShipCabins_SW_SSW_NW_BugCatcherKenAfterBattleText:
	.string "You can find lots of POKéMON in the\n"
	.string "trees of JOHTO!$"

FastShipCabins_SW_SSW_NW_BeautyCassieSeenText:
	.string "I'm trying to forget my woes. Let's\n"
	.string "battle!$"

FastShipCabins_SW_SSW_NW_BeautyCassieBeatenText:
	.string "My heart weeps…$"

FastShipCabins_SW_SSW_NW_BeautyCassieAfterBattleText:
	.string "A voyage is best for getting over a\n"
	.string "broken heart.\p"
	.string "But a FAST SHIP trip is too short for\n"
	.string "grieving.$"

FastShipCabins_SW_SSW_NW_GuitaristClydeSeenText:
	.string "I'm going to audition my songs at\n"
	.string "GOLDENROD's RADIO STATION.$"

FastShipCabins_SW_SSW_NW_GuitaristClydeBeatenText:
	.string "Yowza! Total distortion!$"

FastShipCabins_SW_SSW_NW_GuitaristClydeAfterBattleText:
	.string "Speaking of the RADIO STATION, what's\n"
	.string "this week's lucky number?$"
@ END ditto:import_crystal_events
