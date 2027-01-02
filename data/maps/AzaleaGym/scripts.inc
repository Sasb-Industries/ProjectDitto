

@ ---- Area 2 hand scripts (Project Ditto): BUGSY's real battle, from Crystal's AzaleaGymBugsyScript. Beating him gives
@ the HIVEBADGE and TM52 Fury Cutter, and marks the gym's trainers beaten as Crystal does.
AzaleaGym_EventScript_Bugsy::
	trainerbattle_single TRAINER_JOHTO_BUGSY1, AzaleaGym_Text_BugsyText_INeverLose, AzaleaGym_Text_BugsyText_ResearchIncomplete, AzaleaGym_EventScript_DefeatedBugsy, NO_MUSIC
	goto_if_unset FLAG_JOHTO_A2_GOT_FURY_CUTTER, AzaleaGym_EventScript_GiveFuryCutter
	msgbox AzaleaGym_Text_BugsyText_BugMonsAreDeep, MSGBOX_DEFAULT
	release
	end

AzaleaGym_EventScript_DefeatedBugsy::
	message AzaleaGym_Text_ReceivedHiveBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_2_GET
	settrainerflag TRAINER_JOHTO_TWINS_AMYANDMAY1
	settrainerflag TRAINER_JOHTO_TWINS_AMYANDMAY2
	settrainerflag TRAINER_JOHTO_BUG_CATCHER_BENNY
	settrainerflag TRAINER_JOHTO_BUG_CATCHER_AL
	settrainerflag TRAINER_JOHTO_BUG_CATCHER_JOSH
	goto AzaleaGym_EventScript_GiveFuryCutter
	end

AzaleaGym_EventScript_GiveFuryCutter::
	msgbox AzaleaGym_Text_BugsyText_HiveBadgeSpeech, MSGBOX_DEFAULT
	checkitemspace ITEM_TM52
	goto_if_eq VAR_RESULT, FALSE, AzaleaGym_EventScript_NoRoomForFuryCutter
	giveitem ITEM_TM52
	setflag FLAG_JOHTO_A2_GOT_FURY_CUTTER
	msgbox AzaleaGym_Text_BugsyText_FuryCutterSpeech, MSGBOX_DEFAULT
	release
	end

AzaleaGym_EventScript_NoRoomForFuryCutter::
	msgbox AzaleaGym_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

@ Crystal's AzaleaGymGuideScript
AzaleaGym_GuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_2_GET, AzaleaGym_GuideScript_Won
	msgbox AzaleaGym_Text_AzaleaGymGuideText, MSGBOX_DEFAULT
	release
	end

AzaleaGym_GuideScript_Won::
	msgbox AzaleaGym_Text_AzaleaGymGuideWinText, MSGBOX_DEFAULT
	release
	end

@ Crystal's AzaleaGymStatue (GymStatue1Script / GymStatue2Script)
AzaleaGym_Statue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_2_GET, AzaleaGym_StatueWon
	msgbox AzaleaGym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

AzaleaGym_StatueWon::
	msgbox AzaleaGym_Text_StatueWon, MSGBOX_DEFAULT
	releaseall
	end

AzaleaGym_Text_ReceivedHiveBadge:
	.string "{PLAYER} received HIVEBADGE.$"

AzaleaGym_Text_Statue:
	.string "AZALEA TOWN\n"
	.string "POKéMON GYM\p"
	.string "LEADER: BUGSY$"

AzaleaGym_Text_StatueWon:
	.string "AZALEA TOWN\n"
	.string "POKéMON GYM\p"
	.string "LEADER: BUGSY\p"
	.string "WINNING TRAINERS:\n"
	.string "{PLAYER}$"

@ Project Ditto: NEW LINE for Sasha's review
AzaleaGym_Text_NoRoom:
	.string "Your BAG is full.\n"
	.string "Make some room and come back.$"

AzaleaGym_Text_BugsyText_INeverLose:
	.string "I'm BUGSY! I never lose when it comes to\n"
	.string "bug POKéMON.\p"
	.string "My research is going to make me the\n"
	.string "authority on bug POKéMON!\p"
	.string "Let me demonstrate what I've learned\n"
	.string "from my studies.$"

AzaleaGym_Text_BugsyText_ResearchIncomplete:
	.string "Whoa, amazing! You're an expert on\n"
	.string "POKéMON!\p"
	.string "My research isn't complete yet.\p"
	.string "OK, you win. Take this BADGE.$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal also says CUT works outside battle; the player has Cut already)
AzaleaGym_Text_BugsyText_HiveBadgeSpeech:
	.string "Do you know the benefits of the\n"
	.string "HIVEBADGE?\p"
	.string "If you have it, POKéMON up to L77 will\n"
	.string "obey you, even traded ones.\p"
	.string "Here, I also want you to have this.$"

@ Project Ditto: NEW LINE for Sasha's review (the TM number: Crystal's TM49 is TM52 here)
AzaleaGym_Text_BugsyText_FuryCutterSpeech:
	.string "TM52 contains FURY CUTTER.\p"
	.string "If you don't miss, it gets stronger\n"
	.string "every turn.\p"
	.string "The longer your battle goes, the better\n"
	.string "it gets.\p"
	.string "Isn't that great? I discovered it!$"

