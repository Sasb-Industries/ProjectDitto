@ Hand-written (Project Ditto, Johto area 3). WHITNEY as Crystal: a real battle, then she cries, and
@ only after the player walks off (the trigger at (8,5)) does she give the PLAINBADGE and TM45.
@ Her team is TRAINER_JOHTO_WHITNEY1 (johto_trainer_teams.py). The Rocket takeover is not started
@ by the badge count as in Crystal: areas 6 and 7 set FLAG_JOHTO_STORY_ROCKET_TAKEOVER.
GoldenrodGym_EventScript_Whitney::
	trainerbattle_single TRAINER_JOHTO_WHITNEY1, GoldenrodGym_Text_WhitneyIntro, GoldenrodGym_Text_WhitneyDefeat, GoldenrodGym_EventScript_WhitneyDefeated, NO_MUSIC
	goto_if_eq VAR_JOHTO_WHITNEY_SCENE, 1, GoldenrodGym_EventScript_WhitneyCrying
	goto_if_set FLAG_JOHTO_STORY_GOT_TM45_ATTRACT, GoldenrodGym_EventScript_WhitneyGoodCry
	goto_if_set FLAG_BADGE_JOHTO_3_GET, GoldenrodGym_EventScript_GiveTM45
	msgbox GoldenrodGym_Text_WhitneyWhatDoYouWant, MSGBOX_DEFAULT
	message GoldenrodGym_Text_Whitney_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_3_GET
	waitbuttonpress
	goto GoldenrodGym_EventScript_GiveTM45
	end

GoldenrodGym_EventScript_WhitneyDefeated::
	@ Crystal marks the four gym trainers beaten and leaves Whitney crying until the player walks away.
	settrainerflag TRAINER_JOHTO_BEAUTY_VICTORIA
	settrainerflag TRAINER_JOHTO_BEAUTY_SAMANTHA
	settrainerflag TRAINER_JOHTO_LASS_CARRIE
	settrainerflag TRAINER_JOHTO_LASS_BRIDGET
	setvar VAR_JOHTO_WHITNEY_SCENE, 1
	msgbox GoldenrodGym_Text_WhitneyYouMeanie, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_EventScript_WhitneyCrying::
	msgbox GoldenrodGym_Text_WhitneyYouMeanie, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_EventScript_GiveTM45::
	msgbox GoldenrodGym_Text_WhitneyPlainBadge, MSGBOX_DEFAULT
	checkitemspace ITEM_TM45
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGym_EventScript_NoRoomForTM45
	giveitem ITEM_TM45
	setflag FLAG_JOHTO_STORY_GOT_TM45_ATTRACT
	msgbox GoldenrodGym_Text_WhitneyAttract, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_EventScript_NoRoomForTM45::
	msgbox GoldenrodGym_Text_BetterMakeRoom, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_EventScript_WhitneyGoodCry::
	msgbox GoldenrodGym_Text_WhitneyGoodCry, MSGBOX_DEFAULT
	release
	end

@ Trigger (8,5), live while the scene var is 1: Bridget walks up and says why Whitney is crying.
GoldenrodGym_EventScript_WhitneyCriesScene::
	lockall
	applymovement LOCALID_GOLDENRODGYM_LASS2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_GOLDENRODGYM_LASS2, GoldenrodGym_Movement_BridgetWalksUp
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox GoldenrodGym_Text_BridgetWhitneyCries, MSGBOX_DEFAULT
	applymovement LOCALID_GOLDENRODGYM_LASS2, GoldenrodGym_Movement_BridgetWalksAway
	waitmovement 0
	setvar VAR_JOHTO_WHITNEY_SCENE, 0
	releaseall
	end

GoldenrodGym_Movement_BridgetWalksUp:
	walk_left
	face_up
	step_end

GoldenrodGym_Movement_BridgetWalksAway:
	walk_right
	face_left
	step_end

GoldenrodGym_GuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_3_GET, GoldenrodGym_EventScript_GuideWon
	goto_if_eq VAR_JOHTO_WHITNEY_SCENE, 1, GoldenrodGym_EventScript_GuideWon
	msgbox GoldenrodGym_Text_GuideAdvice, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_EventScript_GuideWon::
	msgbox GoldenrodGym_Text_GuideWon, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_Statue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_3_GET, GoldenrodGym_EventScript_StatueWon
	msgbox GoldenrodGym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

GoldenrodGym_EventScript_StatueWon::
	msgbox GoldenrodGym_Text_StatueWon, MSGBOX_DEFAULT
	releaseall
	end

GoldenrodGym_Text_WhitneyIntro:
	.string "Hi! I'm WHITNEY!\p"
	.string "Everyone was into POKéMON, so I got\n"
	.string "into it too!\p"
	.string "POKéMON are super-cute!\p"
	.string "You want to battle? I'm warning\n"
	.string "you--I'm good!$"

GoldenrodGym_Text_WhitneyDefeat:
	.string "Sob…\p"
	.string "…Waaaaaah! You're mean!\p"
	.string "You shouldn't be so serious!\n"
	.string "You… you child, you!$"

GoldenrodGym_Text_WhitneyYouMeanie:
	.string "Waaaaah!\p"
	.string "Waaaaah!\p"
	.string "…Snivel, hic… …You meanie!$"

