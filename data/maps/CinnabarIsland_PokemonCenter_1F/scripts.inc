
CinnabarIsland_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CinnabarIsland_PokemonCenter_1F_OnTransition
	.byte 0

CinnabarIsland_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_KANTO_CINNABAR_ISLAND
	call_if_eq VAR_KANTO_SEVII, 0, CinnabarIsland_PokemonCenter_1F_EventScript_CheckBlaine
	end

CinnabarIsland_PokemonCenter_1F_EventScript_CheckBlaine::
	goto_if_unset FLAG_BADGE_KANTO_7_GET, CinnabarIsland_PokemonCenter_1F_EventScript_NoBill
	setvar VAR_KANTO_SEVII, 1
	clearflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
CinnabarIsland_PokemonCenter_1F_EventScript_NoBill::
	return

@ Project Ditto: Bill waits here if the player turned him down outside. FireRed walks both out to the
@ boat; here the screen just fades.
CinnabarIsland_PokemonCenter_1F_EventScript_Bill::
	lock
	faceplayer
	msgbox CinnabarIsland_PokemonCenter_1F_Text_ReadyToSailToOneIsland, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonCenter_1F_EventScript_NotReady
	msgbox CinnabarIsland_PokemonCenter_1F_Text_LetsGo
	closemessage
	setflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
	setvar VAR_KANTO_SEVII, 2
	setvar VAR_0x8006, DITTO_SEA_ONE
	goto DittoSeagallop_Sail
	end

CinnabarIsland_PokemonCenter_1F_EventScript_NotReady::
	msgbox CinnabarIsland_PokemonCenter_1F_Text_OhNotDoneYet
	release
	end

CinnabarIsland_PokemonCenter_1F_Text_ReadyToSailToOneIsland:
	.string "BILL: Hey, you kept me waiting!\n"
	.string "Ready to set sail to ONE ISLAND?$"

CinnabarIsland_PokemonCenter_1F_Text_LetsGo:
	.string "Well, that's it.\n"
	.string "Let's go!$"

CinnabarIsland_PokemonCenter_1F_Text_OhNotDoneYet:
	.string "Oh, you're still not done yet?$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.

CinnabarIsland_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_CINNABAR_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

CinnabarIsland_PokemonCenter_1F_EventScript_CooltrainerF::
	msgbox CinnabarIsland_PokemonCenter_1F_Text_CinnabarGymLocked, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_1F_EventScript_Gentleman::
	msgbox CinnabarIsland_PokemonCenter_1F_Text_VisitUnionRoom, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_1F_EventScript_Youngster::
	msgbox CinnabarIsland_PokemonCenter_1F_Text_EvolutionCanWaitForNewMoves, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_1F_EventScript_PokemonJournalMrFuji::
	lock
	faceplayer
	msgbox CinnabarIsland_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureMrFuji
	release
	end

CinnabarIsland_PokemonCenter_1F_Text_CinnabarGymLocked:
	.string "I came to visit the CINNABAR GYM,\n"
	.string "but the door is locked tight.\p"
	.string "There should be a key for it\n"
	.string "somewhere.\p"
	.string "Could it be in that burned-out\n"
	.string "mansion?\p"
	.string "The GYM LEADER's friend used to\n"
	.string "live there, they say.$"

CinnabarIsland_PokemonCenter_1F_Text_VisitUnionRoom:
	.string "Do you have lots of friends?\p"
	.string "Linking up with the usual friends\n"
	.string "is fun, of course.\p"
	.string "But how about visiting the\n"
	.string "UNION ROOM every so often?\p"
	.string "Who knows, you may end up making\n"
	.string "new friends.\p"
	.string "I think it would be worth your time\n"
	.string "to check the UNION ROOM.$"

CinnabarIsland_PokemonCenter_1F_Text_EvolutionCanWaitForNewMoves:
	.string "POKéMON can still learn techniques\n"
	.string "after canceling evolution.\p"
	.string "Evolution can wait until new moves\n"
	.string "have been learned.$"

CinnabarIsland_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureMrFuji:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature:\n"
	.string "MR. FUJI of POKéMON HOUSE!\p"
	.string "Editor: The shy MR. FUJI turned\n"
	.string "down our interview requests.\p"
	.string "He is a kindly man who is adored\n"
	.string "and respected in LAVENDER TOWN.$"
@ END ditto:import_frlg_events
