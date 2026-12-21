@ Project Ditto: Prof. Oak's aide, hand-scripted from FireRed (kanto_scripting.md, area 5).
@ He asks for 40 caught POKéMON. FireRed counts the regional dex; this game has one dex, so the
@ count is the National Dex.
Route16_NorthEntrance_2F_EventScript_Aide::
	lock
	faceplayer
	call Route16_NorthEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_KANTO_GOT_AMULET_COIN_FROM_OAKS_AIDE, Route16_NorthEntrance_2F_EventScript_AlreadyGotItem
	msgbox Route16_NorthEntrance_2F_Text_GiveAmuletCoinIfCaught40, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route16_NorthEntrance_2F_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 1
	special ScriptGetPokedexInfo
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route16_NorthEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, 40, Route16_NorthEntrance_2F_EventScript_HaventCaughtEnough
	msgbox Route16_NorthEntrance_2F_Text_GreatHereYouGo
	checkitemspace ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, Route16_NorthEntrance_2F_EventScript_NoRoomForItem
	giveitem ITEM_AMULET_COIN
	setflag FLAG_KANTO_GOT_AMULET_COIN_FROM_OAKS_AIDE
	msgbox Route16_NorthEntrance_2F_Text_ExplainAmuletCoin
	release
	end

Route16_NorthEntrance_2F_EventScript_AlreadyGotItem::
	msgbox Route16_NorthEntrance_2F_Text_ExplainAmuletCoin
	release
	end

Route16_NorthEntrance_2F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, 40
	bufferitemname STR_VAR_2, ITEM_AMULET_COIN
	return

Route16_NorthEntrance_2F_EventScript_HaventCaughtEnough::
	msgbox Route16_NorthEntrance_2F_Text_HaventCaughtEnoughMonsForItem
	release
	end

Route16_NorthEntrance_2F_EventScript_NoRoomForItem::
	msgbox Route16_NorthEntrance_2F_Text_DontHaveAnyRoomForItem
	release
	end

Route16_NorthEntrance_2F_EventScript_DeclineCheckMons::
	msgbox Route16_NorthEntrance_2F_Text_GetEnoughMonsComeBackForItem
	release
	end

Route16_NorthEntrance_2F_Text_HaventCaughtEnoughMonsForItem:
	.string "Let's see…\n"
	.string "Uh-oh! You have caught only\l"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "You need {STR_VAR_1} kinds\n"
	.string "if you want the {STR_VAR_2}.$"

Route16_NorthEntrance_2F_Text_DontHaveAnyRoomForItem:
	.string "Oh! I see you don't have any\n"
	.string "room for the {STR_VAR_2}.$"

Route16_NorthEntrance_2F_Text_GetEnoughMonsComeBackForItem:
	.string "…Oh. I see.\p"
	.string "When you get {STR_VAR_1} kinds of POKéMON,\n"
	.string "come back for the {STR_VAR_2}.$"

Route16_NorthEntrance_2F_Text_GiveAmuletCoinIfCaught40:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.\p"
	.string "If your POKéDEX has complete data\n"
	.string "on 40 species, I'm supposed to\l"
	.string "give you a reward.\p"
	.string "PROF. OAK entrusted me with an\n"
	.string "AMULET COIN for you.\p"
	.string "So, {PLAYER}, let me ask you.\p"
	.string "Have you gathered data on at least\n"
	.string "40 kinds of POKéMON?$"

Route16_NorthEntrance_2F_Text_GreatHereYouGo:
	.string "Great! You have caught or owned\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Congratulations!\n"
	.string "Here you go!$"

Route16_NorthEntrance_2F_Text_ExplainAmuletCoin:
	.string "An AMULET COIN is an item to be\n"
	.string "held by a POKéMON.\p"
	.string "If the POKéMON appears in a winning\n"
	.string "battle, you will earn more money.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route16_NorthEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route16_NorthEntrance_2F_MapScripts::
	.byte 0

Route16_NorthEntrance_2F_EventScript_LittleBoy::
	msgbox Route16_NorthEntrance_2F_Text_OnBikeRideWithGirlfriend, MSGBOX_NPC
	end

Route16_NorthEntrance_2F_EventScript_LittleGirl::
	msgbox Route16_NorthEntrance_2F_Text_RidingTogetherOnNewBikes, MSGBOX_NPC
	end

Route16_NorthEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route16_NorthEntrance_2F_Text_ItsCeladonDeptStore, MSGBOX_SIGN
	end

Route16_NorthEntrance_2F_EventScript_RightBinoculars::
	msgbox Route16_NorthEntrance_2F_Text_LongPathOverWater, MSGBOX_SIGN
	end

Route16_NorthEntrance_2F_Text_OnBikeRideWithGirlfriend:
	.string "I'm on a relaxing ride on my new\n"
	.string "bike with my girlfriend.$"

Route16_NorthEntrance_2F_Text_RidingTogetherOnNewBikes:
	.string "We're going riding together on our\n"
	.string "new bikes.$"

Route16_NorthEntrance_2F_Text_ItsCeladonDeptStore:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "It's the CELADON DEPT. STORE!$"

Route16_NorthEntrance_2F_Text_LongPathOverWater:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "There's a long path over water far\n"
	.string "away.$"
@ END ditto:import_frlg_events
