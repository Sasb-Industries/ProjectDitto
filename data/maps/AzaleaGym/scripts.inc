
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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBugCatcherBenny)
AzaleaGym_TrainerBugCatcherBenny::
	msgbox AzaleaGym_BugCatcherBennySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBugCatcherAl)
AzaleaGym_TrainerBugCatcherAl::
	msgbox AzaleaGym_BugCatcherAlSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBugCatcherJosh)
AzaleaGym_TrainerBugCatcherJosh::
	msgbox AzaleaGym_BugCatcherJoshSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsAmyandmay1)
AzaleaGym_TrainerTwinsAmyandmay1::
	msgbox AzaleaGym_TwinsAmyandmay1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsAmyandmay2)
AzaleaGym_TrainerTwinsAmyandmay2::
	msgbox AzaleaGym_TwinsAmyandmay2SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal AzaleaGymGuideScript)
AzaleaGym_GuideScript::
	msgbox AzaleaGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal AzaleaGymStatue)
AzaleaGym_Statue::
	end

AzaleaGym_BugCatcherBennySeenText_Placeholder:
	.string "Bug POKéMON evolve young. So they get\n"
	.string "stronger that much faster.$"

AzaleaGym_BugCatcherAlSeenText_Placeholder:
	.string "Bug POKéMON are cool and tough!$"

AzaleaGym_BugCatcherJoshSeenText_Placeholder:
	.string "You saved all the SLOWPOKE? Whew,\n"
	.string "you're mighty!$"

AzaleaGym_TwinsAmyandmay1SeenText_Placeholder:
	.string "AMY: Hi! Are you challenging the LEADER?\n"
	.string "No way!$"

AzaleaGym_TwinsAmyandmay2SeenText_Placeholder:
	.string "MAY: You want to see the LEADER? We\n"
	.string "come first!$"

AzaleaGym_GuideText_Placeholder:
	.string "Yo, challenger!$"
@ END ditto:import_crystal_events
