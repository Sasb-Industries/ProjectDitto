@ Project Ditto: the Dragon Shrine, hand-scripted from Crystal (johto_scripting.md, area 8). The
@ elder's quiz on the first visit after Clair's battle earns the RISINGBADGE; later he gives HM10
@ Rock Climb and the Dratini (with ExtremeSpeed if every answer was right at once).
DragonShrine_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DragonShrine_OnFrame
	.byte 0

DragonShrine_OnFrame:
	map_script_2 VAR_TEMP_1, 0, DragonShrine_CheckTest
	.2byte 0

DragonShrine_CheckTest::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_BADGE_JOHTO_8_GET, DragonShrine_NoTest
	goto_if_unset FLAG_JOHTO_A8_BEAT_CLAIR, DragonShrine_NoTest
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 4, DragonShrine_WalkInFromLeft
	call_if_eq VAR_0x8004, 5, DragonShrine_WalkInFromRight
	applymovement LOCALID_JOHTO_DRAGON_ELDER, DragonShrine_Movement_ElderDown
	waitmovement 0
	msgbox DragonShrine_Text_Greeting, MSGBOX_DEFAULT
	goto DragonShrine_Question1

DragonShrine_NoTest::
	end

DragonShrine_WalkInFromLeft::
	applymovement LOCALID_PLAYER, DragonShrine_Movement_WalkIn
	waitmovement 0
	return

DragonShrine_WalkInFromRight::
	applymovement LOCALID_PLAYER, DragonShrine_Movement_WalkInRight
	waitmovement 0
	return

DragonShrine_Question1::
	msgbox DragonShrine_Text_Question1, MSGBOX_DEFAULT
	multichoice 18, 6, MULTI_JOHTO_DRAGON_QUIZ_1, TRUE
	goto_if_eq VAR_RESULT, 1, DragonShrine_Wrong1
	msgbox DragonShrine_Text_Right, MSGBOX_DEFAULT
	goto DragonShrine_Question2

DragonShrine_Wrong1::
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox DragonShrine_Text_Wrong1, MSGBOX_DEFAULT
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceDown
	waitmovement 0
	msgbox DragonShrine_Text_Wrong2, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A8_QUIZ_WRONG
	goto DragonShrine_Question1

DragonShrine_Question2::
	msgbox DragonShrine_Text_Question2, MSGBOX_DEFAULT
	multichoice 18, 6, MULTI_JOHTO_DRAGON_QUIZ_2, TRUE
	goto_if_eq VAR_RESULT, 2, DragonShrine_Wrong2
	msgbox DragonShrine_Text_Right, MSGBOX_DEFAULT
	goto DragonShrine_Question3

DragonShrine_Wrong2::
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox DragonShrine_Text_Wrong1, MSGBOX_DEFAULT
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceDown
	waitmovement 0
	msgbox DragonShrine_Text_Wrong2, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A8_QUIZ_WRONG
	goto DragonShrine_Question2

DragonShrine_Question3::
	msgbox DragonShrine_Text_Question3, MSGBOX_DEFAULT
	multichoice 18, 6, MULTI_JOHTO_DRAGON_QUIZ_3, TRUE
	goto_if_eq VAR_RESULT, 0, DragonShrine_Wrong3
	msgbox DragonShrine_Text_Right, MSGBOX_DEFAULT
	goto DragonShrine_Question4

DragonShrine_Wrong3::
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox DragonShrine_Text_Wrong1, MSGBOX_DEFAULT
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceDown
	waitmovement 0
	msgbox DragonShrine_Text_Wrong2, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A8_QUIZ_WRONG
	goto DragonShrine_Question3

DragonShrine_Question4::
	msgbox DragonShrine_Text_Question4, MSGBOX_DEFAULT
	multichoice 18, 6, MULTI_JOHTO_DRAGON_QUIZ_4, TRUE
	goto_if_eq VAR_RESULT, 1, DragonShrine_Wrong4
	msgbox DragonShrine_Text_Right, MSGBOX_DEFAULT
	goto DragonShrine_Question5

DragonShrine_Wrong4::
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox DragonShrine_Text_Wrong1, MSGBOX_DEFAULT
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceDown
	waitmovement 0
	msgbox DragonShrine_Text_Wrong2, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A8_QUIZ_WRONG
	goto DragonShrine_Question4

