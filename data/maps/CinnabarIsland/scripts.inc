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
	map_script_2 VAR_TEMP_3, 2, CinnabarIsland_EventScript_DittoWalkFromCenter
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


@ Project Ditto: Bill's scene after Blaine (FireRed's). He passes on the message CELIO's machine picked up,
@ hands over HM07 (WATERFALL, needed at TOHJO FALLS) and invites the player to ONE ISLAND for a holiday.
@ The invitation can be refused for good: he then waits in the POKéMON CENTER (VAR_KANTO_SEVII 1) and
@ nothing in the main story needs the SEVII ISLANDS.
CinnabarIsland_EventScript_SeviiSetup::
	goto_if_eq VAR_KANTO_SEVII, 2, CinnabarIsland_EventScript_ReadyFromCenter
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

@ The player said yes in the POKéMON CENTER: both come out of its door and walk to the boat.
CinnabarIsland_EventScript_ReadyFromCenter::
	clearflag FLAG_KANTO_HIDE_CINNABAR_BILL
	setobjectxyperm LOCALID_CINNABAR_BILL, 15, 12
	setobjectmovementtype LOCALID_CINNABAR_BILL, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_CINNABAR_SEAGALLOP, 30, 12
	savebgm MUS_RG_FOLLOW_ME
	setvar VAR_TEMP_3, 2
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
	msgbox CinnabarIsland_Text_LookItsMe
	checkitem ITEM_HM_WATERFALL
	call_if_eq VAR_RESULT, FALSE, CinnabarIsland_EventScript_DittoBillNews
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
	goto CinnabarIsland_EventScript_DittoSetSail
	end

@ BILL's news and HM07; the POKéMON CENTER gives them too if the player has not had them.
CinnabarIsland_EventScript_DittoBillNews::
	msgbox CinnabarIsland_Text_DittoBillNews
	giveitem ITEM_HM_WATERFALL
	closemessage
	return

@ The walk from the POKéMON CENTER to the boat (FireRed's).
CinnabarIsland_EventScript_DittoWalkFromCenter::
	lockall
	setvar VAR_TEMP_3, 0
	clearflag FLAG_DONT_TRANSITION_MUSIC
	savebgm MUS_DUMMY
	delay 20
	applymovement LOCALID_CINNABAR_BILL, CinnabarIsland_Movement_ApproachShore
	applymovement OBJ_EVENT_ID_PLAYER, CinnabarIsland_Movement_ApproachShore
	waitmovement 0
	clearflag FLAG_KANTO_HIDE_CINNABAR_SEAGALLOP
	addobject LOCALID_CINNABAR_SEAGALLOP
	applymovement LOCALID_CINNABAR_SEAGALLOP, CinnabarIsland_Movement_BoatArrive
	waitmovement 0
	msgbox CinnabarIsland_Text_MyPalsBoatArrived
	closemessage
	applymovement LOCALID_CINNABAR_BILL, CinnabarIsland_Movement_BillBoardBoatFromShore
	applymovement OBJ_EVENT_ID_PLAYER, CinnabarIsland_Movement_PlayerBoardBoatFromShore
	waitmovement 0
	goto CinnabarIsland_EventScript_DittoSetSail
	end

CinnabarIsland_EventScript_DittoSetSail::
	removeobject LOCALID_CINNABAR_BILL
	setflag FLAG_KANTO_HIDE_CINNABAR_SEAGALLOP
	setvar VAR_KANTO_SEVII, 2
	setvar VAR_0x8004, DITTO_SEA_CINNABAR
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

CinnabarIsland_Movement_ApproachShore:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

CinnabarIsland_Movement_BillBoardBoatFromShore:
	walk_right
	delay_4
	set_invisible
	step_end

CinnabarIsland_Movement_PlayerBoardBoatFromShore:
	walk_right
	delay_4
	walk_right
	delay_4
	set_invisible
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

CinnabarIsland_Text_LookItsMe:
	.string "Look, it's me, BILL.\n"
	.string "Long time no see!\p"
	.string "I hope you're still using my\n"
	.string "PC system.$"

@ Project Ditto: NEW LINE for Sasha's review
CinnabarIsland_Text_DittoBillNews:
	.string "Am I glad I found you!\p"
	.string "My friend CELIO lives on ONE ISLAND.\n"
	.string "His machine picked up a TEAM ROCKET\l"
	.string "message, and he read it to me.\p"
	.string "“Both machines delivered. One to TEAM\n"
	.string "AQUA, one to TEAM MAGMA. Let them fight.\p"
	.string "We will collect what is left of HOENN.”\p"
	.string "And then: “All members, regroup in\n"
	.string "JOHTO.”\p"
	.string "The way to JOHTO starts at VIRIDIAN\n"
	.string "CITY. Take ROUTE 22 west, by the\l"
	.string "lower path, to the big gate.\p"
	.string "That road ends at TOHJO FALLS, though.\n"
	.string "You can't get past without a POKéMON\l"
	.string "that knows WATERFALL.\p"
	.string "Here. You'll need this more than I do.$"

@ Project Ditto: NEW LINE for Sasha's review
CinnabarIsland_Text_ComeWithMeToOneIsland:
	.string "Me, I'm off to ONE ISLAND, a little\n"
	.string "island in the far south.\p"
	.string "It's just a holiday, so skip it if\n"
	.string "you're in a hurry.\p"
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

@ Project Ditto: NEW LINE for Sasha's review (FireRed's last page, changed)
CinnabarIsland_Text_IllBeWaitingInPokeCenter:
	.string "What, are you too busy?\p"
	.string "Well, all right.\n"
	.string "The boat hasn't arrived yet anyway.\p"
	.string "I'll be waiting at the POKéMON\n"
	.string "CENTER over there.\p"
	.string "Come by whenever you like.\n"
	.string "A holiday can wait.$"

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
