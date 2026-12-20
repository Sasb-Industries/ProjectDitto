@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SaffronCity_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.

SaffronCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SaffronCity_PokemonCenter_1F_OnTransition_Respawn
	.byte 0

SaffronCity_PokemonCenter_1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_KANTO_SAFFRON_CITY
	end

SaffronCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_SAFFRON_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SaffronCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox SaffronCity_PokemonCenter_1F_Text_SilphCoVictimOfFame, MSGBOX_NPC
	end

SaffronCity_PokemonCenter_1F_EventScript_Woman::
	msgbox SaffronCity_PokemonCenter_1F_Text_GrowthRatesDifferBySpecies, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_eq; FireRed SaffronCity_PokemonCenter_1F_EventScript_Youngster)
SaffronCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox SaffronCity_PokemonCenter_1F_Text_GreatIfEliteFourCameBeatRockets_Placeholder, MSGBOX_NPC
	end

SaffronCity_PokemonCenter_1F_EventScript_PokemonJournalSabrina::
	lock
	faceplayer
	msgbox SaffronCity_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureSabrina
	release
	end

SaffronCity_PokemonCenter_1F_Text_SilphCoVictimOfFame:
	.string "SILPH CO. is widely known to all.\p"
	.string "It's a victim of its own fame - it\n"
	.string "attracted TEAM ROCKET.$"

SaffronCity_PokemonCenter_1F_Text_GrowthRatesDifferBySpecies:
	.string "POKéMON growth rates differ from\n"
	.string "species to species.$"

SaffronCity_PokemonCenter_1F_Text_GreatIfEliteFourCameBeatRockets_Placeholder:
	.string "Sigh…\n"
	.string "Wouldn't this be great?$"

SaffronCity_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureSabrina:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: SAFFRON GYM\n"
	.string "LEADER SABRINA!\p"
	.string "People say that SABRINA can\n"
	.string "communicate with her POKéMON\l"
	.string "during battle without speaking.$"
@ END ditto:import_frlg_events
