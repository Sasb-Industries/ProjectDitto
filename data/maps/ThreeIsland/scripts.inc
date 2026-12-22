
ThreeIsland_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_OnTransition
	.byte 0

ThreeIsland_OnTransition:
	call_if_ge VAR_KANTO_SEVII, 6, ThreeIsland_EventScript_HideAntiBikers
	call_if_eq VAR_KANTO_SEVII_BIKERS, 4, ThreeIsland_EventScript_AntiBikersLookAround
	end

ThreeIsland_EventScript_HideAntiBikers::
	setflag FLAG_KANTO_HIDE_THREE_ISLAND_ANTIBIKERS
	return

ThreeIsland_EventScript_AntiBikersLookAround::
	setobjectmovementtype LOCALID_THREE_ISLAND_ANTIBIKER1, MOVEMENT_TYPE_LOOK_AROUND
	setobjectmovementtype LOCALID_THREE_ISLAND_ANTIBIKER2, MOVEMENT_TYPE_LOOK_AROUND
	return

ThreeIsland_EventScript_Biker::
	lock
	setvar VAR_TEMP_1, 2
	call ThreeIsland_EventScript_Argument
	release
	end

ThreeIsland_EventScript_AntiBiker1::
	lock
	goto_if_set FLAG_KANTO_STORY_GOT_SEVII_FULL_RESTORE, ThreeIsland_EventScript_AntiBiker1Done
	goto_if_eq VAR_KANTO_SEVII_BIKERS, 4, ThreeIsland_EventScript_GiveFullRestore
	setvar VAR_TEMP_1, 0
	call ThreeIsland_EventScript_Argument
	release
	end

ThreeIsland_EventScript_AntiBiker1Done::
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER1, Common_Movement_FacePlayer
	waitmovement 0
	msgbox ThreeIsland_Text_YouveGotImpressiveMons
	release
	end

ThreeIsland_EventScript_GiveFullRestore::
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER1, Common_Movement_FacePlayer
	waitmovement 0
	msgbox ThreeIsland_Text_ThankYouOhYourMonGotHurt
	giveitem ITEM_FULL_RESTORE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KANTO_STORY_GOT_SEVII_FULL_RESTORE
	msgbox ThreeIsland_Text_YouveGotImpressiveMons
	release
	end

ThreeIsland_EventScript_Argument::
	call_if_eq VAR_TEMP_1, 1, ThreeIsland_EventScript_FaceLeft
	call_if_eq VAR_TEMP_1, 2, ThreeIsland_EventScript_FaceLeft
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER1, ThreeIsland_Movement_SpeakRight
	waitmovement 0
	msgbox ThreeIsland_Text_GoBackToKanto
	call_if_eq VAR_TEMP_1, 0, ThreeIsland_EventScript_FaceRight
	call_if_eq VAR_TEMP_1, 1, ThreeIsland_EventScript_FaceRight
	call_if_eq VAR_TEMP_1, 2, ThreeIsland_EventScript_FaceBiker
	applymovement LOCALID_THREE_ISLAND_BIKER1, ThreeIsland_Movement_SpeakLeft
	waitmovement 0
	msgbox ThreeIsland_Text_BossIsOnHisWay
	call_if_eq VAR_TEMP_1, 0, ThreeIsland_EventScript_FaceUp
	call_if_eq VAR_TEMP_1, 1, ThreeIsland_EventScript_FaceUp
	call_if_eq VAR_TEMP_1, 2, ThreeIsland_EventScript_FaceAntiBiker
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER2, ThreeIsland_Movement_SpeakRight
	waitmovement 0
	msgbox ThreeIsland_Text_GetOffIslandNow
	call_if_eq VAR_TEMP_1, 0, ThreeIsland_EventScript_FaceRight
	call_if_eq VAR_TEMP_1, 1, ThreeIsland_EventScript_FaceRight
	call_if_eq VAR_TEMP_1, 2, ThreeIsland_EventScript_FaceBiker
	applymovement LOCALID_THREE_ISLAND_BIKER3, ThreeIsland_Movement_SpeakLeft
	waitmovement 0
	msgbox ThreeIsland_Text_WhosGonnaMakeMe
	return

ThreeIsland_EventScript_FaceUp::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

ThreeIsland_EventScript_FaceLeft::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

