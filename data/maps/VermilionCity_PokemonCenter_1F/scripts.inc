@ Project Ditto: NEW LINE for Sasha's review
VermilionCity_PokemonCenter_1F_EventScript_VSSeekerWoman::
	msgbox VermilionCity_PokemonCenter_1F_VSSeekerWoman_Line, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_VSSeekerWoman_Line:
	.string "The urge to battle someone you've\n"
	.string "tangled with before…\p"
	.string "Ah, well. It passes.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VermilionCity_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.

VermilionCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCity_PokemonCenter_1F_OnTransition_Respawn
	.byte 0

VermilionCity_PokemonCenter_1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_KANTO_VERMILION_CITY
	end

VermilionCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_VERMILION_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_Man::
	msgbox VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Hiker::
	msgbox VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_PokemonJournalLtSurge::
	lockall
	msgbox VermilionCity_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureLtSurge
	releaseall
	end

VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking:
	.string "My POKéMON was poisoned!\n"
	.string "It fainted while we were walking!$"

VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild:
	.string "Even if they are the same level,\n"
	.string "POKéMON can have very different\l"
	.string "stats and abilities.\p"
	.string "A POKéMON raised by a TRAINER is\n"
	.string "stronger than one in the wild.$"

VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes:
	.string "It is true that a higher-level\n"
	.string "POKéMON will be more powerful…\p"
	.string "But, all POKéMON will have weak\n"
	.string "points against specific types.\p"
	.string "So, there appears to be no\n"
	.string "universally strong POKéMON.$"

VermilionCity_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureLtSurge:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: VERMILION GYM\n"
	.string "LEADER LT. SURGE!\p"
	.string "LT. SURGE is rumored to have been\n"
	.string "a pilot while home in America.\p"
	.string "He used the electricity generated\n"
	.string "by POKéMON to power his plane.$"
@ END ditto:import_frlg_events