DragonShrine_Question5::
	msgbox DragonShrine_Text_Question5, MSGBOX_DEFAULT
	multichoice 18, 6, MULTI_JOHTO_DRAGON_QUIZ_5, TRUE
	goto_if_eq VAR_RESULT, 0, DragonShrine_Wrong5
	goto_if_eq VAR_RESULT, 2, DragonShrine_Wrong5
	goto DragonShrine_Passed

DragonShrine_Wrong5::
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox DragonShrine_Text_Wrong1, MSGBOX_DEFAULT
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceDown
	waitmovement 0
	msgbox DragonShrine_Text_Wrong2, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A8_QUIZ_WRONG
	goto DragonShrine_Question5

DragonShrine_Passed::
	msgbox DragonShrine_Text_Passed, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_CLAIR, FALSE
	addobject LOCALID_JOHTO_DRAGON_CLAIR
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, DragonShrine_Movement_ClairIn
	waitmovement 0
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, Common_Movement_FaceRight
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_JOHTO_DRAGON_ELDER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox DragonShrine_Text_ClairYouPassed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, DragonShrine_Movement_ClairStepBack
	waitmovement 0
	msgbox DragonShrine_Text_ClairCantBe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, DragonShrine_Movement_ClairStepBackAgain
	waitmovement 0
	msgbox DragonShrine_Text_ClairLying, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JOHTO_DRAGON_ELDER, DragonShrine_Movement_ElderToClair
	waitmovement 0
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, Common_Movement_FaceUp
	waitmovement 0
	msgbox DragonShrine_Text_Lance, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox DragonShrine_Text_Understand, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, DragonShrine_Movement_ClairBack
	waitmovement 0
	msgbox DragonShrine_Text_HereBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE_JOHTO_8_GET
	setvar VAR_JOHTO_A8_DEN_SCENE, 1
	message DragonShrine_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	waitbuttonpress
	@ Project Ditto: NEW LINE for Sasha's review (the RISINGBADGE means ROCK CLIMB here, not WATERFALL)
	msgbox DragonShrine_Text_BadgeExplanation, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JOHTO_DRAGON_ELDER, DragonShrine_Movement_ElderAway1
	waitmovement 0
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_JOHTO_DRAGON_ELDER, DragonShrine_Movement_ElderAway2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox DragonShrine_Text_Scolds, MSGBOX_DEFAULT
	msgbox DragonShrine_Text_Speechless, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JOHTO_DRAGON_CLAIR, DragonShrine_Movement_ClairOut
	waitmovement 0
	playse SE_DOOR
	removeobject LOCALID_JOHTO_DRAGON_CLAIR
	fadedefaultbgm
	setflag FLAG_TEMP_1
	releaseall
	end

@ The elder: HM10 Rock Climb, then the Dratini.
DragonShrine_EventScript_Elder::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, DragonShrine_ElderNoBadge
	checkitem ITEM_HM10
	goto_if_eq VAR_RESULT, TRUE, DragonShrine_ElderHaveHM
	checkpcitem ITEM_HM10
	goto_if_eq VAR_RESULT, TRUE, DragonShrine_ElderHaveHM
	msgbox DragonShrine_Text_TakeRockClimb, MSGBOX_DEFAULT
	giveitem ITEM_HM10
	goto_if_eq VAR_RESULT, FALSE, DragonShrine_ElderNoRoom
	setflag FLAG_DITTO_RECEIVED_HM10
	msgbox DragonShrine_Text_ExplainRockClimb, MSGBOX_DEFAULT
