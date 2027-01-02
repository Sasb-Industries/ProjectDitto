
CinnabarIsland_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CinnabarIsland_PokemonCenter_1F_OnTransition
	.byte 0

CinnabarIsland_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_KANTO_CINNABAR_ISLAND
	call_if_eq VAR_KANTO_SEVII, 0, CinnabarIsland_PokemonCenter_1F_EventScript_CheckBlaine
	call_if_set FLAG_BADGE_KANTO_7_GET, CinnabarIsland_PokemonCenter_1F_EventScript_CheckNews
	end

@ BILL is here while he waits to sail (VAR_KANTO_SEVII 1), and whenever the player has BLAINE's badge but
@ not yet his news and HM07 (a game saved before he gave them).
CinnabarIsland_PokemonCenter_1F_EventScript_CheckNews::
	checkitem ITEM_HM_WATERFALL
	goto_if_eq VAR_RESULT, FALSE, CinnabarIsland_PokemonCenter_1F_EventScript_ShowBill
	goto_if_eq VAR_KANTO_SEVII, 1, CinnabarIsland_PokemonCenter_1F_EventScript_NoBill
	setflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
	return

CinnabarIsland_PokemonCenter_1F_EventScript_ShowBill::
	clearflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
	return

CinnabarIsland_PokemonCenter_1F_EventScript_CheckBlaine::
	goto_if_unset FLAG_BADGE_KANTO_7_GET, CinnabarIsland_PokemonCenter_1F_EventScript_NoBill
	setvar VAR_KANTO_SEVII, 1
	clearflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
CinnabarIsland_PokemonCenter_1F_EventScript_NoBill::
	return

@ Project Ditto: BILL waits here after being turned down outside (FireRed's scene: on YES both leave for
@ the boat). A player who has not had his news and HM07 gets them here first.
CinnabarIsland_PokemonCenter_1F_EventScript_Bill::
	lock
	faceplayer
	checkitem ITEM_HM_WATERFALL
	goto_if_eq VAR_RESULT, FALSE, CinnabarIsland_PokemonCenter_1F_EventScript_BillNews
	goto_if_ne VAR_KANTO_SEVII, 1, CinnabarIsland_PokemonCenter_1F_EventScript_BillGoodbye
	msgbox CinnabarIsland_PokemonCenter_1F_Text_ReadyToSailToOneIsland, MSGBOX_YESNO
	goto CinnabarIsland_PokemonCenter_1F_EventScript_BillAnswer
	end

CinnabarIsland_PokemonCenter_1F_EventScript_BillNews::
	msgbox CinnabarIsland_PokemonCenter_1F_Text_HopedYoudDropBy
	call CinnabarIsland_EventScript_DittoBillNews
	goto_if_ne VAR_KANTO_SEVII, 1, CinnabarIsland_PokemonCenter_1F_EventScript_BillGoodbye
	msgbox CinnabarIsland_PokemonCenter_1F_Text_StillComing, MSGBOX_YESNO
	goto CinnabarIsland_PokemonCenter_1F_EventScript_BillAnswer
	end

CinnabarIsland_PokemonCenter_1F_EventScript_BillAnswer::
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonCenter_1F_EventScript_NotReady
	msgbox CinnabarIsland_PokemonCenter_1F_Text_LetsGo
	closemessage
	playbgm MUS_RG_FOLLOW_ME, FALSE
	savebgm MUS_RG_FOLLOW_ME
	setflag FLAG_DONT_TRANSITION_MUSIC
	setflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
	delay 20
	call_if_eq VAR_FACING, DIR_SOUTH, CinnabarIsland_PokemonCenter_1F_EventScript_ExitWithBillSouth
	call_if_eq VAR_FACING, DIR_EAST, CinnabarIsland_PokemonCenter_1F_EventScript_ExitWithBillEast
	call_if_eq VAR_FACING, DIR_WEST, CinnabarIsland_PokemonCenter_1F_EventScript_ExitWithBillWest
	removeobject LOCALID_CINNABAR_POKEMON_CENTER_BILL
	setvar VAR_KANTO_SEVII, 2
	warp MAP_CINNABAR_ISLAND, 14, 11
	waitstate
	release
	end

