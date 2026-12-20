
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

VioletGym_TrainerBirdKeeperRod::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_ROD, VioletGym_BirdKeeperRodSeenText, VioletGym_BirdKeeperRodBeatenText
	msgbox VioletGym_BirdKeeperRodAfterBattleText, MSGBOX_AUTOCLOSE
	end

VioletGym_TrainerBirdKeeperAbe::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_ABE, VioletGym_BirdKeeperAbeSeenText, VioletGym_BirdKeeperAbeBeatenText
	msgbox VioletGym_BirdKeeperAbeAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal VioletGymGuideScript)
VioletGym_GuideScript::
	msgbox VioletGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal VioletGymStatue)
VioletGym_Statue::
	end

VioletGym_BirdKeeperRodSeenText:
	.string "The keyword is guts!\p"
	.string "Those here are training night and day\n"
	.string "to become bird POKéMON masters.\p"
	.string "Come on!$"

VioletGym_BirdKeeperRodBeatenText:
	.string "Gaaah!$"

VioletGym_BirdKeeperRodAfterBattleText:
	.string "FALKNER's skills are for real!\p"
	.string "Don't get cocky just because you beat\n"
	.string "me!$"

VioletGym_BirdKeeperAbeSeenText:
	.string "Let me see if you are good enough to\n"
	.string "face FALKNER!$"

VioletGym_BirdKeeperAbeBeatenText:
	.string "This can't be true!$"

VioletGym_BirdKeeperAbeAfterBattleText:
	.string "This is pathetic, losing to some rookie\n"
	.string "trainer…$"

VioletGym_GuideText_Placeholder:
	.string "Hey! I'm no trainer but I can give some\n"
	.string "advice!$"
@ END ditto:import_crystal_events
