@ Project Ditto: Prof. Oak's aide, hand-scripted from FireRed (kanto_scripting.md, area 5).
@ He asks for 50 caught POKéMON. FireRed counts the regional dex; this game has one dex, so the
@ count is the National Dex.
Route15_WestEntrance_2F_EventScript_Aide::
	lock
	faceplayer
	call Route15_WestEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_KANTO_GOT_EXP_SHARE_FROM_OAKS_AIDE, Route15_WestEntrance_2F_EventScript_AlreadyGotItem
	msgbox Route15_WestEntrance_2F_Text_GiveItemIfCaughtEnough, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route15_WestEntrance_2F_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 1
	special ScriptGetPokedexInfo
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route15_WestEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, 50, Route15_WestEntrance_2F_EventScript_HaventCaughtEnough
	msgbox Route15_WestEntrance_2F_Text_GreatHereYouGo
	checkitemspace ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Route15_WestEntrance_2F_EventScript_NoRoomForItem
	giveitem ITEM_EXP_SHARE
	setflag FLAG_KANTO_GOT_EXP_SHARE_FROM_OAKS_AIDE
	msgbox Route15_WestEntrance_2F_Text_ExplainExpShare
	release
	end

Route15_WestEntrance_2F_EventScript_AlreadyGotItem::
	msgbox Route15_WestEntrance_2F_Text_ExplainExpShare
	release
	end

Route15_WestEntrance_2F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, 50
	bufferitemname STR_VAR_2, ITEM_EXP_SHARE
	return

Route15_WestEntrance_2F_EventScript_HaventCaughtEnough::
	msgbox Route15_WestEntrance_2F_Text_HaventCaughtEnoughMonsForItem
	release
	end

Route15_WestEntrance_2F_EventScript_NoRoomForItem::
	msgbox Route15_WestEntrance_2F_Text_DontHaveAnyRoomForItem
	release
	end

Route15_WestEntrance_2F_EventScript_DeclineCheckMons::
	msgbox Route15_WestEntrance_2F_Text_GetEnoughMonsComeBackForItem
	release
	end

Route15_WestEntrance_2F_Text_HaventCaughtEnoughMonsForItem:
	.string "Let's see…\n"
	.string "Uh-oh! You have caught only\l"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "You need {STR_VAR_1} kinds\n"
	.string "if you want the {STR_VAR_2}.$"

Route15_WestEntrance_2F_Text_DontHaveAnyRoomForItem:
	.string "Oh! I see you don't have any\n"
	.string "room for the {STR_VAR_2}.$"

Route15_WestEntrance_2F_Text_GetEnoughMonsComeBackForItem:
	.string "…Oh. I see.\p"
	.string "When you get {STR_VAR_1} kinds of POKéMON,\n"
	.string "come back for the {STR_VAR_2}.$"

Route15_WestEntrance_2F_Text_GiveItemIfCaughtEnough:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.\p"
	.string "If your POKéDEX has complete data\n"
	.string "on {STR_VAR_1} species, I'm supposed to\l"
	.string "give you a reward.\p"
	.string "PROF. OAK entrusted me with the\n"
	.string "{STR_VAR_2} for you.\p"
	.string "So, {PLAYER}, let me ask you.\p"
	.string "Have you gathered data on at least\n"
	.string "{STR_VAR_1} kinds of POKéMON?$"

Route15_WestEntrance_2F_Text_GreatHereYouGo:
	.string "Great! You have caught or owned\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Congratulations!\n"
	.string "Here you go!$"

Route15_WestEntrance_2F_Text_ExplainExpShare:
	.string "EXP. SHARE is an item to be held\n"
	.string "by a POKéMON.\p"
	.string "The POKéMON will receive a share\n"
	.string "of the EXP. Points without having\l"
	.string "to battle.$"

@ FireRed shows ARTICUNO's picture through the left binoculars and marks it seen; the engine has no
@ SetSeenMon special, so here it is only shown.
Route15_WestEntrance_2F_EventScript_LeftBinoculars::
	lockall
	msgbox Route15_WestEntrance_2F_Text_LargeShiningBird
	showmonpic SPECIES_ARTICUNO, 10, 3
	delay 20
	waitbuttonpress
	hidemonpic
	releaseall
	end

Route15_WestEntrance_2F_Text_LargeShiningBird:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "A large, shining bird is flying\n"
	.string "toward the sea.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route15_WestEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route15_WestEntrance_2F_MapScripts::
	.byte 0

Route15_WestEntrance_2F_EventScript_RightBinoculars::
	msgbox Route15_WestEntrance_2F_Text_SmallIslandOnHorizon, MSGBOX_SIGN
	end

Route15_WestEntrance_2F_Text_SmallIslandOnHorizon:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "It looks like a small island on\n"
	.string "the horizon!$"
@ END ditto:import_frlg_events
