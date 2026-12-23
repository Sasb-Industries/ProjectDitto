@ Project Ditto: Vermilion City's story scripts (FireRed's VermilionCity scripts, plus the Seagallop
@ ferry to the Sevii Islands). State is in the VAR_KANTO_STORY_* vars
@ (ditto_kanto_story.h): VERMILION_SCENE is FireRed's VAR_MAP_SCENE_VERMILION_CITY.
VermilionCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VermilionCity_OnFrame
	.byte 0

VermilionCity_OnTransition:
	goto_if_set FLAG_KANTO_STORY_VERMILION_AIDE_TALKED, VermilionCity_EventScript_HideOaksAide
	end

VermilionCity_EventScript_HideOaksAide::
	setflag FLAG_KANTO_HIDE_VERMILION_CITY_OAKS_AIDE
	end

VermilionCity_OnFrame:
	map_script_2 VAR_KANTO_STORY_VERMILION_SCENE, 2, VermilionCity_EventScript_ExitSSAnne
	map_script_2 VAR_JOHTO_SHIP_SCENE, 4, VermilionCity_EventScript_LeaveFastShip
	.2byte 0

@ Back from the S.S. ANNE after it sailed: two steps up the pier.
VermilionCity_EventScript_ExitSSAnne::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, VermilionCity_Movement_ExitSSAnne
	waitmovement 0
	setvar VAR_KANTO_STORY_VERMILION_SCENE, 3
	releaseall
	end

VermilionCity_Movement_ExitSSAnne:
	walk_up
	walk_up
	step_end

VermilionCity_EventScript_OldMan1::
	lock
	faceplayer
	goto_if_eq VAR_KANTO_STORY_VERMILION_SCENE, 3, VermilionCity_EventScript_OldMan1SSAnneLeft
	msgbox VermilionCity_Text_DidYouSeeSSAnneInHarbor
	release
	end

VermilionCity_EventScript_OldMan1SSAnneLeft::
	msgbox VermilionCity_Text_SSAnneHasDepartedForYear
	release
	end

@ Project Ditto: with the Tri-Pass (VAR_KANTO_SEVII 4) he also runs the Seagallop, before or after the
@ S.S. ANNE has sailed.
VermilionCity_EventScript_FerrySailor::
	lock
	faceplayer
	call_if_set FLAG_SYS_GAME_CLEAR, VermilionCity_EventScript_FastShip
	goto_if_ge VAR_KANTO_SEVII, 4, VermilionCity_EventScript_FerryTalk
	goto_if_eq VAR_KANTO_STORY_VERMILION_SCENE, 3, VermilionCity_EventScript_ShipSetSail
	msgbox VermilionCity_Text_WelcomeToTheSSAnne
	release
	end

VermilionCity_EventScript_FerryTalk::
	call VermilionCity_EventScript_Seagallop
	goto_if_ne VAR_0x8006, DITTO_SEA_NONE, DittoSeagallop_Go
	goto_if_eq VAR_KANTO_STORY_VERMILION_SCENE, 3, DittoSeagallop_Cancelled
	msgbox VermilionCity_Text_WelcomeToTheSSAnne
	release
	end

@ Offers the Seagallop; VAR_0x8006 is DITTO_SEA_NONE if the player stays. While the S.S. ANNE is in
@ port the sailor asks first (a new line).
VermilionCity_EventScript_Seagallop::
	setvar VAR_0x8004, DITTO_SEA_VERMILION
	setvar VAR_0x8006, DITTO_SEA_NONE
	goto_if_eq VAR_KANTO_STORY_VERMILION_SCENE, 3, VermilionCity_EventScript_SeagallopMenu
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox VermilionCity_Text_DittoBoardSeagallop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VermilionCity_EventScript_SeagallopNo
VermilionCity_EventScript_SeagallopMenu::
	message DittoSeagallop_Text_WhereTo
	waitmessage
	call DittoSeagallop_Choose
	closemessage
VermilionCity_EventScript_SeagallopNo::
	return

VermilionCity_EventScript_ShipSetSail::
	msgbox VermilionCity_Text_TheShipSetSail
	release
	end

@ The pier: the sailor wants to see the S.S. TICKET (FLAG_KANTO_GOT_SS_TICKET / ITEM_SS_TICKET, from
@ Bill) before the player walks down to the ship, and again each time they come back up.
VermilionCity_EventScript_CheckTicketLeft::
	lockall
	goto VermilionCity_EventScript_CheckTicket
	end

