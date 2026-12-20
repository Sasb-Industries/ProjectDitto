@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4).
@ The coin clerk sells COINS for money (FireRed's prices), so the prize room next door has
@ a coin source. The gamblers' gifts and the clerk check for a COIN CASE in the bag, not
@ FireRed's flag, because a player may bring Emerald's from Mauville. The slot machines
@ and the photo printer stay stubs. The Rocket behind the poster battles; the poster's
@ switch opens the stairs to the hideout (FLAG_KANTO_OPENED_ROCKET_HIDEOUT). Metatile ids
@ are FireRed's (the Kanto tilesets keep them).
CeladonCity_GameCorner_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CeladonCity_GameCorner_OnLoad
	.byte 0

CeladonCity_GameCorner_OnLoad::
	call_if_unset FLAG_KANTO_OPENED_ROCKET_HIDEOUT, CeladonCity_GameCorner_EventScript_HideRocketHideout
	end

CeladonCity_GameCorner_EventScript_HideRocketHideout::
	setmetatile 15, 2, 0x292, 0  @ FireRed METATILE_GameCorner_Floor_ShadeFull
	setmetatile 16, 2, 0x292, 0  @ FireRed METATILE_GameCorner_Floor_ShadeFull
	setmetatile 17, 2, 0x292, 0  @ FireRed METATILE_GameCorner_Floor_ShadeFull
	setmetatile 16, 3, 0x2CF, 1  @ FireRed METATILE_GameCorner_PurpleWall_Floor
	setmetatile 17, 3, 0x2CF, 1  @ FireRed METATILE_GameCorner_PurpleWall_Floor
	return

CeladonCity_GameCorner_EventScript_CoinsClerk::
	lock
	faceplayer
	showmoneybox 0, 0
	showcoinsbox 0, 5
	message CeladonCity_GameCorner_Text_WelcomeBuySomeCoins
	waitmessage
	multichoice 13, 0, MULTI_KANTO_GAME_CORNER_COINS, FALSE
	copyvar VAR_0x8009, VAR_RESULT
	switch VAR_RESULT
	case 0, CeladonCity_GameCorner_EventScript_BuyCoins
	case 1, CeladonCity_GameCorner_EventScript_BuyCoins
	case 2, CeladonCity_GameCorner_EventScript_ClerkDeclineBuy
	case 127, CeladonCity_GameCorner_EventScript_ClerkDeclineBuy
	end

CeladonCity_GameCorner_EventScript_BuyCoins::
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_EventScript_ClerkNoCoinCase
	goto_if_eq VAR_0x8009, 0, CeladonCity_GameCorner_EventScript_Buy50Coins
	goto_if_eq VAR_0x8009, 1, CeladonCity_GameCorner_EventScript_Buy500Coins
	end

CeladonCity_GameCorner_EventScript_Buy500Coins::
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, (MAX_COINS + 1) - 500, CeladonCity_GameCorner_EventScript_ClerkNoRoomForCoins
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_EventScript_ClerkNotEnoughMoney
	addcoins 500
	removemoney 10000
	goto CeladonCity_GameCorner_EventScript_BoughtCoins
	end

CeladonCity_GameCorner_EventScript_Buy50Coins::
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, (MAX_COINS + 1) - 50, CeladonCity_GameCorner_EventScript_ClerkNoRoomForCoins
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_EventScript_ClerkNotEnoughMoney
	addcoins 50
	removemoney 1000
	goto CeladonCity_GameCorner_EventScript_BoughtCoins
	end

CeladonCity_GameCorner_EventScript_BoughtCoins::
	updatemoneybox
	updatecoinsbox 0, 5
	playse SE_SHOP
	msgbox CeladonCity_GameCorner_Text_HereAreYourCoins, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_ClerkEnd
	end

CeladonCity_GameCorner_EventScript_ClerkEnd::
	hidemoneybox
	hidecoinsbox 0, 5
	release
	end

CeladonCity_GameCorner_EventScript_ClerkDeclineBuy::
	msgbox CeladonCity_GameCorner_Text_ComePlaySometime, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_ClerkEnd
	end

CeladonCity_GameCorner_EventScript_ClerkNoCoinCase::
	msgbox CeladonCity_GameCorner_Text_SorryDontHaveCoinCase, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_ClerkEnd
	end

CeladonCity_GameCorner_EventScript_ClerkNoRoomForCoins::
	msgbox CeladonCity_GameCorner_Text_CoinCaseIsFull, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_ClerkEnd
	end

CeladonCity_GameCorner_EventScript_ClerkNotEnoughMoney::
	msgbox CeladonCity_GameCorner_Text_CantAffordCoins, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_ClerkEnd
	end

CeladonCity_GameCorner_EventScript_BaldingMan::
	lock
	faceplayer
	msgbox CeladonCity_GameCorner_Text_RumoredTeamRocketRunsThisPlace, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_FaceSlotMachine::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeladonCity_GameCorner_EventScript_Woman1::
	lock
	faceplayer
	msgbox CeladonCity_GameCorner_Text_ThinkMachinesHaveDifferentOdds, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_Fisher::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_10_COINS_FROM_GAMBLER, CeladonCity_GameCorner_EventScript_FisherAlreadyGotCoins
	msgbox CeladonCity_GameCorner_Text_DoYouWantToPlay, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_EventScript_GamblerNoCoinCase
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, (MAX_COINS + 1) - 10, CeladonCity_GameCorner_EventScript_FisherNoRoomForCoins
	addcoins 10
	msgbox CeladonCity_GameCorner_Text_Received10CoinsFromMan, MSGBOX_DEFAULT
	playse SE_SHOP
	waitse
	setflag FLAG_KANTO_GOT_10_COINS_FROM_GAMBLER
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_FisherNoRoomForCoins::
	msgbox CeladonCity_GameCorner_Text_DontNeedMyCoins, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_GamblerNoCoinCase::
	msgbox CeladonCity_GameCorner_Text_DontHaveCoinCase, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_FisherAlreadyGotCoins::
	msgbox CeladonCity_GameCorner_Text_WinsComeAndGo, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_4_GET, CeladonCity_GameCorner_EventScript_GymGuyPostVictory
	msgbox CeladonCity_GameCorner_Text_GymGuyAdvice, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_GymGuyPostVictory::
	msgbox CeladonCity_GameCorner_Text_RareMonsForCoins, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_Woman2::
	lock
	faceplayer
	msgbox CeladonCity_GameCorner_Text_WinOrLoseItsOnlyLuck, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_OldMan::
	lock
	faceplayer
	msgbox CeladonCity_GameCorner_Text_SoEasyToGetHooked, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_Scientist::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_20_COINS_FROM_GAMBLER, CeladonCity_GameCorner_EventScript_ScientistAlreadyGotCoins
	msgbox CeladonCity_GameCorner_Text_WantSomeCoins, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_EventScript_GamblerNoCoinCase
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, (MAX_COINS + 1) - 20, CeladonCity_GameCorner_EventScript_ScientistNoRoomForCoins
	addcoins 20
	msgbox CeladonCity_GameCorner_Text_Received20CoinsFromNiceGuy, MSGBOX_DEFAULT
	playse SE_SHOP
	waitse
	setflag FLAG_KANTO_GOT_20_COINS_FROM_GAMBLER
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_ScientistNoRoomForCoins::
	msgbox CeladonCity_GameCorner_Text_YouHaveLotsOfCoins, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_ScientistAlreadyGotCoins::
	msgbox CeladonCity_GameCorner_Text_NeedMoreCoinsForMonIWant, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_Gentleman::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_20_COINS_FROM_GAMBLER_2, CeladonCity_GameCorner_EventScript_GentlemanAlreadyGotCoins
	msgbox CeladonCity_GameCorner_Text_HereAreSomeCoinsShoo, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_EventScript_GamblerNoCoinCase
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, (MAX_COINS + 1) - 20, CeladonCity_GameCorner_EventScript_GentlemanNoRoomForCoins
	addcoins 20
	msgbox CeladonCity_GameCorner_Text_Received20CoinsFromMan, MSGBOX_DEFAULT
	playse SE_SHOP
	waitse
	setflag FLAG_KANTO_GOT_20_COINS_FROM_GAMBLER_2
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_GentlemanNoRoomForCoins::
	msgbox CeladonCity_GameCorner_Text_YouveGotPlentyCoins, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_GentlemanAlreadyGotCoins::
	msgbox CeladonCity_GameCorner_Text_WatchReelsClosely, MSGBOX_DEFAULT
	goto CeladonCity_GameCorner_EventScript_FaceSlotMachine
	end

CeladonCity_GameCorner_EventScript_Poster::
	lockall
	msgbox CeladonCity_GameCorner_Text_SwitchBehindPosterPushIt, MSGBOX_DEFAULT
	call_if_unset FLAG_KANTO_OPENED_ROCKET_HIDEOUT, CeladonCity_GameCorner_EventScript_OpenRocketHideout
	releaseall
	end

CeladonCity_GameCorner_EventScript_OpenRocketHideout::
	playse SE_UNLOCK
	setmetatile 15, 2, 0x29D, 0  @ FireRed METATILE_GameCorner_Floor_StairsTop
	setmetatile 16, 2, 0x29E, 1  @ FireRed METATILE_GameCorner_StairsTop
	setmetatile 17, 2, 0x29F, 1  @ FireRed METATILE_GameCorner_StairsBottom
	setmetatile 16, 3, 0x2A6, 1  @ FireRed METATILE_GameCorner_PurpleWall_StairsTop
	setmetatile 17, 3, 0x2A7, 1  @ FireRed METATILE_GameCorner_PurpleWall_stairsBottom
	special DrawWholeMapView
	setflag FLAG_KANTO_OPENED_ROCKET_HIDEOUT
	return

CeladonCity_GameCorner_EventScript_RocketGrunt::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_7, CeladonCity_GameCorner_Text_GruntIntro, CeladonCity_GameCorner_Text_GruntDefeat, CeladonCity_GameCorner_EventScript_DefeatedGrunt
	msgbox CeladonCity_GameCorner_Text_GruntPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_GameCorner_EventScript_DefeatedGrunt::
	msgbox CeladonCity_GameCorner_Text_GruntPostBattle, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_WEST, CeladonCity_GameCorner_EventScript_GruntExitWest
	call_if_ne VAR_FACING, DIR_WEST, CeladonCity_GameCorner_EventScript_GruntExit
	removeobject LOCALID_GAME_CORNER_GRUNT
	release
	end

CeladonCity_GameCorner_EventScript_GruntExitWest::
	applymovement LOCALID_GAME_CORNER_GRUNT, CeladonCity_GameCorner_Movement_GruntExitWest
	waitmovement 0
	return

CeladonCity_GameCorner_EventScript_GruntExit::
	applymovement LOCALID_GAME_CORNER_GRUNT, CeladonCity_GameCorner_Movement_GruntExit
	waitmovement 0
	return

CeladonCity_GameCorner_Movement_GruntExitWest:
	walk_down
	walk_right
	walk_right
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

CeladonCity_GameCorner_Movement_GruntExit:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

CeladonCity_GameCorner_Text_CantAffordCoins:
	.string "You can't afford the COINS.$"

CeladonCity_GameCorner_Text_CoinCaseIsFull:
	.string "Whoops!\n"
	.string "Your COIN CASE is full.$"

CeladonCity_GameCorner_Text_ComePlaySometime:
	.string "No?\n"
	.string "Please come play sometime!$"

CeladonCity_GameCorner_Text_DoYouWantToPlay:
	.string "Kid, do you want to play?$"

CeladonCity_GameCorner_Text_DontHaveCoinCase:
	.string "Oops!\n"
	.string "Don't have the COIN CASE!$"

CeladonCity_GameCorner_Text_DontNeedMyCoins:
	.string "You don't need my COINS!$"

CeladonCity_GameCorner_Text_GruntDefeat:
	.string "Dang!$"

CeladonCity_GameCorner_Text_GruntIntro:
	.string "I'm guarding this poster!\n"
	.string "Go away, or else!$"

CeladonCity_GameCorner_Text_GruntPostBattle:
	.string "The TEAM ROCKET HIDEOUT might\n"
	.string "be discovered!\p"
	.string "I better tell BOSS!$"

CeladonCity_GameCorner_Text_GymGuyAdvice:
	.string "Hey!\p"
	.string "You have better things to do,\n"
	.string "champ in the making!\p"
	.string "CELADON GYM's LEADER is ERIKA.\p"
	.string "She is a user of GRASS-type\n"
	.string "POKéMON, and at one with nature.\p"
	.string "She might appear docile because of\n"
	.string "her flower arranging…\p"
	.string "But she's not one to be taken\n"
	.string "lightly!$"

CeladonCity_GameCorner_Text_HereAreSomeCoinsShoo:
	.string "Hey, what? You're throwing me off!\n"
	.string "Here are some COINS, so shoo!$"

CeladonCity_GameCorner_Text_HereAreYourCoins:
	.string "Thank you.\n"
	.string "Here are your COINS!$"

CeladonCity_GameCorner_Text_NeedMoreCoinsForMonIWant:
	.string "Darn! I need more COINS for the\n"
	.string "POKéMON I want!$"

CeladonCity_GameCorner_Text_RareMonsForCoins:
	.string "They offer rare POKéMON that can\n"
	.string "be exchanged for your COINS.\p"
	.string "But, I just can't seem to win!$"

CeladonCity_GameCorner_Text_Received10CoinsFromMan:
	.string "{PLAYER} received 10 COINS\n"
	.string "from the man.$"

CeladonCity_GameCorner_Text_Received20CoinsFromMan:
	.string "{PLAYER} received 20 COINS\n"
	.string "from the man.$"

CeladonCity_GameCorner_Text_Received20CoinsFromNiceGuy:
	.string "{PLAYER} received 20 COINS\n"
	.string "from the nice guy.$"

CeladonCity_GameCorner_Text_RumoredTeamRocketRunsThisPlace:
	.string "Keep this quiet.\p"
	.string "It's rumored that this place is run\n"
	.string "by TEAM ROCKET.$"

CeladonCity_GameCorner_Text_SoEasyToGetHooked:
	.string "Games are scary!\n"
	.string "It's so easy to get hooked!$"

CeladonCity_GameCorner_Text_SorryDontHaveCoinCase:
	.string "Oh, I'm sorry.\n"
	.string "You don't have a COIN CASE.$"

CeladonCity_GameCorner_Text_SwitchBehindPosterPushIt:
	.string "Hey!\p"
	.string "A switch behind the poster!?\n"
	.string "Let's push it!$"

CeladonCity_GameCorner_Text_ThinkMachinesHaveDifferentOdds:
	.string "I think these machines have\n"
	.string "different odds.$"

CeladonCity_GameCorner_Text_WantSomeCoins:
	.string "What's up?\n"
	.string "Want some COINS?$"

CeladonCity_GameCorner_Text_WatchReelsClosely:
	.string "The trick is to watch the reels\n"
	.string "closely.$"

CeladonCity_GameCorner_Text_WelcomeBuySomeCoins:
	.string "Welcome to ROCKET GAME CORNER!\p"
	.string "Do you need some game COINS?\n"
	.string "Would you like to buy some?$"

CeladonCity_GameCorner_Text_WinOrLoseItsOnlyLuck:
	.string "These slot games…\n"
	.string "Win or lose, it's only by luck.$"

CeladonCity_GameCorner_Text_WinsComeAndGo:
	.string "Wins seem to come and go.\n"
	.string "Nothing's a sure thing.$"

CeladonCity_GameCorner_Text_YouHaveLotsOfCoins:
	.string "You have lots of COINS!$"

CeladonCity_GameCorner_Text_YouveGotPlentyCoins:
	.string "You've got plenty of your own\n"
	.string "COINS!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_GameCorner, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD CeladonCity_GameCorner_OnLoad

CeladonCity_GameCorner_EventScript_InfoClerk::
	msgbox CeladonCity_GameCorner_Text_CanExchangeCoinsNextDoor, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine0)
