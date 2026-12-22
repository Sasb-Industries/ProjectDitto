
TwoIsland_JoyfulGameCorner_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TwoIsland_JoyfulGameCorner_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TwoIsland_JoyfulGameCorner_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TwoIsland_JoyfulGameCorner_OnFrame
	.byte 0

TwoIsland_JoyfulGameCorner_OnTransition:
	call_if_ge VAR_KANTO_SEVII, 8, TwoIsland_JoyfulGameCorner_EventScript_LostelleHomePos
	end

TwoIsland_JoyfulGameCorner_EventScript_LostelleHomePos::
	setobjectxyperm LOCALID_JOYFUL_GAME_CORNER_DADDY, 6, 2
	setobjectmovementtype LOCALID_JOYFUL_GAME_CORNER_DADDY, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_JOYFUL_GAME_CORNER_LOSTELLE, MOVEMENT_TYPE_LOOK_AROUND
	return

TwoIsland_JoyfulGameCorner_OnWarp:
	map_script_2 VAR_KANTO_SEVII, 6, TwoIsland_JoyfulGameCorner_EventScript_TurnPlayerNorth
	.2byte 0

TwoIsland_JoyfulGameCorner_EventScript_TurnPlayerNorth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	end

TwoIsland_JoyfulGameCorner_OnFrame:
	map_script_2 VAR_KANTO_SEVII, 4, TwoIsland_JoyfulGameCorner_EventScript_HelpFind
	map_script_2 VAR_KANTO_SEVII, 6, TwoIsland_JoyfulGameCorner_EventScript_Found
	.2byte 0

TwoIsland_JoyfulGameCorner_EventScript_Found::
	lockall
	msgbox TwoIsland_JoyfulGameCorner_Text_YouRescuedLostelle
	checkplayergender
	call_if_eq VAR_RESULT, MALE, TwoIsland_JoyfulGameCorner_EventScript_BigGuy
	call_if_eq VAR_RESULT, FEMALE, TwoIsland_JoyfulGameCorner_EventScript_BigGirl
	msgbox TwoIsland_JoyfulGameCorner_Text_LostelleItsOkayDaddy
	closemessage
	applymovement LOCALID_JOYFUL_GAME_CORNER_LOSTELLE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	setvar VAR_KANTO_SEVII, 7
	releaseall
	end

TwoIsland_JoyfulGameCorner_EventScript_BigGuy::
	bufferstring STR_VAR_1, TwoIsland_JoyfulGameCorner_Text_DittoBigGuy
	return

TwoIsland_JoyfulGameCorner_EventScript_BigGirl::
	bufferstring STR_VAR_1, TwoIsland_JoyfulGameCorner_Text_DittoBigGirl
	return

TwoIsland_JoyfulGameCorner_EventScript_HelpFind::
	lockall
	applymovement LOCALID_JOYFUL_GAME_CORNER_DADDY, TwoIsland_JoyfulGameCorner_Movement_DaddyPacing
	waitmovement 0
	msgbox TwoIsland_JoyfulGameCorner_Text_WhereHasLostelleGottenTo
	closemessage
	applymovement LOCALID_JOYFUL_GAME_CORNER_DADDY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_JOYFUL_GAME_CORNER_DADDY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_JOYFUL_GAME_CORNER_DADDY, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_JOYFUL_GAME_CORNER_DADDY, TwoIsland_JoyfulGameCorner_Movement_DaddyApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox TwoIsland_JoyfulGameCorner_Text_PleaseHelpFindLostelle
	closemessage
	playse SE_DOOR
	waitse
	applymovement OBJ_EVENT_ID_PLAYER, TwoIsland_JoyfulGameCorner_Movement_PlayerFaceDaddy
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_BOY, FALSE
	addobject LOCALID_JOYFUL_GAME_CORNER_BIKER
	applymovement LOCALID_JOYFUL_GAME_CORNER_BIKER, TwoIsland_JoyfulGameCorner_Movement_BikerLookAround
	waitmovement 0
	msgbox TwoIsland_JoyfulGameCorner_Text_IsThisOnlyThreeIsland
	applymovement LOCALID_JOYFUL_GAME_CORNER_BIKER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox TwoIsland_JoyfulGameCorner_Text_ThisIsTwoIslandMoveIt
	msgbox TwoIsland_JoyfulGameCorner_Text_TheseIslandsAreConfusing
	closemessage
	applymovement LOCALID_JOYFUL_GAME_CORNER_BIKER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_JOYFUL_GAME_CORNER_BIKER
	fadedefaultbgm
	delay 60
	msgbox TwoIsland_JoyfulGameCorner_Text_PunkScuffedUpMyFloor
	clearflag FLAG_KANTO_HIDE_THREE_ISLAND_LONE_BIKER
	setvar VAR_KANTO_SEVII_BIKERS, 2
	setvar VAR_KANTO_SEVII, 5
	releaseall
	end

