@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FiveIsland_ResortGorgeous_House, translated by tools/ditto/import_frlg_events.py.

FiveIsland_ResortGorgeous_House_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on SHOWN_REQUESTED_MON; FireRed FiveIsland_ResortGorgeous_House_EventScript_Selphy)
FiveIsland_ResortGorgeous_House_EventScript_Selphy::
	msgbox FiveIsland_ResortGorgeous_House_Text_PleaseHearMyWish_Placeholder, MSGBOX_NPC
	end

FiveIsland_ResortGorgeous_House_EventScript_Butler::
	msgbox FiveIsland_ResortGorgeous_House_Text_LadySelphySmileHasBrillianceOfSun, MSGBOX_NPC
	end

FiveIsland_ResortGorgeous_House_EventScript_PokemonJournal::
	lockall
	msgbox FiveIsland_ResortGorgeous_House_PokemonJournal_Text_SpecialFeatureBlaine
	releaseall
	end

FiveIsland_ResortGorgeous_House_Text_PleaseHearMyWish_Placeholder:
	.string "SELPHY: Oh?\n"
	.string "Do I know you from somewhere?$"

FiveIsland_ResortGorgeous_House_Text_LadySelphySmileHasBrillianceOfSun:
	.string "Butler: The smile of Lady SELPHY\n"
	.string "has the brilliance of the sun.\p"
	.string "Please, I beg you to bring joy\n"
	.string "to Lady SELPHY.$"

FiveIsland_ResortGorgeous_House_PokemonJournal_Text_SpecialFeatureBlaine:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: CINNABAR GYM\n"
	.string "LEADER BLAINE!\p"
	.string "BLAINE is said to remove his dark\n"
	.string "shades only when he is thinking up\l"
	.string "new quiz questions.$"
@ END ditto:import_frlg_events
