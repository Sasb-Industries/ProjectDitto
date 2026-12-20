
@ Project Ditto placeholder: FALKNER hands over the ZEPHYRBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
VioletGym_EventScript_Falkner::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_1_GET, VioletGym_EventScript_Falkner_HaveBadge
	msgbox VioletGym_Text_Falkner_Placeholder, MSGBOX_DEFAULT
	message VioletGym_Text_Falkner_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_1_GET
	waitbuttonpress
	release
	end

VioletGym_EventScript_Falkner_HaveBadge::
	msgbox VioletGym_Text_Falkner_HaveBadge, MSGBOX_DEFAULT
	release
	end

VioletGym_Text_Falkner_Placeholder:
	.string "FALKNER: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the ZEPHYRBADGE.$"

VioletGym_Text_Falkner_ReceivedBadge:
	.string "{PLAYER} received the ZEPHYRBADGE\n"
	.string "from FALKNER.$"

VioletGym_Text_Falkner_HaveBadge:
	.string "FALKNER: You already have the\n"
	.string "ZEPHYRBADGE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletGym, translated by tools/ditto/import_crystal_events.py.

VioletGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBirdKeeperRod)
VioletGym_TrainerBirdKeeperRod::
	msgbox VioletGym_BirdKeeperRodSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBirdKeeperAbe)
VioletGym_TrainerBirdKeeperAbe::
	msgbox VioletGym_BirdKeeperAbeSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal VioletGymGuideScript)
VioletGym_GuideScript::
	msgbox VioletGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal VioletGymStatue)
VioletGym_Statue::
	end

VioletGym_BirdKeeperRodSeenText_Placeholder:
	.string "The keyword is guts!$"

VioletGym_BirdKeeperAbeSeenText_Placeholder:
	.string "Let me see if you are good enough to\n"
	.string "face FALKNER!$"

VioletGym_GuideText_Placeholder:
	.string "Hey! I'm no train-er but I can give some\n"
	.string "advice!$"
@ END ditto:import_crystal_events