VermilionCity_EventScript_CheckTicketRight::
	lockall
	goto VermilionCity_EventScript_CheckTicket
	end

VermilionCity_EventScript_ExitedTicketCheck::
	lockall
	setvar VAR_KANTO_STORY_VERMILION_TICKET, 0
	releaseall
	end

VermilionCity_EventScript_CheckTicket::
	applymovement LOCALID_VERMILION_FERRY_SAILOR, Common_Movement_WalkInPlaceFasterLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto_if_eq VAR_KANTO_STORY_VERMILION_SCENE, 3, VermilionCity_EventScript_CheckShipGone
	msgbox VermilionCity_Text_DoYouHaveATicket
	checkitem ITEM_SS_TICKET
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_EventScript_FlashTicket
	goto_if_unset FLAG_KANTO_GOT_SS_TICKET, VermilionCity_EventScript_DontHaveSSTicket
VermilionCity_EventScript_FlashTicket::
	msgbox VermilionCity_Text_FlashedSSTicket
	setvar VAR_KANTO_STORY_VERMILION_TICKET, 1
	releaseall
	end

VermilionCity_EventScript_DontHaveSSTicket::
	goto_if_ge VAR_KANTO_SEVII, 4, VermilionCity_EventScript_CheckFerry
	msgbox VermilionCity_Text_DontHaveNeededSSTicket
	closemessage
	goto VermilionCity_EventScript_WalkUpPier
	end

@ The pier is shut to walkers without a ship; the Seagallop is boarded from the checkpoint.
VermilionCity_EventScript_CheckFerry::
	call VermilionCity_EventScript_Seagallop
	goto_if_ne VAR_0x8006, DITTO_SEA_NONE, DittoSeagallop_Go
	goto VermilionCity_EventScript_LookAtHarbor
	end

VermilionCity_EventScript_CheckShipGone::
	call_if_set FLAG_SYS_GAME_CLEAR, VermilionCity_EventScript_FastShip
	goto_if_ge VAR_KANTO_SEVII, 4, VermilionCity_EventScript_CheckFerry
	msgbox VermilionCity_Text_TheShipSetSail
	closemessage
	goto VermilionCity_EventScript_LookAtHarbor
	end

@ Project Ditto: once the ship has gone, a player who can surf may still look around the harbor.
VermilionCity_EventScript_LookAtHarbor::
	goto_if_set FLAG_DITTO_MEW_SEEN_KANTO, VermilionCity_EventScript_WalkUpPier
	closemessage
	msgbox VermilionCity_Text_LookAroundHarbor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VermilionCity_EventScript_WalkUpPier
	setvar VAR_KANTO_STORY_VERMILION_TICKET, 1
	releaseall
	end

VermilionCity_EventScript_WalkUpPier::
	closemessage
	applymovement LOCALID_VERMILION_FERRY_SAILOR, Common_Movement_FaceOriginalDirection
	applymovement OBJ_EVENT_ID_PLAYER, VermilionCity_Movement_WalkUp
	waitmovement 0
	releaseall
	end

VermilionCity_Movement_WalkUp:
	walk_up
	step_end

@ FireRed's aide only tells the player to look for the other aide on ROUTE 2 and then leaves.
VermilionCity_EventScript_OaksAide::
	lock
	faceplayer
	setflag FLAG_KANTO_STORY_VERMILION_AIDE_TALKED
	msgbox VermilionCity_Text_Route2AideHasPackageForYou
	release
	end

@ Project Ditto: the S.S. AQUA ties up where the S.S. ANNE did (FireRed's harbour; Crystal's Kanto port
@ is not imported). Once the HOENN LEAGUE is beaten and the S.S. ANNE has gone, the pier's sailor offers
@ it before the SEAGALLOP. It is offered only on Wednesdays and Sundays, after its first voyage from OLIVINE.
@ Returns if the player does not board.
VermilionCity_EventScript_FastShip::
	goto_if_ne VAR_KANTO_STORY_VERMILION_SCENE, 3, VermilionCity_EventScript_NoFastShip
	goto_if_set FLAG_TEMP_1A, VermilionCity_EventScript_NoFastShip
	goto_if_unset FLAG_JOHTO_SHIP_FIRST_TIME, VermilionCity_EventScript_NoFastShip
	getweekday
	switch VAR_RESULT
	case WEEKDAY_WEDNESDAY, VermilionCity_EventScript_AskFastShip
	case WEEKDAY_SUNDAY, VermilionCity_EventScript_AskFastShip