ThreeIsland_EventScript_FaceRight::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

ThreeIsland_EventScript_FaceBiker::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8004, 9, ThreeIsland_EventScript_FaceUp
	goto ThreeIsland_EventScript_FaceRight
	end

ThreeIsland_EventScript_FaceAntiBiker::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8004, 9, ThreeIsland_EventScript_FaceLeft
	goto ThreeIsland_EventScript_FaceUp
	end

ThreeIsland_EventScript_AntiBiker2::
	lock
	goto_if_eq VAR_KANTO_SEVII_BIKERS, 4, ThreeIsland_EventScript_AntiBiker2Gone
	setvar VAR_TEMP_1, 1
	call ThreeIsland_EventScript_Argument
	release
	end

ThreeIsland_EventScript_AntiBiker2Gone::
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER2, Common_Movement_FacePlayer
	waitmovement 0
	msgbox ThreeIsland_Text_LostelleWentOffTowardsBondBridge
	release
	end

@ Coordinate triggers, row 27 (bikers 2): the boss arrives; row 26 (bikers 3): the fight.
ThreeIsland_EventScript_BikerBossIntro::
	lockall
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER1, ThreeIsland_Movement_SpeakRight
	waitmovement 0
	msgbox ThreeIsland_Text_AreYouBossGoBackToKanto
	applymovement LOCALID_PAXTON, ThreeIsland_Movement_SpeakLeft
	waitmovement 0
	msgbox ThreeIsland_Text_JustGotHerePal
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER1, ThreeIsland_Movement_SpeakRight
	waitmovement 0
	msgbox ThreeIsland_Text_FollowersRaisingHavoc
	applymovement LOCALID_PAXTON, ThreeIsland_Movement_SpeakLeft
	waitmovement 0
	msgbox ThreeIsland_Text_OughtToBeThankingUs
	applymovement LOCALID_THREE_ISLAND_ANTIBIKER1, ThreeIsland_Movement_SpeakRight
	waitmovement 0
	msgbox ThreeIsland_Text_YouCowardsToughInPack
	setvar VAR_KANTO_SEVII_BIKERS, 3
	releaseall
	end

ThreeIsland_EventScript_BattleLeft::
	lockall
	setvar VAR_TEMP_1, 0
	goto ThreeIsland_EventScript_BattleBikers
	end

ThreeIsland_EventScript_BattleMidLeft::
	lockall
	setvar VAR_TEMP_1, 1
	goto ThreeIsland_EventScript_BattleBikers
	end

ThreeIsland_EventScript_BattleMid::
	lockall
	setvar VAR_TEMP_1, 2
	goto ThreeIsland_EventScript_BattleBikers
	end

ThreeIsland_EventScript_BattleMidRight::
	lockall
	setvar VAR_TEMP_1, 3
	goto ThreeIsland_EventScript_BattleBikers
	end

ThreeIsland_EventScript_BattleRight::
	lockall
	setvar VAR_TEMP_1, 4
	goto ThreeIsland_EventScript_BattleBikers
	end

