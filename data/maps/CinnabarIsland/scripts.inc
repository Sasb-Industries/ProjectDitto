@ Project Ditto: Cinnabar Island. The gym door is locked until the Secret Key has been picked up in the
@ Pokemon Mansion (FireRed: the key ball's hide flag; here its item flag), as in FireRed.
@ Bill's invitation to the Sevii Islands (below) follows Blaine; VAR_TEMP_3 asks for it on the way out
@ of the gym.
CinnabarIsland_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CinnabarIsland_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CinnabarIsland_OnFrame
	.byte 0

CinnabarIsland_OnFrame:
	map_script_2 VAR_TEMP_3, 1, CinnabarIsland_EventScript_BillScene
	map_script_2 VAR_KANTO_SEVII, 9, CinnabarIsland_EventScript_ReturnFromSevii
	.2byte 0

CinnabarIsland_OnTransition::
	call_if_set FLAG_KANTO_ITEM_POKEMON_MANSION_B1F_SECRET_KEY, CinnabarIsland_EventScript_UnlockGym
	call CinnabarIsland_EventScript_SeviiSetup
	end

CinnabarIsland_EventScript_UnlockGym::
	setvar VAR_TEMP_1, 1
	return

CinnabarIsland_EventScript_GymDoorLocked::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	msgbox CinnabarIsland_Text_DoorIsLocked
	closemessage
	applymovement LOCALID_PLAYER, CinnabarIsland_Movement_ForcePlayerFromDoor
	waitmovement 0
	releaseall
	end

CinnabarIsland_Movement_ForcePlayerFromDoor:
	walk_down
	step_end

CinnabarIsland_Text_DoorIsLocked:
	.string "The door is locked…$"


@ Project Ditto: Bill's invitation to the Sevii Islands, after Blaine (FireRed's scene).
CinnabarIsland_EventScript_SeviiSetup::
	goto_if_eq VAR_KANTO_SEVII, 9, CinnabarIsland_EventScript_ReadyReturn
	goto_if_unset FLAG_BADGE_KANTO_7_GET, CinnabarIsland_EventScript_SeviiSetupDone
	goto_if_ne VAR_KANTO_SEVII, 0, CinnabarIsland_EventScript_SeviiSetupDone
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 20, CinnabarIsland_EventScript_BillWaitsInside
	goto_if_gt VAR_0x8005, 5, CinnabarIsland_EventScript_BillWaitsInside
	clearflag FLAG_KANTO_HIDE_CINNABAR_BILL
	setobjectxyperm LOCALID_CINNABAR_BILL, 20, 7
	setobjectmovementtype LOCALID_CINNABAR_BILL, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_CINNABAR_SEAGALLOP, 30, 8
	setvar VAR_TEMP_3, 1
CinnabarIsland_EventScript_SeviiSetupDone::
	return

CinnabarIsland_EventScript_BillWaitsInside::
	setvar VAR_KANTO_SEVII, 1
	clearflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
	return

CinnabarIsland_EventScript_ReadyReturn::
	clearflag FLAG_KANTO_HIDE_CINNABAR_BILL
	setobjectxyperm LOCALID_CINNABAR_BILL, 21, 8
	setobjectmovementtype LOCALID_CINNABAR_BILL, MOVEMENT_TYPE_FACE_UP
	return

CinnabarIsland_EventScript_BillScene::
	lockall
	setvar VAR_TEMP_3, 0
	applymovement LOCALID_CINNABAR_BILL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_CINNABAR_BILL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CINNABAR_BILL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_CINNABAR_BILL, CinnabarIsland_Movement_BillApproach
	waitmovement 0
	msgbox CinnabarIsland_Text_HeyIfItIsntPlayer
	msgbox CinnabarIsland_Text_ComeWithMeToOneIsland, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_EventScript_DeclineSail
	msgbox CinnabarIsland_Text_AllRightLetsGo
	closemessage
	clearflag FLAG_KANTO_HIDE_CINNABAR_SEAGALLOP
	addobject LOCALID_CINNABAR_SEAGALLOP
	applymovement LOCALID_CINNABAR_BILL, CinnabarIsland_Movement_BillFaceBoat
	applymovement LOCALID_CINNABAR_SEAGALLOP, CinnabarIsland_Movement_BoatArrive
	waitmovement 0
	msgbox CinnabarIsland_Text_MyPalsBoatArrived
	closemessage
	applymovement LOCALID_CINNABAR_BILL, CinnabarIsland_Movement_BillBoardBoat
	applymovement OBJ_EVENT_ID_PLAYER, CinnabarIsland_Movement_PlayerBoardBoat
	waitmovement 0
	removeobject LOCALID_CINNABAR_BILL
	setflag FLAG_KANTO_HIDE_CINNABAR_SEAGALLOP
	setvar VAR_KANTO_SEVII, 2
	setvar VAR_0x8006, DITTO_SEA_ONE
	goto DittoSeagallop_Sail
	end

CinnabarIsland_EventScript_DeclineSail::
	msgbox CinnabarIsland_Text_IllBeWaitingInPokeCenter
	closemessage
	applymovement LOCALID_CINNABAR_BILL, CinnabarIsland_Movement_BillToCenter
	waitmovement 0
	removeobject LOCALID_CINNABAR_BILL
	setvar VAR_KANTO_SEVII, 1
	clearflag FLAG_KANTO_HIDE_CINNABAR_POKECENTER_BILL
	releaseall
	end

