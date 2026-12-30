@ Project Ditto: Prof. Oak's aide, hand-scripted from FireRed (kanto_scripting.md, area 5).
@ He asks for 50 caught POKéMON. FireRed counts the regional dex; this game has one dex, so the
@ count is the National Dex. His reward is not FireRed's EXP. SHARE but an EGG (Sasha, 2026-12-30): a DITTO
@ whose young have good IVs (src/daycare.c). Shown the hatched DITTO, he explains exactly how it works.
Route15_WestEntrance_2F_EventScript_Aide::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_GOT_AIDE_DITTO_EGG, Route15_WestEntrance_2F_EventScript_AfterEgg
	buffernumberstring STR_VAR_1, 50
	msgbox Route15_WestEntrance_2F_Text_GiveEggIfCaughtEnough, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route15_WestEntrance_2F_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 1
	special ScriptGetPokedexInfo
	buffernumberstring STR_VAR_3, VAR_0x8006
	buffernumberstring STR_VAR_1, 50
	goto_if_lt VAR_0x8006, 50, Route15_WestEntrance_2F_EventScript_HaventCaughtEnough
	msgbox Route15_WestEntrance_2F_Text_GreatHereYouGo
	specialvar VAR_RESULT, DittoHasRoomForEgg
	goto_if_eq VAR_RESULT, FALSE, Route15_WestEntrance_2F_EventScript_NoRoomForEgg
	special GiveAideDittoEgg
	setflag FLAG_DITTO_GOT_AIDE_DITTO_EGG
	message Route15_WestEntrance_2F_Text_ReceivedEgg
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	waitbuttonpress
	call DittoIncubator_EventScript_TellWhereSent
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox Route15_WestEntrance_2F_Text_AboutEgg
	release
	end

Route15_WestEntrance_2F_EventScript_AfterEgg::
	specialvar VAR_RESULT, IsAideDittoInParty
	goto_if_eq VAR_RESULT, TRUE, Route15_WestEntrance_2F_EventScript_ExplainDitto
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox Route15_WestEntrance_2F_Text_BringItToMe
	release
	end

Route15_WestEntrance_2F_EventScript_ExplainDitto::
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox Route15_WestEntrance_2F_Text_SoItWasDitto
	msgbox Route15_WestEntrance_2F_Text_HowItWorks
	msgbox Route15_WestEntrance_2F_Text_KeepBreeding
	msgbox Route15_WestEntrance_2F_Text_WhereToBreed
	release
	end

Route15_WestEntrance_2F_EventScript_HaventCaughtEnough::
	msgbox Route15_WestEntrance_2F_Text_HaventCaughtEnoughMons
	release
	end

Route15_WestEntrance_2F_EventScript_NoRoomForEgg::
	msgbox Route15_WestEntrance_2F_Text_NoRoomForEgg
	release
	end

Route15_WestEntrance_2F_EventScript_DeclineCheckMons::
	msgbox Route15_WestEntrance_2F_Text_GetEnoughMonsComeBack
	release
	end

Route15_WestEntrance_2F_Text_HaventCaughtEnoughMons:
	.string "Let's see…\n"
	.string "Uh-oh! You have caught only\l"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Come back when you have {STR_VAR_1}.$"

Route15_WestEntrance_2F_Text_NoRoomForEgg:
	.string "Oh! I see you don't have any\n"
	.string "room for it.$"

Route15_WestEntrance_2F_Text_GetEnoughMonsComeBack:
	.string "…Oh. I see.\p"
	.string "When you get {STR_VAR_1} kinds of POKéMON,\n"
	.string "come back and see me.$"

Route15_WestEntrance_2F_Text_GiveEggIfCaughtEnough:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.\p"
	.string "If your POKéDEX has complete data\n"
	.string "on {STR_VAR_1} species, I'm supposed to\l"
	.string "give you a reward.\p"
	.string "PROF. OAK entrusted me with\n"
	.string "something very rare for you.\p"
	.string "So, {PLAYER}, let me ask you.\p"
	.string "Have you gathered data on at least\n"
	.string "{STR_VAR_1} kinds of POKéMON?$"

Route15_WestEntrance_2F_Text_GreatHereYouGo:
	.string "Great! You have caught or owned\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Congratulations!\n"
	.string "Here you go!$"

Route15_WestEntrance_2F_Text_ReceivedEgg:
	.string "{PLAYER} received an EGG!$"

Route15_WestEntrance_2F_Text_AboutEgg:
	.string "PROF. OAK has kept this EGG safe\n"
	.string "for years.\p"
	.string "There isn't another like it.\p"
	.string "What's inside won't be much of\n"
	.string "a fighter.\p"
	.string "Its gift is for raising a family!\p"
	.string "When it hatches, leave it at\n"
	.string "a DAY-CARE with a POKéMON you're\l"
	.string "fond of.\p"
	.string "Their young will be stronger than\n"
	.string "any you'd find in the wild.\p"
	.string "And their young, stronger still!$"

Route15_WestEntrance_2F_Text_BringItToMe:
	.string "Has your EGG hatched yet?\p"
	.string "Bring me what was inside!\n"
	.string "I'd love to have a look at it.\p"
	.string "Then I can tell you exactly how\n"
	.string "its gift works.$"

Route15_WestEntrance_2F_Text_SoItWasDitto:
	.string "So it was a DITTO!\n"
	.string "May I have a look?\p"
	.string "… … …\p"
	.string "Incredible! It's just as PROF. OAK\n"
	.string "said! Let me explain.$"

Route15_WestEntrance_2F_Text_HowItWorks:
	.string "Every POKéMON is born with an IV\n"
	.string "for each of its six stats.\p"
	.string "An IV can be anything from 0 to 31.\n"
	.string "The higher, the stronger.\p"
	.string "All six of this DITTO's are\n"
	.string "24 or better!\p"
	.string "And it passes its gift on.\p"
	.string "Three IVs of each of its young will\n"
	.string "be 27 or better.\p"
	.string "The other three will never be\n"
	.string "under 16.$"

Route15_WestEntrance_2F_Text_KeepBreeding:
	.string "The young can also inherit some of\n"
	.string "their parents' own IVs.\p"
	.string "So pick the best one, and leave it\n"
	.string "with this DITTO again.\p"
	.string "Keep at it, and you'll get closer\n"
	.string "and closer to perfect!$"

Route15_WestEntrance_2F_Text_WhereToBreed:
	.string "KANTO's DAY-CARE takes only one\n"
	.string "POKéMON at a time.\p"
	.string "The one on HOENN's ROUTE 117 will\n"
	.string "look after two.\p"
	.string "Oh, and don't mix it up with\n"
	.string "a wild DITTO!\p"
	.string "Only this one has the gift.$"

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