TwoIsland_JoyfulGameCorner_Movement_DaddyPacing:
	walk_left
	walk_right
	walk_right
	delay_8
	walk_in_place_faster_up
	delay_16
	step_end

TwoIsland_JoyfulGameCorner_Movement_DaddyApproach:
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

TwoIsland_JoyfulGameCorner_Movement_PlayerFaceDaddy:
	walk_left
	walk_in_place_faster_right
	step_end

TwoIsland_JoyfulGameCorner_Movement_BikerLookAround:
	walk_in_place_faster_left
	delay_8
	walk_in_place_faster_right
	delay_8
	walk_in_place_faster_up
	step_end

TwoIsland_JoyfulGameCorner_EventScript_InfoMan::
	lock
	faceplayer
	goto_if_ge VAR_KANTO_SEVII, 6, TwoIsland_JoyfulGameCorner_EventScript_GamesSoon
	msgbox TwoIsland_JoyfulGameCorner_Text_NotRunningAnyGamesToday
	release
	end

TwoIsland_JoyfulGameCorner_EventScript_GamesSoon::
	msgbox TwoIsland_JoyfulGameCorner_Text_GetGamesGoingSoon
	release
	end

TwoIsland_JoyfulGameCorner_EventScript_LostellesDaddy::
	lock
	faceplayer
	goto_if_ge VAR_KANTO_SEVII, 7, TwoIsland_JoyfulGameCorner_EventScript_DaddyHasLostelle
	msgbox TwoIsland_JoyfulGameCorner_Text_PleaseGoToThreeIsland
	release
	end

TwoIsland_JoyfulGameCorner_EventScript_DaddyHasLostelle::
	goto_if_set FLAG_KANTO_STORY_GOT_SEVII_MOON_STONE, TwoIsland_JoyfulGameCorner_EventScript_Running
	goto_if_ge VAR_KANTO_SEVII, 8, TwoIsland_JoyfulGameCorner_EventScript_GiveMoonStone
	msgbox TwoIsland_JoyfulGameCorner_Text_ThisIsForMe
	setvar VAR_KANTO_SEVII, 8
	playfanfare MUS_OBTAIN_TMHM
	message TwoIsland_JoyfulGameCorner_Text_HandedMeteoriteToLostellesDaddy
	waitmessage
	waitfanfare
	removeitem ITEM_METEORITE
	msgbox TwoIsland_JoyfulGameCorner_Text_OhThisIsFromBill
TwoIsland_JoyfulGameCorner_EventScript_GiveMoonStone::
	giveitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KANTO_STORY_GOT_SEVII_MOON_STONE
	release
	end

TwoIsland_JoyfulGameCorner_EventScript_Running::
	msgbox TwoIsland_JoyfulGameCorner_Text_IllGetGameCornerRunning
	release
	end

TwoIsland_JoyfulGameCorner_Text_DittoBigGuy:
	.string "big guy$"

TwoIsland_JoyfulGameCorner_Text_DittoBigGirl:
	.string "big girl$"

TwoIsland_JoyfulGameCorner_Text_YouRescuedLostelle:
	.string "So you rescued LOSTELLE?\n"
	.string "How can I thank you?\p"
	.string "LOSTELLE, darling, forgive me!\p"
	.string "Daddy didn't know you were scared\n"
	.string "and in trouble!$"

TwoIsland_JoyfulGameCorner_Text_LostelleItsOkayDaddy:
	.string "LOSTELLE: It's okay, Daddy.\n"
	.string "I got to be friends with {PLAYER}!$"

TwoIsland_JoyfulGameCorner_Text_WhereHasLostelleGottenTo:
	.string "Now, where's LOSTELLE gotten to\n"
	.string "today?\p"
	.string "She always brings me lunch every\n"
	.string "day right about now…$"

TwoIsland_JoyfulGameCorner_Text_PleaseHelpFindLostelle:
	.string "Hm? You, there!\n"
	.string "Are you a friend of LOSTELLE's?\p"
	.string "Have you seen LOSTELLE around?\n"
	.string "I don't know where she might be.\l"
	.string "She should've been here long ago.\p"
	.string "LOSTELLE's a cutie - she got my\n"
	.string "looks - so what if someone…\p"
	.string "What if something's happened to\n"
	.string "my LOSTELLE?!\p"
	.string "Please, help me find her!\n"
	.string "Please go search THREE ISLAND!$"