CinnabarIsland_EventScript_ReturnFromSevii::
	lockall
	msgbox CinnabarIsland_Text_IfYouHaveTriPassYouCanGoAgain
	closemessage
	applymovement LOCALID_CINNABAR_BILL, CinnabarIsland_Movement_BillExit
	waitmovement 0
	removeobject LOCALID_CINNABAR_BILL
	setvar VAR_KANTO_SEVII, 10
	setflag FLAG_KANTO_STORY_SEVII_QUEST_DONE
	setflag FLAG_KANTO_HIDE_TWO_ISLAND_GAME_CORNER_LOSTELLE
	clearflag FLAG_KANTO_HIDE_LOSTELLE_IN_HER_HOME
	releaseall
	end

CinnabarIsland_Movement_BillApproach:
	walk_up
	step_end

CinnabarIsland_Movement_BillExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CinnabarIsland_Movement_BillToCenter:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CinnabarIsland_Movement_BillFaceBoat:
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

CinnabarIsland_Movement_BoatArrive:
	delay_16
	delay_16
	walk_fast_left
	walk_fast_left
	walk_left
	walk_slow_left
	walk_slow_left
	step_end

CinnabarIsland_Movement_BillBoardBoat:
	walk_right
	walk_down
	walk_down
	walk_right
	delay_4
	set_invisible
	step_end

CinnabarIsland_Movement_PlayerBoardBoat:
	walk_down
	walk_right
	walk_down
	walk_down
	walk_in_place_faster_right
	delay_4
	walk_right
	delay_4
	set_invisible
	step_end

CinnabarIsland_Text_HeyIfItIsntPlayer:
	.string "Huh?\n"
	.string "Hey, if it isn't {PLAYER}!$"

CinnabarIsland_Text_ComeWithMeToOneIsland:
	.string "Look, it's me, BILL.\n"
	.string "Long time no see!\p"
	.string "I hope you're still using my\n"
	.string "PC system.\p"
	.string "Well, listen, since we met up here,\n"
	.string "how about spending time with me?\p"
	.string "There's this little island in the far\n"
	.string "south called ONE ISLAND.\p"
	.string "A friend invited me, so I'm on my\n"
	.string "way out there.\p"
	.string "How about it?\n"
	.string "Do you feel like coming with me?$"

CinnabarIsland_Text_AllRightLetsGo:
	.string "All right, then.\n"
	.string "Let's go!$"

CinnabarIsland_Text_MyPalsBoatArrived:
	.string "Looks like my pal's boat arrived,\n"
	.string "too.\p"
	.string "He sent it specially here to\n"
	.string "CINNABAR to pick me up.$"

CinnabarIsland_Text_IllBeWaitingInPokeCenter:
	.string "What, are you too busy?\p"
	.string "Well, all right.\n"
	.string "The boat hasn't arrived yet anyway.\p"
	.string "I'll be waiting at the POKéMON\n"
	.string "CENTER over there.\p"
	.string "Come see me when you're done with\n"
	.string "your business here.$"

CinnabarIsland_Text_IfYouHaveTriPassYouCanGoAgain:
	.string "Hey, wasn't that a long cruise?\p"
	.string "My buddy CELIO seemed to enjoy\n"
	.string "your company.\p"
	.string "I'm sure he'd welcome you if you\n"
	.string "were to visit him again.\p"
	.string "If you have a TRI-PASS, you can\n"
	.string "always take a ferry there from\l"
	.string "VERMILION PORT.\p"
	.string "All right, thanks for your company!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION CinnabarIsland_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE CinnabarIsland_OnFrame
@ FireRed trigger not placed: (20, 5) VAR_TEMP_1 == 0 -> CinnabarIsland_EventScript_GymDoorLocked

CinnabarIsland_EventScript_Woman::
	lock
	faceplayer
	msgbox CinnabarIsland_Text_BlaineLivedHereSinceBeforeLab
	release
	end

CinnabarIsland_EventScript_OldMan::
	msgbox CinnabarIsland_Text_ScientistsExperimentInMansion, MSGBOX_NPC
	end

CinnabarIsland_EventScript_IslandSign::
	msgbox CinnabarIsland_Text_IslandSign, MSGBOX_SIGN
	end

CinnabarIsland_EventScript_PokemonLabSign::
	msgbox CinnabarIsland_Text_PokemonLab, MSGBOX_SIGN
	end

CinnabarIsland_EventScript_GymSign::
	lockall
	msgbox CinnabarIsland_Text_GymSign
	releaseall
	end

CinnabarIsland_Text_BlaineLivedHereSinceBeforeLab:
	.string "CINNABAR GYM's BLAINE is quite the\n"
	.string "odd fellow.\p"
	.string "He's lived on the island since way\n"
	.string "before the LAB was built.$"

CinnabarIsland_Text_ScientistsExperimentInMansion:
	.string "Scientists conduct experiments \n"
	.string "in the burned-out building.\p"
	.string "You know, the one they call the\n"
	.string "POKéMON MANSION.$"

CinnabarIsland_Text_IslandSign:
	.string "CINNABAR ISLAND\n"
	.string "The Fiery Town of Burning Desire$"

CinnabarIsland_Text_PokemonLab:
	.string "POKéMON LAB$"

CinnabarIsland_Text_GymSign:
	.string "CINNABAR ISLAND POKéMON GYM\n"
	.string "LEADER: BLAINE\l"
	.string "The Hotheaded Quiz Master!$"
@ END ditto:import_frlg_events