ThreeIsland_EventScript_BattleBikers::
	applymovement LOCALID_THREE_ISLAND_BIKER1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_THREE_ISLAND_BIKER1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_THREE_ISLAND_BIKER1, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_THREE_ISLAND_BIKER1, ThreeIsland_Movement_BikerApproach
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_BOY, FALSE
	msgbox ThreeIsland_Text_WannaMakeSomethingOfYourStaring, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ThreeIsland_EventScript_LeaveBikers
	msgbox ThreeIsland_Text_Biker1Intro
	setvar VAR_LAST_TALKED, LOCALID_THREE_ISLAND_BIKER1
	trainerbattle_no_intro TRAINER_KANTO_BIKER_GOON, ThreeIsland_Text_Biker1Defeat
	applymovement LOCALID_THREE_ISLAND_BIKER1, ThreeIsland_Movement_BikerSpeak
	waitmovement 0
	msgbox ThreeIsland_Text_Biker1PostBattle
	closemessage
	applymovement LOCALID_THREE_ISLAND_BIKER2, ThreeIsland_Movement_BikerApproach
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_BOY, FALSE
	msgbox ThreeIsland_Text_Biker2Intro
	setvar VAR_LAST_TALKED, LOCALID_THREE_ISLAND_BIKER2
	trainerbattle_no_intro TRAINER_KANTO_BIKER_GOON_2, ThreeIsland_Text_Biker2Defeat
	applymovement LOCALID_THREE_ISLAND_BIKER2, ThreeIsland_Movement_BikerSpeak
	waitmovement 0
	msgbox ThreeIsland_Text_Biker2PostBattle
	closemessage
	applymovement LOCALID_THREE_ISLAND_BIKER3, ThreeIsland_Movement_BikerApproach
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_BOY, FALSE
	msgbox ThreeIsland_Text_Biker3Intro
	setvar VAR_LAST_TALKED, LOCALID_THREE_ISLAND_BIKER3
	trainerbattle_no_intro TRAINER_KANTO_BIKER_GOON_3, ThreeIsland_Text_Biker3Defeat
	applymovement LOCALID_THREE_ISLAND_BIKER3, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_THREE_ISLAND_BIKER4, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_THREE_ISLAND_BIKER5, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox ThreeIsland_Text_Biker3PostBattle
	closemessage
	delay 45
	call_if_eq VAR_TEMP_1, 0, ThreeIsland_EventScript_PaxtonLeft
	call_if_eq VAR_TEMP_1, 1, ThreeIsland_EventScript_PaxtonMidLeft
	call_if_eq VAR_TEMP_1, 2, ThreeIsland_EventScript_PaxtonMid
	call_if_eq VAR_TEMP_1, 3, ThreeIsland_EventScript_PaxtonMidRight
	call_if_eq VAR_TEMP_1, 4, ThreeIsland_EventScript_PaxtonRight
	playbgm MUS_RG_ENCOUNTER_BOY, FALSE
	msgbox ThreeIsland_Text_PaxtonIntro
	setvar VAR_LAST_TALKED, LOCALID_PAXTON
	trainerbattle_no_intro TRAINER_KANTO_CUE_BALL_PAXTON, ThreeIsland_Text_PaxtonDefeat
	msgbox ThreeIsland_Text_PaxtonPostBattle
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PAXTON
	removeobject LOCALID_THREE_ISLAND_BIKER1
	removeobject LOCALID_THREE_ISLAND_BIKER2
	removeobject LOCALID_THREE_ISLAND_BIKER3
	removeobject LOCALID_THREE_ISLAND_BIKER4
	removeobject LOCALID_THREE_ISLAND_BIKER5
	removeobject LOCALID_THREE_ISLAND_BIKER6
	fadescreen FADE_FROM_BLACK
	setvar VAR_KANTO_SEVII_BIKERS, 4
	releaseall
	end

ThreeIsland_EventScript_PaxtonLeft::
	applymovement LOCALID_THREE_ISLAND_BIKER3, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PAXTON, ThreeIsland_Movement_PaxtonLeft
	waitmovement 0
	return

ThreeIsland_EventScript_PaxtonMidLeft::
	applymovement LOCALID_THREE_ISLAND_BIKER3, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PAXTON, ThreeIsland_Movement_PaxtonMidLeft
	waitmovement 0
	return

ThreeIsland_EventScript_PaxtonMid::
	applymovement LOCALID_THREE_ISLAND_BIKER3, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PAXTON, ThreeIsland_Movement_PaxtonMid
	applymovement OBJ_EVENT_ID_PLAYER, ThreeIsland_Movement_PlayerFacePaxton
	waitmovement 0
	return

ThreeIsland_EventScript_PaxtonMidRight::
	applymovement LOCALID_THREE_ISLAND_BIKER3, Common_Movement_WalkInPlaceFasterDown
	applymovement OBJ_EVENT_ID_PLAYER, ThreeIsland_Movement_PlayerFacePaxton
	applymovement LOCALID_PAXTON, ThreeIsland_Movement_PaxtonMidRight
	waitmovement 0
	return

ThreeIsland_EventScript_PaxtonRight::
	applymovement LOCALID_THREE_ISLAND_BIKER3, Common_Movement_WalkInPlaceFasterDown
	applymovement OBJ_EVENT_ID_PLAYER, ThreeIsland_Movement_PlayerFacePaxton
	applymovement LOCALID_PAXTON, ThreeIsland_Movement_PaxtonRight
	waitmovement 0
	return