AzaleaGym_Text_BugsyText_BugMonsAreDeep:
	.string "Bug POKéMON are deep. There are many\n"
	.string "mysteries to be explored.\p"
	.string "Study your favorites thoroughly.$"

@ Project Ditto: NEW LINE for Sasha's review
AzaleaGym_Text_AzaleaGymGuideText:
	.string "Yo, challenger!\p"
	.string "BUGSY's young, but his knowledge of bug\n"
	.string "POKéMON is for real.\p"
	.string "With all those BADGES you know your\n"
	.string "types. FIRE hurts every bug he has.\p"
	.string "So he taught some of them ROCK SLIDE.\n"
	.string "Mind your FIRE POKéMON!$"

AzaleaGym_Text_AzaleaGymGuideWinText:
	.string "Well done! That was a great clash of\n"
	.string "talented young trainers.\p"
	.string "With people like you, the future of\n"
	.string "POKéMON is bright!$"

@ Hand-written only for the line after the battle.
AzaleaGym_TrainerBugCatcherBenny::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_BENNY, AzaleaGym_BugCatcherBennySeenText, AzaleaGym_BugCatcherBennyBeatenText
	msgbox AzaleaGym_Text_BennyAfter, MSGBOX_AUTOCLOSE
	end

AzaleaGym_BugCatcherBennySeenText:
	.string "Bug POKéMON evolve young. So they get\n"
	.string "stronger that much faster.$"

AzaleaGym_BugCatcherBennyBeatenText:
	.string "Just evolving isn't enough!$"

@ Project Ditto: NEW LINE for Sasha's review
AzaleaGym_Text_BennyAfter:
	.string "I've evolved every last one of mine.\n"
	.string "What else does it take?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaGym, translated by tools/ditto/import_crystal_events.py.

AzaleaGym_MapScripts::
	.byte 0

AzaleaGym_TrainerBugCatcherAl::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_AL, AzaleaGym_BugCatcherAlSeenText, AzaleaGym_BugCatcherAlBeatenText
	msgbox AzaleaGym_BugCatcherAlAfterBattleText, MSGBOX_AUTOCLOSE
	end

AzaleaGym_TrainerBugCatcherJosh::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_JOSH, AzaleaGym_BugCatcherJoshSeenText, AzaleaGym_BugCatcherJoshBeatenText
	msgbox AzaleaGym_BugCatcherJoshAfterBattleText, MSGBOX_AUTOCLOSE
	end

AzaleaGym_TrainerTwinsAmyandmay1::
	trainerbattle_single TRAINER_JOHTO_TWINS_AMYANDMAY1, AzaleaGym_TwinsAmyandmay1SeenText, AzaleaGym_TwinsAmyandmay1BeatenText
	msgbox AzaleaGym_TwinsAmyandmay1AfterBattleText, MSGBOX_AUTOCLOSE
	end

AzaleaGym_TrainerTwinsAmyandmay2::
	trainerbattle_single TRAINER_JOHTO_TWINS_AMYANDMAY2, AzaleaGym_TwinsAmyandmay2SeenText, AzaleaGym_TwinsAmyandmay2BeatenText
	msgbox AzaleaGym_TwinsAmyandmay2AfterBattleText, MSGBOX_AUTOCLOSE
	end

AzaleaGym_BugCatcherAlSeenText:
	.string "Bug POKéMON are cool and tough!\p"
	.string "I'll prove it to you!$"

AzaleaGym_BugCatcherAlBeatenText:
	.string "You proved how tough you are…$"

AzaleaGym_BugCatcherAlAfterBattleText:
	.string "They're so cool, but most girls don't\n"
	.string "like bug POKéMON.\p"
	.string "I don't know why…$"

AzaleaGym_BugCatcherJoshSeenText:
	.string "You saved all the SLOWPOKE? Whew,\n"
	.string "you're mighty!\p"
	.string "But my grown-up POKéMON are pretty\n"
	.string "tough too!$"

AzaleaGym_BugCatcherJoshBeatenText:
	.string "Urrgggh!$"

AzaleaGym_BugCatcherJoshAfterBattleText:
	.string "I guess I should teach them better\n"
	.string "moves…$"

AzaleaGym_TwinsAmyandmay1SeenText:
	.string "AMY: Hi! Are you challenging the LEADER?\n"
	.string "No way!$"

AzaleaGym_TwinsAmyandmay1BeatenText:
	.string "AMY & MAY: Oh, double goodness!$"

AzaleaGym_TwinsAmyandmay1AfterBattleText:
	.string "AMY: You're really strong!$"

AzaleaGym_TwinsAmyandmay2SeenText:
	.string "MAY: You want to see the LEADER? We\n"
	.string "come first!$"

AzaleaGym_TwinsAmyandmay2BeatenText:
	.string "AMY & MAY: Oh, double goodness!$"

AzaleaGym_TwinsAmyandmay2AfterBattleText:
	.string "MAY: Our bug POKéMON lost! Oh, what a\n"
	.string "shame.$"
@ END ditto:import_crystal_events
