@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShipCabins_SW_SSW_NW, translated by tools/ditto/import_crystal_events.py.

FastShipCabins_SW_SSW_NW_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFirebreatherLyle)
FastShipCabins_SW_SSW_NW_TrainerFirebreatherLyle::
	msgbox FastShipCabins_SW_SSW_NW_FirebreatherLyleSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBugCatcherKen)
FastShipCabins_SW_SSW_NW_TrainerBugCatcherKen::
	msgbox FastShipCabins_SW_SSW_NW_BugCatcherKenSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBeautyCassie)
FastShipCabins_SW_SSW_NW_TrainerBeautyCassie::
	msgbox FastShipCabins_SW_SSW_NW_BeautyCassieSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGuitaristClyde)
FastShipCabins_SW_SSW_NW_TrainerGuitaristClyde::
	msgbox FastShipCabins_SW_SSW_NW_GuitaristClydeSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special FadeOutToBlack; Crystal FastShipBed)
FastShipCabins_SW_SSW_NW_FastShipBed::
	msgbox FastShipCabins_SW_SSW_NW_FastShipBedText1_Placeholder, MSGBOX_SIGN
	end

FastShipCabins_SW_SSW_NW_FastShipCabinsNorthwestCabinTrashcan::
	goto DittoJohto_EventScript_TrashCan

FastShipCabins_SW_SSW_NW_FirebreatherLyleSeenText_Placeholder:
	.string "I'm going to KANTO to put on\n"
	.string "firebreathing shows!$"

FastShipCabins_SW_SSW_NW_BugCatcherKenSeenText_Placeholder:
	.string "I'm visiting my grandma to catch me\n"
	.string "some bugs!$"

FastShipCabins_SW_SSW_NW_BeautyCassieSeenText_Placeholder:
	.string "I'm trying to forget my woes. Let's\n"
	.string "battle!$"

FastShipCabins_SW_SSW_NW_GuitaristClydeSeenText_Placeholder:
	.string "I'm going to audition my songs at\n"
	.string "GOLDENROD's RADIO STATION.$"

FastShipCabins_SW_SSW_NW_FastShipBedText1_Placeholder:
	.string "A comfy bed! Time to sleep…$"
@ END ditto:import_crystal_events
