@ Project Ditto: Violet Gym (johto_scripting.md, area 1). FALKNER is a real battle
@ (TRAINER_JOHTO_FALKNER1); winning gives the ZEPHYRBADGE (FLAG_BADGE_JOHTO_1_GET) and TM51 (Mud-Slap,
@ Crystal's TM31), and marks his two Bird Keepers beaten as Crystal does. Crystal's call to Elm's
@ aide and the Rocket activation (badge counts 6 and 7) are not ported; the aide waits in the
@ Pokemon Center once the badge is in hand (area 1 set piece 6).
VioletGym_EventScript_Falkner::
	trainerbattle_single TRAINER_JOHTO_FALKNER1, VioletGym_FalknerIntro, VioletGym_FalknerWinLoss, VioletGym_EventScript_DefeatedFalkner, NO_MUSIC
	goto_if_unset FLAG_JOHTO_A1_GOT_TM51, VioletGym_EventScript_GiveTM51
	msgbox VioletGym_FalknerFightDone, MSGBOX_DEFAULT
	release
	end

VioletGym_EventScript_DefeatedFalkner::
	message VioletGym_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_1_GET
	settrainerflag TRAINER_JOHTO_BIRD_KEEPER_ROD
	settrainerflag TRAINER_JOHTO_BIRD_KEEPER_ABE
	goto VioletGym_EventScript_GiveTM51
	end

VioletGym_EventScript_GiveTM51::
	msgbox VioletGym_FalknerBadgeSpeech, MSGBOX_DEFAULT
	checkitemspace ITEM_TM51
	goto_if_eq VAR_RESULT, FALSE, VioletGym_EventScript_NoRoomForTM51
	giveitem ITEM_TM51
	setflag FLAG_JOHTO_A1_GOT_TM51
	msgbox VioletGym_FalknerTMSpeech, MSGBOX_DEFAULT
	release
	end

VioletGym_EventScript_NoRoomForTM51::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

VioletGym_GuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_1_GET, VioletGym_EventScript_GuideWin
	msgbox VioletGym_GuideText, MSGBOX_DEFAULT
	release
	end

VioletGym_EventScript_GuideWin::
	msgbox VioletGym_GuideWin, MSGBOX_DEFAULT
	release
	end

VioletGym_Statue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_1_GET, VioletGym_EventScript_StatueWon
	msgbox VioletGym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

VioletGym_EventScript_StatueWon::
	msgbox VioletGym_Text_StatueWon, MSGBOX_DEFAULT
	releaseall
	end

VioletGym_Text_Statue:
	.string "VIOLET POKéMON GYM\n"
	.string "LEADER: FALKNER\p"
	.string "WINNING TRAINERS:\n"
	.string "SILVER$"

VioletGym_Text_StatueWon:
	.string "VIOLET POKéMON GYM\n"
	.string "LEADER: FALKNER\p"
	.string "WINNING TRAINERS:\n"
	.string "SILVER, {PLAYER}$"

VioletGym_FalknerIntro:
	.string "I'm FALKNER, the VIOLET POKéMON GYM\n"
	.string "leader!\p"
	.string "People say you can clip flying-type\n"
	.string "POKéMON's wings with a jolt of\l"
	.string "electricity…\p"
	.string "I won't allow such insults to bird\n"
	.string "POKéMON!\p"
	.string "I'll show you the real power of the\n"
	.string "magnificent bird POKéMON!$"

VioletGym_FalknerWinLoss:
	.string "…Darn! My dad's cherished bird POKéMON…\p"
	.string "All right. Take this.\p"
	.string "It's the official POKéMON LEAGUE\n"
	.string "ZEPHYRBADGE.$"

VioletGym_ReceivedBadge:
	.string "{PLAYER} received ZEPHYRBADGE.$"

VioletGym_FalknerBadgeSpeech:
	.string "ZEPHYRBADGE raises the attack power\n"
	.string "of POKéMON.\p"
	.string "It also enables POKéMON to use FLASH,\n"
	.string "if they have it, anytime.\p"
	.string "Here--take this too.$"

VioletGym_FalknerTMSpeech:
	.string "By using a TM, a POKéMON will instantly\n"
	.string "learn a new move.\p"
	.string "Think before you act--a TM can be used\n"
	.string "only once.\p"
	.string "TM31 contains MUD-SLAP.\p"
	.string "It reduces the enemy's accuracy while\n"
	.string "it causes damage.\p"
	.string "In other words, it is both defensive and\n"
	.string "offensive.$"

VioletGym_FalknerFightDone:
	.string "There are POKéMON GYMS in cities and\n"
	.string "towns ahead.\p"
	.string "You should test your skills at these\n"
	.string "GYMS.\p"
	.string "I'm going to train harder to become the\n"
	.string "greatest bird master!$"

VioletGym_GuideText:
	.string "Hey! I'm no trainer but I can give some\n"
	.string "advice!\p"
	.string "Believe me! If you believe, a\n"
	.string "championship dream can come true.\p"
	.string "You believe? Then listen.\p"
	.string "The grass-type is weak against the\n"
	.string "flying-type. Keep this in mind.$"

VioletGym_GuideWin:
	.string "Nice battle! Keep it up, and you'll be\n"
	.string "the CHAMP in no time at all!$"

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
@ END ditto:import_crystal_events
