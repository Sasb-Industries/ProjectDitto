@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VermilionCity, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION VermilionCity_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE VermilionCity_OnFrame
@ FireRed trigger not placed: (22, 33) VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER == 0 -> VermilionCity_EventScript_CheckTicketLeft
@ FireRed trigger not placed: (23, 33) VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER == 0 -> VermilionCity_EventScript_CheckTicketRight
@ FireRed trigger not placed: (22, 32) VAR_TEMP_1 == 0 -> VermilionCity_EventScript_ExitedTicketCheck
@ FireRed trigger not placed: (23, 32) VAR_TEMP_1 == 0 -> VermilionCity_EventScript_ExitedTicketCheck

VermilionCity_MapScripts::
	.byte 0

VermilionCity_EventScript_Woman::
	msgbox VermilionCity_Text_GrimerMultipliesInSludge, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_eq; FireRed VermilionCity_EventScript_OldMan1)
VermilionCity_EventScript_OldMan1::
	msgbox VermilionCity_Text_DidYouSeeSSAnneInHarbor_Placeholder, MSGBOX_NPC
	end

VermilionCity_EventScript_OldMan2::
	msgbox VermilionCity_Text_BuildingOnThisLand, MSGBOX_NPC
	end

VermilionCity_EventScript_Machop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox VermilionCity_Text_Machop
	waitmoncry
	msgbox VermilionCity_Text_MachopStompingLandFlat
	release
	end

VermilionCity_EventScript_Sailor::
	msgbox VermilionCity_Text_SSAnneVisitsOnceAYear, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (FireRed special: special DrawSeagallopDestinationMenu; FireRed VermilionCity_EventScript_FerrySailor)
VermilionCity_EventScript_FerrySailor::
	msgbox VermilionCity_Text_WelcomeToTheSSAnne_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: setflag; FireRed VermilionCity_EventScript_OaksAide)
VermilionCity_EventScript_OaksAide::
	msgbox VermilionCity_Text_Route2AideHasPackageForYou_Placeholder, MSGBOX_NPC
	end

VermilionCity_EventScript_CitySign::
	msgbox VermilionCity_Text_CitySign, MSGBOX_SIGN
	end

VermilionCity_EventScript_PokemonFanClubSign::
	msgbox VermilionCity_Text_PokemonFanClubSign, MSGBOX_SIGN
	end

VermilionCity_EventScript_GymSign::
	lockall
	msgbox VermilionCity_Text_GymSign
	releaseall
	end

VermilionCity_EventScript_HarborSign::
	msgbox VermilionCity_Text_VermilionHarbor, MSGBOX_SIGN
	end

VermilionCity_EventScript_SnorlaxNotice::
	msgbox VermilionCity_Text_SnorlaxBlockingRoute12, MSGBOX_SIGN
	end

VermilionCity_Text_GrimerMultipliesInSludge:
	.string "We're careful about pollution here.\p"
	.string "We've heard GRIMER multiplies in\n"
	.string "toxic sludge.$"

VermilionCity_Text_DidYouSeeSSAnneInHarbor_Placeholder:
	.string "Did you see the S.S. ANNE moored\n"
	.string "in the harbor?$"

VermilionCity_Text_BuildingOnThisLand:
	.string "I'm putting up a building on this\n"
	.string "plot of land. I own it all.\p"
	.string "My POKéMON is tamping the land\n"
	.string "to lay the foundation.$"

VermilionCity_Text_Machop:
	.string "MACHOP: Guoh! Gogogoh!$"

VermilionCity_Text_MachopStompingLandFlat:
	.string "A MACHOP is stomping the land flat.$"

VermilionCity_Text_SSAnneVisitsOnceAYear:
	.string "The S.S. ANNE is a famous luxury\n"
	.string "cruise ship.\p"
	.string "It visits VERMILION once a year.$"

VermilionCity_Text_WelcomeToTheSSAnne_Placeholder:
	.string "Welcome to the S.S. ANNE!$"

VermilionCity_Text_Route2AideHasPackageForYou_Placeholder:
	.string "Oh, hello, {PLAYER}!\n"
	.string "How are you doing?$"

VermilionCity_Text_CitySign:
	.string "VERMILION CITY\n"
	.string "The Port of Exquisite Sunsets$"

VermilionCity_Text_PokemonFanClubSign:
	.string "POKéMON FAN CLUB\n"
	.string "All POKéMON fans welcome!$"

VermilionCity_Text_GymSign:
	.string "VERMILION CITY POKéMON GYM\n"
	.string "LEADER: LT. SURGE\l"
	.string "The Lightning American!$"

VermilionCity_Text_VermilionHarbor:
	.string "VERMILION HARBOR$"

VermilionCity_Text_SnorlaxBlockingRoute12:
	.string "NOTICE!\p"
	.string "ROUTE 12 may be blocked off by a\n"
	.string "sleeping POKéMON.\p"
	.string "Detour through ROCK TUNNEL to\n"
	.string "LAVENDER TOWN.\p"
	.string "VERMILION POLICE$"
@ END ditto:import_frlg_events