VermilionCity_EventScript_NoFastShip::
	return

VermilionCity_EventScript_AskFastShip::
	msgbox VermilionCity_Text_VermilionPortAskBoardingText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VermilionCity_EventScript_FastShipComeAgain
	@ Project Ditto: NEW LINE for Sasha's review (in place of the S.S. TICKET)
	msgbox DittoShip_Text_ChampionAboard
	msgbox VermilionCity_Text_VermilionPortDepartingText
	closemessage
	playse SE_EXIT
	setflag FLAG_JOHTO_HIDE_FAST_SHIP_PASSENGERS_EASTBOUND
	clearflag FLAG_JOHTO_HIDE_FAST_SHIP_PASSENGERS_WESTBOUND
	cleartrainerflag TRAINER_JOHTO_POKEMANIAC_ETHAN
	cleartrainerflag TRAINER_JOHTO_BURGLAR_COREY
	cleartrainerflag TRAINER_JOHTO_BUG_CATCHER_KEN
	cleartrainerflag TRAINER_JOHTO_GUITARIST_CLYDE
	cleartrainerflag TRAINER_JOHTO_POKEFANM_JEREMY
	cleartrainerflag TRAINER_JOHTO_POKEFANF_GEORGIA
	cleartrainerflag TRAINER_JOHTO_SAILOR_KENNETH
	cleartrainerflag TRAINER_JOHTO_TEACHER_SHIRLEY
	cleartrainerflag TRAINER_JOHTO_SCHOOLBOY_NATE
	cleartrainerflag TRAINER_JOHTO_SCHOOLBOY_RICKY
	setflag FLAG_JOHTO_SHIP_DESTINATION_OLIVINE
	setvar VAR_JOHTO_SHIP_SCENE, 1
	warp MAP_FAST_SHIP_1F, 25, 1
	waitstate
	releaseall
	end

VermilionCity_EventScript_FastShipComeAgain::
	msgbox VermilionCity_Text_VermilionPortComeAgainText
	return

@ Off the S.S. AQUA. The end of the first voyage is Crystal's VermilionPort leave-ship scene.
VermilionCity_EventScript_LeaveFastShip::
	lockall
	setvar VAR_JOHTO_SHIP_SCENE, 0
	@ the girl and her grandfather stay aboard until the METAL COAT has been handed over
	call_if_set FLAG_JOHTO_SHIP_GOT_METAL_COAT, VermilionCity_EventScript_GrandpaGoesAshore
	setflag FLAG_JOHTO_HIDE_FAST_SHIP_PASSENGERS_FIRST_TRIP
	clearflag FLAG_JOHTO_HIDE_OLIVINE_PORT_PASSAGE_POKEFAN_M
	setflag FLAG_JOHTO_SHIP_FIRST_TIME
	setflag FLAG_TEMP_1A
	setrespawn HEAL_LOCATION_KANTO_VERMILION_CITY
	releaseall
	end

@ Project Ditto: NEW LINE for Sasha's review
VermilionCity_Text_DittoMaidenVoyage:
	.string "The FAST SHIP S.S.AQUA's first\n"
	.string "voyage sails from OLIVINE CITY.$"

VermilionCity_Text_VermilionPortAskBoardingText:
	.string "Welcome to FAST SHIP S.S.AQUA.\p"
	.string "Will you be boarding today?$"

VermilionCity_Text_VermilionPortDepartingText:
	.string "We're departing soon. Please get on\n"
	.string "board.$"

VermilionCity_Text_VermilionPortComeAgainText:
	.string "We hope to see you again!$"

VermilionCity_Text_DidYouSeeSSAnneInHarbor:
	.string "Did you see the S.S. ANNE moored\n"
	.string "in the harbor?$"

VermilionCity_Text_SSAnneHasDepartedForYear:
	.string "So, the S.S. ANNE has departed?\p"
	.string "She'll be back in VERMILION about\n"
	.string "this time next year.$"

VermilionCity_Text_WelcomeToTheSSAnne:
	.string "Welcome to the S.S. ANNE!$"

VermilionCity_Text_TheShipSetSail:
	.string "The ship set sail.$"

VermilionCity_Text_DittoBoardSeagallop:
	.string "Or would you like to take the\n"
	.string "SEAGALLOP to the SEVII ISLANDS?$"

VermilionCity_Text_DoYouHaveATicket:
	.string "Welcome to the S.S. ANNE!\p"
	.string "Excuse me, do you have a ticket?$"

