@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.

SevenIsland_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_PokemonCenter_1F_OnTransition_Respawn
	.byte 0

SevenIsland_PokemonCenter_1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_KANTO_SEVEN_ISLAND
	end

SevenIsland_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_SEVEN_ISLAND_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SevenIsland_PokemonCenter_1F_EventScript_OldMan::
	msgbox SevenIsland_PokemonCenter_1F_Text_EventsDependingOnConnections, MSGBOX_NPC
	end

SevenIsland_PokemonCenter_1F_EventScript_Sailor::
	msgbox SevenIsland_PokemonCenter_1F_Text_DidYouRideSeagallopHere, MSGBOX_NPC
	end

SevenIsland_PokemonCenter_1F_EventScript_Beauty::
	msgbox SevenIsland_PokemonCenter_1F_Text_CheckOutTrainerTower, MSGBOX_NPC
	end

SevenIsland_PokemonCenter_1F_EventScript_PokemonJournal::
	lock
	faceplayer
	msgbox SevenIsland_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureAgatha
	release
	end

SevenIsland_PokemonCenter_1F_Text_EventsDependingOnConnections:
	.string "On this island, different events\n"
	.string "occur depending on connections.\p"
	.string "What are those connections?\p"
	.string "They are for you to discover on\n"
	.string "your own.$"

SevenIsland_PokemonCenter_1F_Text_DidYouRideSeagallopHere:
	.string "Did you ride a SEAGALLOP ferry\n"
	.string "to get here?\p"
	.string "There are at least ten of those\n"
	.string "high-speed ships.\p"
	.string "I don't know where they all go,\n"
	.string "though.$"

SevenIsland_PokemonCenter_1F_Text_CheckOutTrainerTower:
	.string "If you're confident, you should\n"
	.string "check out TRAINER TOWER.$"

SevenIsland_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureAgatha:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature:\n"
	.string "ELITE FOUR's AGATHA!\p"
	.string "In her youth, AGATHA and PROF.\n"
	.string "OAK were rivals who vied for\l"
	.string "supremacy as TRAINERS.$"
@ END ditto:import_frlg_events