CeladonCity_GameCorner_EventScript_SlotMachine0::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine1)
CeladonCity_GameCorner_EventScript_SlotMachine1::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine2)
CeladonCity_GameCorner_EventScript_SlotMachine2::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine3)
CeladonCity_GameCorner_EventScript_SlotMachine3::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

CeladonCity_GameCorner_EventScript_UnusableSlotMachine1::
	msgbox CeladonCity_GameCorner_Text_OutOfOrder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine5)
CeladonCity_GameCorner_EventScript_SlotMachine5::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine6)
CeladonCity_GameCorner_EventScript_SlotMachine6::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine7)
CeladonCity_GameCorner_EventScript_SlotMachine7::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine8)
CeladonCity_GameCorner_EventScript_SlotMachine8::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine9)
CeladonCity_GameCorner_EventScript_SlotMachine9::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine10)
CeladonCity_GameCorner_EventScript_SlotMachine10::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine11)
CeladonCity_GameCorner_EventScript_SlotMachine11::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine12)
CeladonCity_GameCorner_EventScript_SlotMachine12::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine13)
CeladonCity_GameCorner_EventScript_SlotMachine13::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine14)
CeladonCity_GameCorner_EventScript_SlotMachine14::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

CeladonCity_GameCorner_EventScript_UnusableSlotMachine2::
	msgbox CeladonCity_GameCorner_Text_OutToLunch, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine16)