DragonShrine_ElderHaveHM::
	goto_if_set FLAG_TEMP_1, DragonShrine_ElderComeAgain
	goto_if_set FLAG_TEMP_2, DragonShrine_ElderSymbolic
	goto_if_set FLAG_JOHTO_A8_GOT_DRATINI, DragonShrine_ElderGrandfather
	msgbox DragonShrine_Text_TakeDratini, MSGBOX_DEFAULT
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, DragonShrine_PartyFull
	message DragonShrine_Text_ReceivedDratini
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	waitbuttonpress
	givemon SPECIES_DRATINI, 65
	@ moveset by the quiz: Crystal's GiveDratini (slot 7 means the last party member)
	setmonmove 7, 0, MOVE_WRAP
	setmonmove 7, 2, MOVE_THUNDER_WAVE
	setmonmove 7, 3, MOVE_TWISTER
	call_if_set FLAG_JOHTO_A8_QUIZ_WRONG, DragonShrine_DratiniPlain
	call_if_unset FLAG_JOHTO_A8_QUIZ_WRONG, DragonShrine_DratiniSpecial
	setflag FLAG_JOHTO_A8_GOT_DRATINI
	setflag FLAG_TEMP_2
DragonShrine_ElderSymbolic::
	msgbox DragonShrine_Text_Symbolic, MSGBOX_DEFAULT
	release
	end

DragonShrine_DratiniPlain::
	setmonmove 7, 1, MOVE_LEER
	return

DragonShrine_DratiniSpecial::
	setmonmove 7, 1, MOVE_THUNDER_WAVE
	setmonmove 7, 2, MOVE_TWISTER
	setmonmove 7, 3, MOVE_EXTREME_SPEED
	return

DragonShrine_PartyFull::
	msgbox DragonShrine_Text_PartyFull, MSGBOX_DEFAULT
	release
	end

DragonShrine_ElderComeAgain::
	msgbox DragonShrine_Text_ComeAgain, MSGBOX_DEFAULT
	release
	end

DragonShrine_ElderGrandfather::
	msgbox DragonShrine_Text_Grandfather, MSGBOX_DEFAULT
	release
	end

DragonShrine_ElderNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

DragonShrine_ElderNoBadge::
	msgbox DragonShrine_Text_EarnBadgeFirst, MSGBOX_DEFAULT
	release
	end

DragonShrine_Elder2Script::
	msgbox DragonShrine_Text_Elder2, MSGBOX_NPC
	end

DragonShrine_Elder3Script::
	msgbox DragonShrine_Text_Elder3, MSGBOX_NPC
	end

DragonShrine_ObjectEvent::
	end

DragonShrine_Movement_WalkInRight:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

DragonShrine_Movement_WalkIn:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

DragonShrine_Movement_ElderDown:
	walk_down
	step_end

DragonShrine_Movement_ClairIn:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

DragonShrine_Movement_ClairStepBack:
	lock_facing_direction
	walk_fast_left
	step_end

DragonShrine_Movement_ClairStepBackAgain:
	walk_slow_left
	unlock_facing_direction
	step_end

DragonShrine_Movement_ElderToClair:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	face_down
	step_end

DragonShrine_Movement_ClairBack:
	walk_slow_right
	walk_slow_right
	step_end

DragonShrine_Movement_ElderAway1:
	walk_slow_right
	walk_slow_right
	step_end

DragonShrine_Movement_ElderAway2:
	walk_slow_right
	face_down
	step_end

DragonShrine_Movement_ClairOut:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

DragonShrine_Text_Greeting:
	.string "Hm… Good to see you here.\p"
	.string "No need to explain why you came.\p"
	.string "CLAIR sent you here, didn't she?\p"
	.string "That girl is a handful…\p"
	.string "I am sorry, but I must test you.\p"
	.string "Not to worry, you are to answer only a\n"
	.string "few questions.\p"
	.string "Ready?$"

DragonShrine_Text_Question1:
	.string "What are POKéMON to you?$"

DragonShrine_Text_Question2:
	.string "What helps you to win battles?$"

DragonShrine_Text_Question3:
	.string "What kind of trainer do you wish to\n"
	.string "battle?$"

DragonShrine_Text_Question4:
	.string "What is most important for raising\n"
	.string "POKéMON?$"

DragonShrine_Text_Question5:
	.string "Strong POKéMON. Weak POKéMON.\p"
	.string "Which is more important?$"

DragonShrine_Text_Passed:
	.string "Hm… I see…\p"
	.string "You care deeply for POKéMON.\p"
	.string "Very commendable.\p"
	.string "That conviction is what is important!\p"
	.string "{PLAYER}, don't lose that belief.\p"
	.string "It will see you through at the POKéMON\n"
	.string "LEAGUE.$"