GoldenrodGym_Text_WhitneyWhatDoYouWant:
	.string "…Sniff…\p"
	.string "What? What do you want? A BADGE?\p"
	.string "Oh, right. I forgot. Here's the\n"
	.string "PLAINBADGE.$"

GoldenrodGym_Text_Whitney_ReceivedBadge:
	.string "{PLAYER} received the PLAINBADGE.$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodGym_Text_WhitneyPlainBadge:
	.string "The PLAINBADGE shows that you beat\n"
	.string "me.\p"
	.string "Oh, you can have this too!$"

GoldenrodGym_Text_WhitneyAttract:
	.string "It's ATTRACT! It makes full use of a\n"
	.string "POKéMON's charm.\p"
	.string "Isn't it just perfect for a cutie\n"
	.string "like me?$"

GoldenrodGym_Text_WhitneyGoodCry:
	.string "Ah, that was a good cry!\p"
	.string "Come for a visit again! Bye-bye!$"

GoldenrodGym_Text_BetterMakeRoom:
	.string "You better make room for this!$"

GoldenrodGym_Text_BridgetWhitneyCries:
	.string "Oh, no. You made WHITNEY cry.\p"
	.string "It's OK. She'll stop soon. She\n"
	.string "always cries when she loses.$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodGym_Text_GuideAdvice:
	.string "Yo! CHAMP in making!\p"
	.string "With all those BADGES, you don't need me\n"
	.string "to say FIGHTING beats NORMAL.\p"
	.string "Here's news instead: her CLEFABLE is a\n"
	.string "FAIRY type, so don't punch that one!$"

GoldenrodGym_Text_GuideWon:
	.string "You won? Great! I was busy\n"
	.string "admiring the ladies here.$"

GoldenrodGym_Text_Statue:
	.string "GOLDENROD CITY POKéMON GYM$"

GoldenrodGym_Text_StatueWon:
	.string "GOLDENROD CITY POKéMON GYM\p"
	.string "LEADER: WHITNEY\p"
	.string "WINNING TRAINERS:\n"
	.string "{PLAYER}$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodGym, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): GoldenrodGymNoop1Scene, SCENE_GOLDENRODGYM_NOOP
@ Crystal scene script not ported (story state): GoldenrodGymNoop2Scene, SCENE_GOLDENRODGYM_WHITNEY_STOPS_CRYING
@ Crystal trigger not placed: (8, 5) SCENE_GOLDENRODGYM_WHITNEY_STOPS_CRYING -> WhitneyCriesScript

GoldenrodGym_MapScripts::
	.byte 0

GoldenrodGym_TrainerLassCarrie::
	trainerbattle_single TRAINER_JOHTO_LASS_CARRIE, GoldenrodGym_LassCarrieSeenText, GoldenrodGym_LassCarrieBeatenText
	msgbox GoldenrodGym_LassCarrieAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodGym_TrainerLassBridget::
	trainerbattle_single TRAINER_JOHTO_LASS_BRIDGET, GoldenrodGym_LassBridgetSeenText, GoldenrodGym_LassBridgetBeatenText
	msgbox GoldenrodGym_LassBridgetAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodGym_TrainerBeautyVictoria::
	trainerbattle_single TRAINER_JOHTO_BEAUTY_VICTORIA, GoldenrodGym_BeautyVictoriaSeenText, GoldenrodGym_BeautyVictoriaBeatenText
	msgbox GoldenrodGym_BeautyVictoriaAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodGym_TrainerBeautySamantha::
	trainerbattle_single TRAINER_JOHTO_BEAUTY_SAMANTHA, GoldenrodGym_BeautySamanthaSeenText, GoldenrodGym_BeautySamanthaBeatenText
	msgbox GoldenrodGym_BeautySamanthaAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodGym_LassCarrieSeenText:
	.string "Don't let my POKéMON's cute looks fool\n"
	.string "you. They can whip you!$"

GoldenrodGym_LassCarrieBeatenText:
	.string "Darn… I thought you were weak…$"

GoldenrodGym_LassCarrieAfterBattleText:
	.string "Do my POKéMON think I'm cute?$"

GoldenrodGym_LassBridgetSeenText:
	.string "I like cute POKéMON better than strong\n"
	.string "POKéMON.\p"
	.string "But I have strong and cute POKéMON!$"

GoldenrodGym_LassBridgetBeatenText:
	.string "Oh, no, no, no!$"

GoldenrodGym_LassBridgetAfterBattleText:
	.string "I'm trying to beat WHITNEY, but… It's\n"
	.string "depressing.\p"
	.string "I'm okay! If I lose, I'll just try harder\n"
	.string "next time!$"

GoldenrodGym_BeautyVictoriaSeenText:
	.string "Oh, you are a cute little trainer!\p"
	.string "I like you, but I won't hold back!$"

GoldenrodGym_BeautyVictoriaBeatenText:
	.string "Let's see… Oops, it's over?$"

GoldenrodGym_BeautyVictoriaAfterBattleText:
	.string "Wow, you must be good to beat me! Keep\n"
	.string "it up!$"

GoldenrodGym_BeautySamanthaSeenText:
	.string "Give it your best shot, or I'll take you\n"
	.string "down!$"

GoldenrodGym_BeautySamanthaBeatenText:
	.string "No! Oh, MEOWTH, I'm so sorry!$"

GoldenrodGym_BeautySamanthaAfterBattleText:
	.string "I taught MEOWTH moves for taking on\n"
	.string "any type…$"
@ END ditto:import_crystal_events