CinnabarIsland_PokemonCenter_1F_EventScript_NotReady::
	msgbox CinnabarIsland_PokemonCenter_1F_Text_OhNotDoneYet
	release
	end

CinnabarIsland_PokemonCenter_1F_EventScript_BillGoodbye::
	msgbox CinnabarIsland_PokemonCenter_1F_Text_TakeCare
	release
	end

CinnabarIsland_PokemonCenter_1F_EventScript_ExitWithBillSouth::
	applymovement LOCALID_CINNABAR_POKEMON_CENTER_BILL, CinnabarIsland_PokemonCenter_1F_Movement_BillExit
	applymovement OBJ_EVENT_ID_PLAYER, CinnabarIsland_PokemonCenter_1F_Movement_PlayerExitSouth
	waitmovement 0
	return

CinnabarIsland_PokemonCenter_1F_EventScript_ExitWithBillEast::
	applymovement LOCALID_CINNABAR_POKEMON_CENTER_BILL, CinnabarIsland_PokemonCenter_1F_Movement_BillExitEast
	applymovement OBJ_EVENT_ID_PLAYER, CinnabarIsland_PokemonCenter_1F_Movement_PlayerExitEast
	waitmovement 0
	return

CinnabarIsland_PokemonCenter_1F_EventScript_ExitWithBillWest::
	applymovement LOCALID_CINNABAR_POKEMON_CENTER_BILL, CinnabarIsland_PokemonCenter_1F_Movement_BillExit
	applymovement OBJ_EVENT_ID_PLAYER, CinnabarIsland_PokemonCenter_1F_Movement_PlayerExitWest
	waitmovement 0
	return

CinnabarIsland_PokemonCenter_1F_Movement_BillExit:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	delay_8
	set_invisible
	step_end

CinnabarIsland_PokemonCenter_1F_Movement_PlayerExitSouth:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	delay_16
	walk_down
	step_end

CinnabarIsland_PokemonCenter_1F_Movement_BillExitEast:
	walk_up
	walk_left
	walk_left
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	delay_8
	set_invisible
	step_end

CinnabarIsland_PokemonCenter_1F_Movement_PlayerExitEast:
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	delay_8
	walk_down
	delay_8
	set_invisible
	step_end

CinnabarIsland_PokemonCenter_1F_Movement_PlayerExitWest:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	delay_16
	walk_down
	step_end

CinnabarIsland_PokemonCenter_1F_Text_ReadyToSailToOneIsland:
	.string "BILL: Hey, you kept me waiting!\n"
	.string "Ready to set sail to ONE ISLAND?$"

CinnabarIsland_PokemonCenter_1F_Text_LetsGo:
	.string "Well, that's it.\n"
	.string "Let's go!$"

@ Project Ditto: NEW LINE for Sasha's review
CinnabarIsland_PokemonCenter_1F_Text_OhNotDoneYet:
	.string "Oh, you're still not done yet?\p"
	.string "Well, it's only a holiday.\n"
	.string "No rush.$"

@ Project Ditto: NEW LINE for Sasha's review
CinnabarIsland_PokemonCenter_1F_Text_HopedYoudDropBy:
	.string "BILL: {PLAYER}!\n"
	.string "I was hoping you'd drop in.$"

@ Project Ditto: NEW LINE for Sasha's review
CinnabarIsland_PokemonCenter_1F_Text_StillComing:
	.string "And I'm still off to ONE ISLAND for\n"
	.string "that holiday.\p"
	.string "Are you coming?$"

@ Project Ditto: NEW LINE for Sasha's review
CinnabarIsland_PokemonCenter_1F_Text_TakeCare:
	.string "BILL: Take care out there,\n"
	.string "{PLAYER}!$"

@ Project Ditto: NEW LINE for Sasha's review
CinnabarIsland_PokemonCenter_1F_EventScript_Gentleman::
	msgbox CinnabarIsland_PokemonCenter_1F_Gentleman_Line, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_1F_Gentleman_Line:
	.string "Do you have lots of friends?\p"
	.string "It's worth taking the time to make new\n"
	.string "ones.$"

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