DragonShrine_Text_Lance:
	.string "CLAIR!\p"
	.string "This child is impeccable, in skill and\n"
	.string "spirit!\p"
	.string "Admit defeat and confer the\n"
	.string "RISINGBADGE!\p"
	.string "…Or must I inform LANCE of this?$"

DragonShrine_Text_Scolds:
	.string "CLAIR…\p"
	.string "Reflect upon what it is that you lack\n"
	.string "and this child has.$"

DragonShrine_Text_ComeAgain:
	.string "Come again, if you so desire.$"

DragonShrine_Text_TakeDratini:
	.string "Hm… Good to see you here.\p"
	.string "Your arrival is most fortunate.\p"
	.string "I have something for you.\p"
	.string "Take this DRATINI as proof that I have\n"
	.string "recognized your worth.$"

DragonShrine_Text_ReceivedDratini:
	.string "{PLAYER} received DRATINI!$"

DragonShrine_Text_PartyFull:
	.string "Hm? Your POKéMON party is full.$"

DragonShrine_Text_Symbolic:
	.string "Dragon POKéMON are symbolic of our\n"
	.string "clan.\p"
	.string "You have shown that you can be\n"
	.string "entrusted with one.$"

DragonShrine_Text_Grandfather:
	.string "CLAIR appears to have learned an\n"
	.string "invaluable lesson from you.\p"
	.string "I thank you as her grandfather.$"

DragonShrine_Text_Wrong1:
	.string "Hah? I didn't quite catch that…$"

DragonShrine_Text_Wrong2:
	.string "What was it you said?$"

DragonShrine_Text_Right:
	.string "Oh, I understand…$"

DragonShrine_Text_Elder2:
	.string "It's been quite some time since a\n"
	.string "trainer has gained our MASTER's rare\l"
	.string "approval.\p"
	.string "In fact, not since Master LANCE.$"

DragonShrine_Text_Elder3:
	.string "You know young Master LANCE?\p"
	.string "He looks so much like our MASTER did in\n"
	.string "his youth.\p"
	.string "It's in their blood.$"

DragonShrine_Text_ClairYouPassed:
	.string "So how did it go?\p"
	.string "I guess there's no point in asking.\p"
	.string "You did fail?\p"
	.string "………………………………\p"
	.string "…What? You passed?$"

DragonShrine_Text_ClairCantBe:
	.string "That can't be!$"

DragonShrine_Text_ClairLying:
	.string "You're lying!\p"
	.string "Even I haven't been approved!$"

DragonShrine_Text_Understand:
	.string "I-I understand…$"

DragonShrine_Text_HereBadge:
	.string "Here, this is the RISINGBADGE…\p"
	.string "Hurry up! Take it!$"

DragonShrine_Text_ReceivedBadge:
	.string "{PLAYER} received RISINGBADGE.$"

DragonShrine_Text_Speechless:
	.string "………………………………$"

@ Project Ditto: NEW LINE for Sasha's review (the level cap after this badge is 89)
DragonShrine_Text_BadgeExplanation:
	.string "RISINGBADGE will enable your POKéMON\n"
	.string "to use ROCK CLIMB.\p"
	.string "Also, POKéMON up to L89 will see you\n"
	.string "as their trainer and obey your every\l"
	.string "command without question.$"

DragonShrine_Text_EarnBadgeFirst:
	.string "ELDER: This shrine is for those who\n"
	.string "have earned BLACKTHORN's BADGE.\p"
	.string "Return when CLAIR has\n"
	.string "acknowledged you.$"

DragonShrine_Text_TakeRockClimb:
	.string "ELDER: So CLAIR has acknowledged\n"
	.string "you. Then this is yours.$"

DragonShrine_Text_ExplainRockClimb:
	.string "ELDER: That HM teaches ROCK CLIMB.\p"
	.string "With it, a POKéMON can scale rocky\n"
	.string "walls that block your way.\p"
	.string "The road to the INDIGO PLATEAU has\n"
	.string "such a wall, I am told.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DragonShrine, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): DragonShrineTakeTestScene, SCENE_DRAGONSHRINE_TAKE_TEST
@ Crystal scene script not ported (story state): DragonShrineNoopScene, SCENE_DRAGONSHRINE_NOOP
@ END ditto:import_crystal_events