CeladonCity_GameCorner_EventScript_SlotMachine16::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine17)
CeladonCity_GameCorner_EventScript_SlotMachine17::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

CeladonCity_GameCorner_EventScript_UnusableSlotMachine3::
	msgbox CeladonCity_GameCorner_Text_SomeonesKeys, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine19)
CeladonCity_GameCorner_EventScript_SlotMachine19::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine20)
CeladonCity_GameCorner_EventScript_SlotMachine20::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Game Corner slots: specialvar GetRandomSlotMachineId; FireRed CeladonCity_GameCorner_EventScript_SlotMachine21)
CeladonCity_GameCorner_EventScript_SlotMachine21::
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (FireRed special: special UpdateTrainerCardPhotoIcons; FireRed CeladonCity_GameCorner_EventScript_PhotoPrinter)
CeladonCity_GameCorner_EventScript_PhotoPrinter::
	msgbox CeladonCity_GameCorner_Text_TryPokemonPrinter_Placeholder, MSGBOX_SIGN
	end

CeladonCity_GameCorner_Text_CanExchangeCoinsNextDoor:
	.string "Welcome!\p"
	.string "You can exchange your COINS for\n"
	.string "fabulous prizes next door.$"

CeladonCity_GameCorner_Text_SlotMachineWantToPlay_Placeholder:
	.string "A slot machine!\n"
	.string "Want to play?$"

CeladonCity_GameCorner_Text_OutOfOrder:
	.string "OUT OF ORDER\n"
	.string "This is broken.$"

CeladonCity_GameCorner_Text_OutToLunch:
	.string "OUT TO LUNCH\n"
	.string "This is reserved.$"

CeladonCity_GameCorner_Text_SomeonesKeys:
	.string "Someone's keys!\n"
	.string "They'll be back.$"

CeladonCity_GameCorner_Text_TryPokemonPrinter_Placeholder:
	.string "It's a POKéMON PRINTER!$"
@ END ditto:import_frlg_events
