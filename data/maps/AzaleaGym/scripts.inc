
@ Project Ditto placeholder: BUGSY hands over the HIVEBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
AzaleaGym_EventScript_Bugsy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_2_GET, AzaleaGym_EventScript_Bugsy_HaveBadge
	msgbox AzaleaGym_Text_Bugsy_Placeholder, MSGBOX_DEFAULT
	message AzaleaGym_Text_Bugsy_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_2_GET
	waitbuttonpress
	release
	end

AzaleaGym_EventScript_Bugsy_HaveBadge::
	msgbox AzaleaGym_Text_Bugsy_HaveBadge, MSGBOX_DEFAULT
	release
	end

AzaleaGym_Text_Bugsy_Placeholder:
	.string "BUGSY: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the HIVEBADGE.$"

AzaleaGym_Text_Bugsy_ReceivedBadge:
	.string "{PLAYER} received the HIVEBADGE\n"
	.string "from BUGSY.$"

AzaleaGym_Text_Bugsy_HaveBadge:
	.string "BUGSY: You already have the\n"
	.string "HIVEBADGE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaGym, translated by tools/ditto/import_crystal_events.py.

AzaleaGym_MapScripts::
	.byte 0

AzaleaGym_TrainerBugCatcherBenny::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_BENNY, AzaleaGym_BugCatcherBennySeenText, AzaleaGym_BugCatcherBennyBeatenText
	msgbox AzaleaGym_BugCatcherBennyAfterBattleText, MSGBOX_AUTOCLOSE
	end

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

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal AzaleaGymGuideScript)
AzaleaGym_GuideScript::
	msgbox AzaleaGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal AzaleaGymStatue)
AzaleaGym_Statue::
	end

AzaleaGym_BugCatcherBennySeenText:
	.string "Bug POKéMON evolve young. So they get\n"
	.string "stronger that much faster.$"

AzaleaGym_BugCatcherBennyBeatenText:
	.string "Just evolving isn't enough!$"

AzaleaGym_BugCatcherBennyAfterBattleText:
	.string "POKéMON become stronger if they\n"
	.string "evolve. Really!$"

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
	.string "MAY: Our bug POKé MON lost! Oh, what a\n"
	.string "shame.$"

AzaleaGym_GuideText_Placeholder:
	.string "Yo, challenger!$"
@ END ditto:import_crystal_events