TwoIsland_JoyfulGameCorner_Text_IsThisOnlyThreeIsland:
	.string "Hah? What is this GAME CORNER?\n"
	.string "How much sadder can this get?\p"
	.string "Those clowns…\p"
	.string "They said they'd be waiting on the\n"
	.string "island, so where are they?\p"
	.string "Hey, you! Is this the only THREE\n"
	.string "ISLAND around here?$"

TwoIsland_JoyfulGameCorner_Text_ThisIsTwoIslandMoveIt:
	.string "Try waking up before you crawl out\n"
	.string "of bed, you punk.\p"
	.string "This is TWO ISLAND!\p"
	.string "Move it! Get your filthy motorbike\n"
	.string "out of my place!$"

TwoIsland_JoyfulGameCorner_Text_TheseIslandsAreConfusing:
	.string "Huh…\n"
	.string "Oh, oh, gotcha.\p"
	.string "Tch…\n"
	.string "These islands are confusing…$"

TwoIsland_JoyfulGameCorner_Text_PunkScuffedUpMyFloor:
	.string "Would you look at that?\n"
	.string "That punk scuffed up my floor.$"

TwoIsland_JoyfulGameCorner_Text_NotRunningAnyGamesToday:
	.string "I'm sorry.\n"
	.string "We're not running any games today.$"

TwoIsland_JoyfulGameCorner_Text_GetGamesGoingSoon:
	.string "We'll get the games going soon\n"
	.string "for you!$"

TwoIsland_JoyfulGameCorner_Text_PleaseGoToThreeIsland:
	.string "Hey, but listen! I'm begging you,\n"
	.string "you have to go to THREE ISLAND.\p"
	.string "If anything were to happen to my\n"
	.string "LOSTELLE…\p"
	.string "My place is the house with the red\n"
	.string "roof on THREE ISLAND.\p"
	.string "She may just show up late here,\n"
	.string "so I can't run off anywhere.\p"
	.string "That's why I have to get you to do\n"
	.string "me this big favor.$"

TwoIsland_JoyfulGameCorner_Text_ThisIsForMe:
	.string "Oh, what's that?\n"
	.string "You're saying that this is for me?\p"
	.string "How did you know that I love rare\n"
	.string "rocks and gems?\p"
	.string "You sure know how to make a guy\n"
	.string "happy.$"

TwoIsland_JoyfulGameCorner_Text_HandedMeteoriteToLostellesDaddy:
	.string "{PLAYER} handed the METEORITE\n"
	.string "to LOSTELLE's daddy.$"

TwoIsland_JoyfulGameCorner_Text_OhThisIsFromBill:
	.string "Oh, I see, this is from BILL!\n"
	.string "You have to thank him for me!\p"
	.string "You know, you've been fantastic.\n"
	.string "I want you to have this.$"

TwoIsland_JoyfulGameCorner_Text_IllGetGameCornerRunning:
	.string "All right, I'll get the GAME CORNER\n"
	.string "running right away.\p"
	.string "You have to come visit with a\n"
	.string "friend.$"

@ Project Ditto: NEW LINE for Sasha's review
TwoIsland_JoyfulGameCorner_EventScript_ShowPokemonJumpRecords::
	msgbox TwoIsland_JoyfulGameCorner_ShowPokemonJumpRecords_Line, MSGBOX_SIGN
	end

TwoIsland_JoyfulGameCorner_ShowPokemonJumpRecords_Line:
	.string "The POKéMON JUMP record board is blank.$"

@ Project Ditto: NEW LINE for Sasha's review
TwoIsland_JoyfulGameCorner_EventScript_ShowDodrioBerryPickingRecords::
	msgbox TwoIsland_JoyfulGameCorner_ShowDodrioBerryPickingRecords_Line, MSGBOX_SIGN
	end

TwoIsland_JoyfulGameCorner_ShowDodrioBerryPickingRecords_Line:
	.string "The BERRY-PICKING record board is blank.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TwoIsland_JoyfulGameCorner, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION TwoIsland_JoyfulGameCorner_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE TwoIsland_JoyfulGameCorner_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE TwoIsland_JoyfulGameCorner_OnFrame; MAP_SCRIPT_ON_LOAD CableClub_OnLoad

TwoIsland_JoyfulGameCorner_EventScript_Lostelle::
	lock
	faceplayer
	msgbox TwoIsland_JoyfulGameCorner_Text_PleaseShowMeYouBeingCool
	release
	end

TwoIsland_JoyfulGameCorner_Text_PleaseShowMeYouBeingCool:
	.string "Listen, listen!\p"
	.string "Please show me you being cool\n"
	.string "again!$"
@ END ditto:import_frlg_events
