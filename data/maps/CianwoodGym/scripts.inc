@ Project Ditto: Cianwood Gym, hand-scripted from Crystal (johto_scripting.md, area 5).
@ Chuck smashes a boulder, then fights for real (TRAINER_JOHTO_CHUCK1): STORMBADGE and TM53 DynamicPunch.
@ Winning marks the gym's four black belts defeated, as Crystal does.

CianwoodGym_EventScript_Chuck::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_5_GET, CianwoodGym_AfterBattle
	msgbox CianwoodGym_Text_ChuckIntro1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CIANWOOD_GYM_CHUCK, CianwoodGym_Movement_FaceRight
	waitmovement 0
	msgbox CianwoodGym_Text_ChuckIntro2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	removeobject LOCALID_CIANWOOD_GYM_BOULDER
	delay 30
	applymovement LOCALID_CIANWOOD_GYM_CHUCK, CianwoodGym_Movement_FacePlayer
	waitmovement 0
	msgbox CianwoodGym_Text_ChuckIntro3, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_CHUCK1, CianwoodGym_Text_ChuckLoss
	message CianwoodGym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_5_GET
CianwoodGym_AfterBattle::
	goto_if_set FLAG_JOHTO_STORY_GOT_TM53_DYNAMICPUNCH, CianwoodGym_GotTM
	settrainerflag TRAINER_JOHTO_BLACKBELT_T_YOSHI
	settrainerflag TRAINER_JOHTO_BLACKBELT_T_LAO
	settrainerflag TRAINER_JOHTO_BLACKBELT_T_NOB
	settrainerflag TRAINER_JOHTO_BLACKBELT_T_LUNG
	msgbox CianwoodGym_Text_ExplainBadge, MSGBOX_DEFAULT
	checkitemspace ITEM_TM53
	goto_if_eq VAR_RESULT, FALSE, CianwoodGym_NoRoomForTM
	giveitem ITEM_TM53
	setflag FLAG_JOHTO_STORY_GOT_TM53_DYNAMICPUNCH
	msgbox CianwoodGym_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

CianwoodGym_GotTM::
	msgbox CianwoodGym_Text_ChuckAfter, MSGBOX_DEFAULT
	release
	end

CianwoodGym_NoRoomForTM::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

CianwoodGym_Statue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_5_GET, CianwoodGym_StatueWon
	msgbox CianwoodGym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

CianwoodGym_StatueWon::
	msgbox CianwoodGym_Text_StatueWon, MSGBOX_DEFAULT
	releaseall
	end

CianwoodGym_Movement_FaceRight:
	face_right
	step_end

CianwoodGym_Movement_FacePlayer:
	face_player
	step_end

CianwoodGym_Text_ReceivedBadge:
	.string "{PLAYER} received the STORMBADGE.$"

CianwoodGym_Text_Statue:
	.string "CIANWOOD CITY POKéMON GYM$"

CianwoodGym_Text_StatueWon:
	.string "CIANWOOD CITY POKéMON GYM\p"
	.string "LEADER: CHUCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{PLAYER}$"

CianwoodGym_Text_ChuckIntro1:
	.string "WAHAHAH!\p"
	.string "So you've come this far!\p"
	.string "Let me tell you, I'm tough!\p"
	.string "My POKéMON will crush stones and\n"
	.string "shatter bones!\p"
	.string "Watch this!$"

CianwoodGym_Text_ChuckIntro2:
	.string "CHUCK: Urggh! …\p"
	.string "Oooarrgh!$"

CianwoodGym_Text_ChuckIntro3:
	.string "There! Scared now, are you?\p"
	.string "What? It has nothing to do with\n"
	.string "POKéMON? That's true!\p"
	.string "Come on. We shall do battle!$"

CianwoodGym_Text_ChuckLoss:
	.string "Wha? Huh? I lost?\p"
	.string "How about that! You're worthy of\n"
	.string "STORMBADGE!$"

CianwoodGym_Text_ExplainBadge:
	.string "STORMBADGE makes all POKéMON up to L70\n"
	.string "obey, even traded ones.\p"
	.string "It also lets your POKéMON use FLY when\n"
	.string "you're not in a battle.\p"
	.string "Here, take this too!$"

CianwoodGym_Text_ExplainTM:
	.string "That is DYNAMIC-PUNCH.\p"
	.string "It doesn't always hit, but when it does,\n"
	.string "it causes confusion!$"

CianwoodGym_Text_ChuckAfter:
	.string "WAHAHAH! I enjoyed battling you!\p"
	.string "But a loss is a loss!\p"
	.string "From now on, I'm going to train 24 hours\n"
	.string "a day!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodGym, translated by tools/ditto/import_crystal_events.py.

CianwoodGym_MapScripts::
	.byte 0

CianwoodGym_TrainerBlackbeltYoshi::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_YOSHI, CianwoodGym_BlackbeltYoshiSeenText, CianwoodGym_BlackbeltYoshiBeatenText
	msgbox CianwoodGym_BlackbeltYoshiAfterText, MSGBOX_AUTOCLOSE
	end

CianwoodGym_TrainerBlackbeltLao::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_LAO, CianwoodGym_BlackbeltLaoSeenText, CianwoodGym_BlackbeltLaoBeatenText
	msgbox CianwoodGym_BlackbeltLaoAfterText, MSGBOX_AUTOCLOSE
	end

CianwoodGym_TrainerBlackbeltNob::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_NOB, CianwoodGym_BlackbeltNobSeenText, CianwoodGym_BlackbeltNobBeatenText
	msgbox CianwoodGym_BlackbeltNobAfterText, MSGBOX_AUTOCLOSE
	end

CianwoodGym_TrainerBlackbeltLung::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_LUNG, CianwoodGym_BlackbeltLungSeenText, CianwoodGym_BlackbeltLungBeatenText
	msgbox CianwoodGym_BlackbeltLungAfterText, MSGBOX_AUTOCLOSE
	end

CianwoodGym_BlackbeltYoshiSeenText:
	.string "My POKéMON and I are bound together by\n"
	.string "friendship.\p"
	.string "Our bond will never be broken!$"

CianwoodGym_BlackbeltYoshiBeatenText:
	.string "This isn't real!$"

CianwoodGym_BlackbeltYoshiAfterText:
	.string "You seem to have a strong bond with\n"
	.string "your POKéMON too!$"

CianwoodGym_BlackbeltLaoSeenText:
	.string "We martial artists fear nothing!$"

CianwoodGym_BlackbeltLaoBeatenText:
	.string "That's shocking!$"

CianwoodGym_BlackbeltLaoAfterText:
	.string "Fighting POKéMON are afraid of\n"
	.string "psychics…$"

CianwoodGym_BlackbeltNobSeenText:
	.string "Words are useless. Let your fists do\n"
	.string "the talking!$"

CianwoodGym_BlackbeltNobBeatenText:
	.string "…$"

CianwoodGym_BlackbeltNobAfterText:
	.string "I lost! I'm speechless!$"

CianwoodGym_BlackbeltLungSeenText:
	.string "My raging fists will shatter your\n"
	.string "POKéMON!$"

CianwoodGym_BlackbeltLungBeatenText:
	.string "I got shattered!$"

CianwoodGym_BlackbeltLungAfterText:
	.string "My POKéMON lost… My… my pride is\n"
	.string "shattered…$"
@ END ditto:import_crystal_events