ThreeIsland_EventScript_LeaveBikers::
	msgbox ThreeIsland_Text_ThatsSmart
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, ThreeIsland_Movement_PlayerLeave
	waitmovement 0
	applymovement LOCALID_THREE_ISLAND_BIKER1, ThreeIsland_Movement_Biker1Return
	waitmovement 0
	fadedefaultbgm
	releaseall
	end

ThreeIsland_Movement_SpeakLeft:
	walk_in_place_left
	step_end

ThreeIsland_Movement_SpeakRight:
	walk_in_place_right
	step_end

ThreeIsland_Movement_PlayerLeave:
	walk_down
	step_end

ThreeIsland_Movement_BikerApproach:
	walk_down
	step_end

ThreeIsland_Movement_Biker1Return:
	walk_up
	walk_in_place_faster_left
	step_end

ThreeIsland_Movement_BikerSpeak:
	walk_in_place_down
	step_end

ThreeIsland_Movement_PaxtonLeft:
	walk_down
	walk_left
	walk_in_place_faster_down
	step_end

ThreeIsland_Movement_PaxtonMidLeft:
	walk_down
	step_end

ThreeIsland_Movement_PaxtonMid:
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

ThreeIsland_Movement_PlayerFacePaxton:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

ThreeIsland_Movement_PaxtonMidRight:
	walk_down
	walk_down
	walk_right
	walk_in_place_faster_right
	step_end

ThreeIsland_Movement_PaxtonRight:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_in_place_faster_right
	step_end

ThreeIsland_Text_YouveGotImpressiveMons:
	.string "You've got seriously impressive\n"
	.string "POKéMON with you.$"

ThreeIsland_Text_ThankYouOhYourMonGotHurt:
	.string "Thank you! Those goons were\n"
	.string "nothing but bad trouble.\p"
	.string "Oh, look, your POKéMON got hurt\n"
	.string "on my account.$"

ThreeIsland_Text_GoBackToKanto:
	.string "We don't need you people bringing\n"
	.string "your noise and trouble here!\p"
	.string "We're asking you to go back to\n"
	.string "KANTO!$"

ThreeIsland_Text_BossIsOnHisWay:
	.string "Hey, go cry somewhere else.\n"
	.string "Our boss is on his way.\p"
	.string "When he gets here, we'll give you\n"
	.string "a k-rad motorbike show you won't\l"
	.string "soon forget!$"

ThreeIsland_Text_GetOffIslandNow:
	.string "W-what!? Not on your life!\n"
	.string "Get off the island now!$"

ThreeIsland_Text_WhosGonnaMakeMe:
	.string "Who's gonna make me?$"

ThreeIsland_Text_LostelleWentOffTowardsBondBridge:
	.string "It'd be fantastic if someone as\n"
	.string "strong as you lived here.\p"
	.string "I hope you'll at least stay here\n"
	.string "a while.\p"
	.string "…I beg your pardon?\n"
	.string "You're looking for LOSTELLE?\p"
	.string "LOSTELLE went off towards BOND\n"
	.string "BRIDGE a while ago.$"

ThreeIsland_Text_AreYouBossGoBackToKanto:
	.string "Are you the boss?\n"
	.string "Go back to KANTO right now!$"

ThreeIsland_Text_JustGotHerePal:
	.string "Hah?\p"
	.string "I just got here, pal.\p"
	.string "What's with the hostile attitude?\n"
	.string "It's mighty cold of you!$"

ThreeIsland_Text_FollowersRaisingHavoc:
	.string "Your gang of followers have been\n"
	.string "raising havoc on their bikes.\p"
	.string "Do you have any idea how much\n"
	.string "trouble they've caused us on the\l"
	.string "island?$"

ThreeIsland_Text_OughtToBeThankingUs:
	.string "No, man, I don't get it at all.\p"
	.string "Look at this place.\n"
	.string "What do you do for entertainment?\p"
	.string "You ought to be thanking us for\n"
	.string "livening up this sleepy village.\p"
	.string "But hey, if you insist, you can try\n"
	.string "making us leave.$"

ThreeIsland_Text_YouCowardsToughInPack:
	.string "Grr… You cowards…\n"
	.string "So tough in a pack…$"

ThreeIsland_Text_WannaMakeSomethingOfYourStaring:
	.string "You, what are you staring at?\n"
	.string "Don't you know it's not polite?\p"
	.string "You wanna make something of it\n"
	.string "or what?$"