VermilionCity_Text_FlashedSSTicket:
	.string "{PLAYER} flashed the S.S. TICKET!\p"
	.string "Great!\n"
	.string "Welcome to the S.S. ANNE!$"

VermilionCity_Text_DontHaveNeededSSTicket:
	.string "{PLAYER} doesn't have the needed\n"
	.string "S.S. TICKET.\p"
	.string "Sorry!\p"
	.string "You need a ticket to get aboard.$"

VermilionCity_Text_Route2AideHasPackageForYou:
	.string "Oh, hello, {PLAYER}!\n"
	.string "How are you doing?\p"
	.string "It's me, one of PROF. OAK's AIDES.\p"
	.string "Did you meet the other AIDE?\p"
	.string "He had a package from PROF. OAK\n"
	.string "for you, {PLAYER}.\p"
	.string "He said he'd look for you around\n"
	.string "ROUTE 2, {PLAYER}.\p"
	.string "If you're in the ROUTE 2 area,\n"
	.string "please look for him.$"

VermilionCity_EventScript_GrandpaGoesAshore::
	setflag FLAG_JOHTO_HIDE_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN_TWIN_1
	setflag FLAG_JOHTO_HIDE_FAST_SHIP_CABINS_SE_SSE_GENTLEMAN
	return

@ The sailor strolling the harbour: once the S.S. AQUA calls here, he gives her sailing days.
VermilionCity_EventScript_Sailor::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, VermilionCity_EventScript_SailorFastShip
	msgbox VermilionCity_Text_DittoSSAnneOnceAYear
	release
	end

VermilionCity_EventScript_SailorFastShip::
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox VermilionCity_Text_DittoSailingDays
	goto_if_set FLAG_JOHTO_SHIP_FIRST_TIME, VermilionCity_EventScript_SailorDone
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox VermilionCity_Text_DittoMaidenVoyage
VermilionCity_EventScript_SailorDone::
	release
	end

VermilionCity_Text_DittoSSAnneOnceAYear:
	.string "The S.S. ANNE is a famous luxury\n"
	.string "cruise ship.\p"
	.string "It visits VERMILION once a year.$"

VermilionCity_Text_DittoSailingDays:
	.string "The FAST SHIP S.S.AQUA sails for\n"
	.string "OLIVINE on Wednesdays and Sundays.$"

@ Project Ditto: the gym waits for the S.S. ANNE. A guard stands in front of the door at (14,26), the
@ only way in (the cut tree and the Surf inlet are bypassed by standing here), until the captain has been
@ helped (FLAG_KANTO_GOT_HM01 hides him). FireRed's Cut arrives from the ship, so its gym waits the same way.
VermilionCity_EventScript_GymGuard::
	msgbox VermilionCity_Text_GymGuard, MSGBOX_NPC
	end

VermilionCity_Text_GymGuard:
	.string "The GYM is closed. LT. SURGE is\n"
	.string "aboard the S.S. ANNE right now.\p"
	.string "Come back once the ship has\n"
	.string "sailed.$"

@ Project Ditto: NEW LINE for Sasha's review
VermilionCity_Text_LookAroundHarbor:
	.string "The harbor's quiet without a ship.\p"
	.string "Want to take a look around?$"

VermilionCity_EventScript_DittoOldFisherman::
	goto DittoSeagallop_OldFisherman
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VermilionCity, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION VermilionCity_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE VermilionCity_OnFrame
@ FireRed trigger not placed: (22, 33) VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER == 0 -> VermilionCity_EventScript_CheckTicketLeft
@ FireRed trigger not placed: (23, 33) VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER == 0 -> VermilionCity_EventScript_CheckTicketRight
@ FireRed trigger not placed: (22, 32) VAR_TEMP_1 == 0 -> VermilionCity_EventScript_ExitedTicketCheck
@ FireRed trigger not placed: (23, 32) VAR_TEMP_1 == 0 -> VermilionCity_EventScript_ExitedTicketCheck

VermilionCity_EventScript_Woman::
	msgbox VermilionCity_Text_GrimerMultipliesInSludge, MSGBOX_NPC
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

VermilionCity_Text_BuildingOnThisLand:
	.string "I'm putting up a building on this\n"
	.string "plot of land. I own it all.\p"
	.string "My POKéMON is tamping the land\n"
	.string "to lay the foundation.$"

VermilionCity_Text_Machop:
	.string "MACHOP: Guoh! Gogogoh!$"

VermilionCity_Text_MachopStompingLandFlat:
	.string "A MACHOP is stomping the land flat.$"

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
