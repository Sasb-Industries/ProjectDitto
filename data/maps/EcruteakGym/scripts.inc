@ Project Ditto: Ecruteak Gym, hand-scripted from Crystal (johto_scripting.md, area 4).
@ Until the beasts are released at the Burned Tower (FLAG_JOHTO_STORY_BEASTS_RELEASED) the old man throws the
@ player out (Crystal's forced-to-leave scene, VAR_JOHTO_GYM_SCENE 0). MORTY fights for real
@ (TRAINER_JOHTO_MORTY1): FOGBADGE and TM30 Shadow Ball; winning marks the gym's four trainers defeated and
@ sets the Tin Tower's first sage aside (Crystal: setmapscene and RANG_CLEAR_BELL events), as Crystal does.

EcruteakGym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakGym_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EcruteakGym_OnFrame
	.byte 0

EcruteakGym_OnTransition:
	goto_if_unset FLAG_JOHTO_STORY_BEASTS_RELEASED, EcruteakGym_OnTransitionClosed
	setvar VAR_JOHTO_GYM_SCENE, 1
	setflag FLAG_JOHTO_HIDE_ECRUTEAK_GYM_GRAMPS
EcruteakGym_OnTransitionClosed::
	end

EcruteakGym_OnFrame:
	map_script_2 VAR_JOHTO_GYM_SCENE, 0, EcruteakGym_ForcedToLeave
	.2byte 0

EcruteakGym_ForcedToLeave::
	lockall
	applymovement LOCALID_PLAYER, EcruteakGym_Movement_PlayerStepsUp
	applymovement LOCALID_ECRUTEAK_GYM_GRAMPS, EcruteakGym_Movement_GrampsStepsDown
	waitmovement 0
	msgbox EcruteakGym_Text_Closed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, EcruteakGym_Movement_PlayerStepsDownSlowly
	waitmovement 0
	applymovement LOCALID_ECRUTEAK_GYM_GRAMPS, EcruteakGym_Movement_GrampsStepsDownSlowly
	waitmovement 0
	fadescreen FADE_TO_WHITE
	playse SE_EXIT
	warp MAP_ECRUTEAK_CITY, 6, 27
	waitstate
	releaseall
	end

EcruteakGym_EventScript_Morty::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_4_GET, EcruteakGym_AfterBattle
	msgbox EcruteakGym_Text_MortyIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_MORTY1, EcruteakGym_Text_MortyWin
	message EcruteakGym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_4_GET
	@ Crystal: the Tin Tower's sages (the badge is what the first sage asks for)
	setflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_1
	setflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_2
	setvar VAR_JOHTO_TIN_TOWER_SAGE_SCENE, 1
EcruteakGym_AfterBattle::
	goto_if_set FLAG_JOHTO_STORY_GOT_TM30_SHADOW_BALL, EcruteakGym_GotTM
	settrainerflag TRAINER_JOHTO_SAGE_JEFFREY
	settrainerflag TRAINER_JOHTO_SAGE_PING
	settrainerflag TRAINER_JOHTO_MEDIUM_MARTHA
	settrainerflag TRAINER_JOHTO_MEDIUM_GRACE
	msgbox EcruteakGym_Text_MortyBadge, MSGBOX_DEFAULT
	checkitemspace ITEM_TM30
	goto_if_eq VAR_RESULT, FALSE, EcruteakGym_NoRoomForTM
	giveitem ITEM_TM30
	setflag FLAG_JOHTO_STORY_GOT_TM30_SHADOW_BALL
	msgbox EcruteakGym_Text_MortyTM, MSGBOX_DEFAULT
	release
	end

EcruteakGym_GotTM::
	msgbox EcruteakGym_Text_MortyAfter, MSGBOX_DEFAULT
	release
	end

EcruteakGym_NoRoomForTM::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

EcruteakGym_GuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_4_GET, EcruteakGym_GuideAfter
	msgbox EcruteakGym_Text_GuideBefore, MSGBOX_DEFAULT
	release
	end

EcruteakGym_GuideAfter::
	msgbox EcruteakGym_Text_GuideAfter, MSGBOX_DEFAULT
	release
	end

EcruteakGym_Statue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_4_GET, EcruteakGym_StatueWon
	msgbox EcruteakGym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

EcruteakGym_StatueWon::
	msgbox EcruteakGym_Text_StatueWon, MSGBOX_DEFAULT
	releaseall
	end

@ The old man is a scene object; talking to him does nothing (Crystal's ObjectEvent).
EcruteakGym_ObjectEvent::
	end

EcruteakGym_Movement_PlayerStepsUp:
	walk_up
	step_end

EcruteakGym_Movement_GrampsStepsDown:
	walk_slow_down
	step_end

EcruteakGym_Movement_PlayerStepsDownSlowly:
	lock_facing_direction
	walk_slow_down
	unlock_facing_direction
	step_end

EcruteakGym_Movement_GrampsStepsDownSlowly:
	walk_slow_down
	step_end

EcruteakGym_Text_ReceivedBadge:
	.string "{PLAYER} received the FOGBADGE.$"

EcruteakGym_Text_Statue:
	.string "ECRUTEAK CITY POKéMON GYM$"

EcruteakGym_Text_StatueWon:
	.string "ECRUTEAK CITY POKéMON GYM\p"
	.string "LEADER: MORTY\p"
	.string "WINNING TRAINERS:\n"
	.string "{PLAYER}$"

EcruteakGym_Text_MortyIntro:
	.string "Good of you to have come.\p"
	.string "Here in ECRUTEAK, POKéMON have been\n"
	.string "revered.\p"
	.string "It's said that a rainbow-colored\n"
	.string "POKéMON will come down to appear before\l"
	.string "a truly powerful trainer.\p"
	.string "I believed that tale, so I have secretly\n"
	.string "trained here all my life.\p"
	.string "As a result, I can now see what others\n"
	.string "cannot.\p"
	.string "Just a bit more…\p"
	.string "With a little more, I could see a future\n"
	.string "in which I meet the POKéMON of rainbow\l"
	.string "colors.\p"
	.string "You're going to help me reach that\n"
	.string "level!$"

EcruteakGym_Text_MortyWin:
	.string "I'm not good enough yet…\p"
	.string "All right. This BADGE is yours.$"

@ Project Ditto: NEW LINE for Sasha's review
EcruteakGym_Text_MortyBadge:
	.string "By having FOGBADGE, POKéMON up to L81\n"
	.string "will obey you.\p"
	.string "I want you to have this too.$"

EcruteakGym_Text_MortyTM:
	.string "It's SHADOW BALL. It causes damage and\n"
	.string "may reduce SP. DEF.\p"
	.string "Use it if it appeals to you.$"

EcruteakGym_Text_MortyAfter:
	.string "I see…\p"
	.string "Your journey has taken you to faraway\n"
	.string "places.\p"
	.string "And you have witnessed much more than\n"
	.string "I.\p"
	.string "I envy you for that…$"

EcruteakGym_Text_Closed:
	.string "MORTY, the GYM LEADER, is absent.\p"
	.string "Sorry, but you'll have to leave.\p"
	.string "Hohohoho.$"

EcruteakGym_Text_GuideBefore:
	.string "The trainers here have secret motives.\p"
	.string "If you win, they may tell you some deep\n"
	.string "secrets about ECRUTEAK.$"

EcruteakGym_Text_GuideAfter:
	.string "Whew, {PLAYER}. You did great!\p"
	.string "I was cowering in the corner out of pure\n"
	.string "terror!$"

@ Project Ditto: NEW LINE for Sasha's review
EcruteakGym_SagePingAfterBattleText:
	.string "Our spirits slip in and out of sight,\n"
	.string "but your POKéMON followed every one.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakGym, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): EcruteakGymForcedToLeaveScene, SCENE_ECRUTEAKGYM_FORCED_TO_LEAVE
@ Crystal scene script not ported (story state): EcruteakGymNoopScene, SCENE_ECRUTEAKGYM_NOOP

EcruteakGym_TrainerSageJeffrey::
	trainerbattle_single TRAINER_JOHTO_SAGE_JEFFREY, EcruteakGym_SageJeffreySeenText, EcruteakGym_SageJeffreyBeatenText
	msgbox EcruteakGym_SageJeffreyAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakGym_TrainerSagePing::
	trainerbattle_single TRAINER_JOHTO_SAGE_PING, EcruteakGym_SagePingSeenText, EcruteakGym_SagePingBeatenText
	msgbox EcruteakGym_SagePingAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakGym_TrainerMediumMartha::
	trainerbattle_single TRAINER_JOHTO_MEDIUM_MARTHA, EcruteakGym_MediumMarthaSeenText, EcruteakGym_MediumMarthaBeatenText
	msgbox EcruteakGym_MediumMarthaAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakGym_TrainerMediumGrace::
	trainerbattle_single TRAINER_JOHTO_MEDIUM_GRACE, EcruteakGym_MediumGraceSeenText, EcruteakGym_MediumGraceBeatenText
	msgbox EcruteakGym_MediumGraceAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakGym_SageJeffreySeenText:
	.string "I spent the spring with my POKéMON.\p"
	.string "Then summer, fall and winter…\p"
	.string "Then spring came again. We have lived\n"
	.string "together for a long time.$"

EcruteakGym_SageJeffreyBeatenText:
	.string "Wins and losses, I experienced both.$"

EcruteakGym_SageJeffreyAfterBattleText:
	.string "Where did POKéMON come from?$"

EcruteakGym_SagePingSeenText:
	.string "Can you inflict any damage on our\n"
	.string "POKéMON?$"

EcruteakGym_SagePingBeatenText:
	.string "Ah! Well done!$"

EcruteakGym_MediumMarthaSeenText:
	.string "I shall win!$"

EcruteakGym_MediumMarthaBeatenText:
	.string "I, I, I lost!$"

EcruteakGym_MediumMarthaAfterBattleText:
	.string "The one who wants to win most--will!$"

EcruteakGym_MediumGraceSeenText:
	.string "Stumped by our invisible floor?\p"
	.string "Defeat me if you want a hint!$"

EcruteakGym_MediumGraceBeatenText:
	.string "Wha-what?$"

EcruteakGym_MediumGraceAfterBattleText:
	.string "Fine. I shall tell you the secret of the\n"
	.string "invisible floor.\p"
	.string "The path is right before our eyes!$"
@ END ditto:import_crystal_events