ThreeIsland_Text_Biker1Intro:
	.string "Heh, I like your guts.\n"
	.string "You'll be losing money to me, but…$"

ThreeIsland_Text_Biker1Defeat:
	.string "Wha…\n"
	.string "What is this kid?!$"

ThreeIsland_Text_Biker1PostBattle:
	.string "Aww, man…\n"
	.string "Don't you dare laugh!$"

ThreeIsland_Text_Biker2Intro:
	.string "Aren't you from KANTO?\n"
	.string "You should be on our side!$"

ThreeIsland_Text_Biker2Defeat:
	.string "Stop fooling around!$"

ThreeIsland_Text_Biker2PostBattle:
	.string "What's the matter with you,\n"
	.string "getting all hot like that?\p"
	.string "Totally uncool, man!$"

ThreeIsland_Text_Biker3Intro:
	.string "We invited the boss out here,\n"
	.string "but you had to mess it up!\p"
	.string "You embarrassed us, man!$"

ThreeIsland_Text_Biker3Defeat:
	.string "… … …   … … …$"

ThreeIsland_Text_Biker3PostBattle:
	.string "Boss, I'm telling you, you've gotta\n"
	.string "do something about this kid!$"

ThreeIsland_Text_PaxtonIntro:
	.string "I've been watching you, and I'd say\n"
	.string "you've done enough.\p"
	.string "What are you, their friend or\n"
	.string "something?\p"
	.string "Then I guess you'll be battling me\n"
	.string "in their place.$"

ThreeIsland_Text_PaxtonDefeat:
	.string "All right, enough!\n"
	.string "We'll leave like you wanted!\p"
	.string "We'll be happy to see the last of\n"
	.string "this boring island!$"

ThreeIsland_Text_PaxtonPostBattle:
	.string "Humph! Yeah, go right on hanging\n"
	.string "around with these hayseeds!$"

ThreeIsland_Text_ThatsSmart:
	.string "That's smart.\n"
	.string "Keep your nose out of this.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_OnTransition
@ FireRed trigger not placed: (7, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (8, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (9, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (10, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (7, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerLeft
@ FireRed trigger not placed: (8, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerMidLeft
@ FireRed trigger not placed: (9, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerMid
@ FireRed trigger not placed: (11, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (10, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerMidRight
@ FireRed trigger not placed: (11, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerRight

ThreeIsland_EventScript_ItemZinc::
	finditem ITEM_ZINC
	end

ThreeIsland_EventScript_Woman::
	msgbox ThreeIsland_Text_WouldntWantToSeeBikersHereAgain, MSGBOX_NPC
	end

ThreeIsland_EventScript_LittleBoy::
	msgbox ThreeIsland_Text_WhenDodouEvolvesGoingToPlayGame, MSGBOX_NPC
	end

ThreeIsland_EventScript_Doduo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
	msgbox ThreeIsland_Text_Doduo
	waitmoncry
	release
	end

ThreeIsland_EventScript_Biker6::
	msgbox ThreeIsland_Text_IslandBelongsToUs, MSGBOX_NPC
	end

ThreeIsland_EventScript_IslandSign::
	msgbox ThreeIsland_Text_IslandSign, MSGBOX_SIGN
	end

ThreeIsland_Text_WouldntWantToSeeBikersHereAgain:
	.string "THREE ISLAND is actually the most\n"
	.string "populous of the islands here.\p"
	.string "Still, it could be less sleepy.\p"
	.string "But I wouldn't want to see goons\n"
	.string "like those BIKERS here again.$"

ThreeIsland_Text_WhenDodouEvolvesGoingToPlayGame:
	.string "I'm going to train my DODUO in the\n"
	.string "BERRY FOREST.\p"
	.string "When it evolves, I'm going to play\n"
	.string "a game on TWO ISLAND.$"

ThreeIsland_Text_Doduo:
	.string "DODUO: Gigiih!$"

ThreeIsland_Text_IslandBelongsToUs:
	.string "Hyahoo!\p"
	.string "From this day on, this island\n"
	.string "belongs to us!$"

ThreeIsland_Text_IslandSign:
	.string "THREE ISLAND\n"
	.string "Kin Island of Family Bonding$"
@ END ditto:import_frlg_events
