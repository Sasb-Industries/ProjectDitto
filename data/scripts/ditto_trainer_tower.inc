@ Project Ditto: FireRed's Trainer Tower, translated from pokefirered's data/scripts/trainer_tower.inc
@ and the lobby's script. The work is in src/ditto_trainer_tower.c (special DittoTrainerTower,
@ VAR_0x8004 picks the function).

.equ TTOWER_INIT_FLOOR,     0
.equ TTOWER_SPEECH,         1
.equ TTOWER_BATTLE,         2
.equ TTOWER_START,          3
.equ TTOWER_CLEARED_FLOOR,  4
.equ TTOWER_IS_CLEARED,     5
.equ TTOWER_OWNER_STATE,    6
.equ TTOWER_GIVE_PRIZE,     7
.equ TTOWER_CHECK_TIME,     8
.equ TTOWER_RESUME,         9
.equ TTOWER_SET_LOST,      10
.equ TTOWER_LOST,          11
.equ TTOWER_TIME,          12
.equ TTOWER_SHOW_BOARD,    13
.equ TTOWER_CLOSE_BOARD,   14
.equ TTOWER_DOUBLES,       15
.equ TTOWER_MUSIC,         16
.equ TTOWER_BEAT,          17
.equ TTOWER_ACTIVE,        18
.equ TTOWER_END,           19

	.macro ttower func:req
	setvar VAR_0x8004, \func
	special DittoTrainerTower
	.endm

@ ---- The floors and the roof ----

DittoTower_OnResume::
	setvar VAR_TEMP_2, 0
	ttower TTOWER_RESUME
	end

@ FLAG_TEMP_2 doubles 1, _3 singles, _4 knockout, _5 doubles 2, _6 owner.
@ VAR_TEMP_E and _F disable the singles and doubles triggers.
DittoTower_OnTransition::
	ttower TTOWER_INIT_FLOOR
	switch VAR_RESULT
	case 0, DittoTower_EventScript_SetSingles
	case 1, DittoTower_EventScript_SetDoubles
	case 2, DittoTower_EventScript_SetKnockout
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	setflag FLAG_TEMP_6
	setvar VAR_TEMP_E, 1
	setvar VAR_TEMP_F, 1
	end

DittoTower_EventScript_SetSingles:
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	setvar VAR_TEMP_F, 1
	setobjectxyperm LOCALID_TOWER_TRAINER_SINGLES, 15, 13
	setobjectmovementtype LOCALID_TOWER_TRAINER_SINGLES, MOVEMENT_TYPE_FACE_LEFT
	goto DittoTower_EventScript_HideOwner

DittoTower_EventScript_SetDoubles:
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	setvar VAR_TEMP_E, 1
	ttower TTOWER_IS_CLEARED
	goto_if_eq VAR_RESULT, TRUE, DittoTower_EventScript_SetDoublesBeaten
	setobjectxyperm LOCALID_TOWER_TRAINER_DOUBLES1, 10, 12
	setobjectmovementtype LOCALID_TOWER_TRAINER_DOUBLES1, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_TOWER_TRAINER_DOUBLES2, 10, 13
	setobjectmovementtype LOCALID_TOWER_TRAINER_DOUBLES2, MOVEMENT_TYPE_FACE_LEFT
	goto DittoTower_EventScript_HideOwner

DittoTower_EventScript_SetDoublesBeaten:
	setobjectxyperm LOCALID_TOWER_TRAINER_DOUBLES1, 10, 12
	setobjectmovementtype LOCALID_TOWER_TRAINER_DOUBLES1, MOVEMENT_TYPE_FACE_DOWN
	setobjectxyperm LOCALID_TOWER_TRAINER_DOUBLES2, 11, 12
	setobjectmovementtype LOCALID_TOWER_TRAINER_DOUBLES2, MOVEMENT_TYPE_FACE_DOWN
	goto DittoTower_EventScript_HideOwner

@ A knockout floor's three: trainer 0 is the KNOCKOUT object, 1 DOUBLES1, 2 SINGLES.
DittoTower_EventScript_SetKnockout:
	setflag FLAG_TEMP_5
	setvar VAR_TEMP_F, 1
	setobjectxyperm LOCALID_TOWER_TRAINER_DOUBLES1, 10, 10
	setobjectmovementtype LOCALID_TOWER_TRAINER_DOUBLES1, MOVEMENT_TYPE_FACE_DOWN
	setobjectxyperm LOCALID_TOWER_TRAINER_SINGLES, 14, 13
	setobjectmovementtype LOCALID_TOWER_TRAINER_SINGLES, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_TOWER_TRAINER_KNOCKOUT, 10, 16
	setobjectmovementtype LOCALID_TOWER_TRAINER_KNOCKOUT, MOVEMENT_TYPE_FACE_UP
DittoTower_EventScript_HideOwner:
	setflag FLAG_TEMP_6
	end

DittoTower_OnFrame::
	map_script_2 VAR_TEMP_2, 0, DittoTower_EventScript_EnterFloor
	.2byte 0

DittoTower_EventScript_EnterFloor:
	setvar VAR_TEMP_2, 1
	ttower TTOWER_IS_CLEARED
	goto_if_eq VAR_RESULT, FALSE, DittoTower_EventScript_End
	setvar VAR_TEMP_E, 1
	setvar VAR_TEMP_F, 1
DittoTower_EventScript_End:
	end

@ ---- Battles ----

DittoTower_EventScript_SinglesTrigger::
	lockall
	ttower TTOWER_INIT_FLOOR
	switch VAR_RESULT
	case 0, DittoTower_EventScript_SingleBattle
	case 2, DittoTower_EventScript_KnockoutStart
	releaseall
	end

DittoTower_EventScript_SingleBattle:
	setvar VAR_TEMP_E, 1
	ttower TTOWER_MUSIC
	applymovement LOCALID_TOWER_TRAINER_SINGLES, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_SINGLES, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_SINGLES, DittoTower_Movement_SingleApproach
	waitmovement 0
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 0
	ttower TTOWER_SPEECH
	msgbox gStringVar4
	closemessage
	setvar VAR_0x8004, TTOWER_BATTLE
	special DittoTrainerTower
	waitstate
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, DittoTower_EventScript_Lost
	ttower TTOWER_CLEARED_FLOOR
	releaseall
	end

DittoTower_EventScript_DoubleTriggerTop::
	lockall
	setvar VAR_TEMP_3, 0
	ttower TTOWER_DOUBLES
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DittoTower_EventScript_NeedTwo
	ttower TTOWER_MUSIC
	applymovement LOCALID_TOWER_TRAINER_DOUBLES1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_DOUBLES1, Common_Movement_Delay48
	waitmovement 0
	goto DittoTower_EventScript_DoubleBattle

DittoTower_EventScript_DoubleTriggerBottom::
	lockall
	setvar VAR_TEMP_3, 1
	ttower TTOWER_DOUBLES
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DittoTower_EventScript_NeedTwo
	ttower TTOWER_MUSIC
	applymovement LOCALID_TOWER_TRAINER_DOUBLES2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_DOUBLES2, Common_Movement_Delay48
	waitmovement 0
DittoTower_EventScript_DoubleBattle:
	setvar VAR_TEMP_F, 1
	@ The one in front of the player speaks first, then the partner.
	copyvar VAR_0x8006, VAR_TEMP_3
	setvar VAR_0x8005, 0
	ttower TTOWER_SPEECH
	msgbox gStringVar4
	setvar VAR_0x8006, 1
	subvar VAR_0x8006, VAR_TEMP_3
	setvar VAR_0x8005, 0
	ttower TTOWER_SPEECH
	msgbox gStringVar4
	closemessage
	setvar VAR_0x8004, TTOWER_BATTLE
	special DittoTrainerTower
	waitstate
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, DittoTower_EventScript_Lost
	applymovement LOCALID_TOWER_TRAINER_DOUBLES2, DittoTower_Movement_Doubles2Aside
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_DOUBLES1, DittoTower_Movement_FaceDown
	waitmovement 0
	ttower TTOWER_CLEARED_FLOOR
	releaseall
	end

DittoTower_EventScript_NeedTwo:
	playse SE_DING_DONG
	msgbox DittoTower_Text_NeedTwoMons
	closemessage
	applymovement LOCALID_PLAYER, DittoTower_Movement_PushBack
	waitmovement 0
	releaseall
	end

DittoTower_EventScript_KnockoutStart:
	setvar VAR_TEMP_E, 1
	setvar VAR_TEMP_1, 0
	ttower TTOWER_MUSIC
	applymovement LOCALID_TOWER_TRAINER_KNOCKOUT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_KNOCKOUT, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_KNOCKOUT, DittoTower_Movement_BottomApproach
	waitmovement 0
	call DittoTower_EventScript_KnockoutBattle
	setvar VAR_TEMP_1, 1
	ttower TTOWER_MUSIC
	applymovement LOCALID_TOWER_TRAINER_DOUBLES1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_DOUBLES1, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_DOUBLES1, DittoTower_Movement_TopApproach
	waitmovement 0
	call DittoTower_EventScript_KnockoutBattle
	setvar VAR_TEMP_1, 2
	ttower TTOWER_MUSIC
	applymovement LOCALID_TOWER_TRAINER_SINGLES, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_SINGLES, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_TOWER_TRAINER_SINGLES, DittoTower_Movement_RightApproach
	waitmovement 0
	call DittoTower_EventScript_KnockoutBattle
	applymovement LOCALID_TOWER_TRAINER_SINGLES, DittoTower_Movement_LastAside
	waitmovement 0
	ttower TTOWER_CLEARED_FLOOR
	releaseall
	end

DittoTower_EventScript_KnockoutBattle:
	copyvar VAR_0x8006, VAR_TEMP_1
	setvar VAR_0x8005, 0
	ttower TTOWER_SPEECH
	msgbox gStringVar4
	closemessage
	setvar VAR_0x8004, TTOWER_BATTLE
	special DittoTrainerTower
	waitstate
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, DittoTower_EventScript_Lost
	return

DittoTower_EventScript_Lost:
	special HealPlayerParty
	ttower TTOWER_SET_LOST
	warp MAP_TRAINER_TOWER_LOBBY, 9, 7
	waitstate
	releaseall
	end

DittoTower_Movement_SingleApproach:
	walk_left
DittoTower_Movement_RightApproach:
	walk_left
	walk_left
DittoTower_Movement_PushBack:
	walk_left
	step_end

DittoTower_Movement_BottomApproach:
	walk_up
	walk_up
	step_end

DittoTower_Movement_TopApproach:
	walk_down
	walk_down
	step_end

DittoTower_Movement_Doubles2Aside:
	walk_right
DittoTower_Movement_LastAside:
	walk_up
DittoTower_Movement_FaceDown:
	face_down
	step_end

@ ---- After a battle ----

DittoTower_EventScript_DoublesTrainer1::
	ttower TTOWER_INIT_FLOOR
	setvar VAR_0x8006, 0
	goto_if_ne VAR_RESULT, 2, DittoTower_EventScript_PostBattle
	setvar VAR_0x8006, 1
	goto DittoTower_EventScript_PostBattle

DittoTower_EventScript_SinglesTrainer::
	ttower TTOWER_INIT_FLOOR
	setvar VAR_0x8006, 0
	goto_if_ne VAR_RESULT, 2, DittoTower_EventScript_PostBattle
	setvar VAR_0x8006, 2
	goto DittoTower_EventScript_PostBattle

DittoTower_EventScript_KnockoutTrainer::
	setvar VAR_0x8006, 0
	goto DittoTower_EventScript_PostBattle

DittoTower_EventScript_DoublesTrainer2::
	setvar VAR_0x8006, 1
DittoTower_EventScript_PostBattle:
	setvar VAR_0x8005, 3
	ttower TTOWER_SPEECH
	lock
	faceplayer
	msgbox gStringVar4
	release
	end

@ ---- The owner on the roof ----

DittoTower_EventScript_Owner::
	lock
	faceplayer
	ttower TTOWER_OWNER_STATE
	switch VAR_RESULT
	case 0, DittoTower_EventScript_OwnerArrived
	case 1, DittoTower_EventScript_OwnerPrize
	goto DittoTower_EventScript_OwnerEnd

DittoTower_EventScript_OwnerArrived:
	msgbox TrainerTower_Roof_Text_ImOwner
DittoTower_EventScript_OwnerPrize:
	ttower TTOWER_GIVE_PRIZE
	switch VAR_RESULT
	case 0, DittoTower_EventScript_ReceivePrize
	case 1, DittoTower_EventScript_NoRoom
	goto DittoTower_EventScript_OwnerTime

DittoTower_EventScript_ReceivePrize:
	msgbox TrainerTower_Roof_Text_ThisIsForYou
	playfanfare MUS_LEVEL_UP
	message DittoTower_Text_ObtainedPrize
	waitfanfare
	waitmessage
	waitbuttonpress
	goto DittoTower_EventScript_OwnerTime

DittoTower_EventScript_NoRoom:
	msgbox TrainerTower_Roof_Text_ThisIsForYou
	msgbox gText_TooBadBagIsFull

DittoTower_EventScript_OwnerTime:
	ttower TTOWER_CHECK_TIME
	switch VAR_RESULT
	case 0, DittoTower_EventScript_NewRecord
	case 1, DittoTower_EventScript_NoRecord
	goto DittoTower_EventScript_OwnerEnd

DittoTower_EventScript_NewRecord:
	msgbox TrainerTower_Roof_Text_RecordTime
	goto DittoTower_EventScript_OwnerEnd

DittoTower_EventScript_NoRecord:
	msgbox TrainerTower_Roof_Text_SweetTime
DittoTower_EventScript_OwnerEnd:
	msgbox TrainerTower_Roof_Text_BetterTime
	release
	end

DittoTower_EventScript_ShowTime::
	lockall
	ttower TTOWER_TIME
	msgbox DittoTower_Text_Time
	releaseall
	end

@ ---- The lobby ----

DittoTower_Lobby_OnResume::
	ttower TTOWER_RESUME
	end

@ VAR_TEMP_1 is 1 while a climb is on: it keeps the counter's welcome from repeating.
DittoTower_Lobby_OnTransition::
	ttower TTOWER_ACTIVE
	copyvar VAR_TEMP_1, VAR_RESULT
	end

DittoTower_Lobby_OnFrame::
	map_script_2 VAR_TEMP_0, 0, DittoTower_Lobby_EventScript_Enter
	.2byte 0

DittoTower_Lobby_EventScript_Enter:
	setvar VAR_TEMP_0, 1
	ttower TTOWER_LOST
	goto_if_eq VAR_RESULT, FALSE, DittoTower_EventScript_End
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_PLAYER, DittoTower_Movement_FaceRight
	waitmovement 0
	msgbox TrainerTower_Lobby_Text_TooBad
	closemessage
	applymovement LOCALID_PLAYER, DittoTower_Movement_WalkDown
	waitmovement 0
	releaseall
	end

DittoTower_Lobby_EventScript_Welcome::
	lockall
	applymovement LOCALID_PLAYER, DittoTower_Movement_FaceRight
	waitmovement 0
	msgbox TrainerTower_Lobby_Text_Welcome
	msgbox TrainerTower_Lobby_Text_UpToEighthFloor
DittoTower_Lobby_EventScript_Ask:
	message TrainerTower_Lobby_Text_LikeToChallenge
	waitmessage
	multichoice 17, 6, MULTI_YESNOINFO, FALSE
	switch VAR_RESULT
	case 0, DittoTower_Lobby_EventScript_Choose
	case 2, DittoTower_Lobby_EventScript_Info
	goto DittoTower_Lobby_EventScript_Decline

DittoTower_Lobby_EventScript_Info:
	msgbox TrainerTower_Lobby_Text_Explain
	goto DittoTower_Lobby_EventScript_Ask

DittoTower_Lobby_EventScript_Choose:
	multichoice 17, 1, MULTI_DITTO_TOWER_MODE, FALSE
	switch VAR_RESULT
	case 0, DittoTower_Lobby_EventScript_Begin
	case 1, DittoTower_Lobby_EventScript_Begin
	case 2, DittoTower_Lobby_EventScript_Begin
	case 3, DittoTower_Lobby_EventScript_Begin
	goto DittoTower_Lobby_EventScript_Decline

DittoTower_Lobby_EventScript_Begin:
	copyvar VAR_0x8005, VAR_RESULT
	special HealPlayerParty
	msgbox TrainerTower_Lobby_Text_GetSetGo
	closemessage
	ttower TTOWER_START
	setvar VAR_TEMP_1, 1
	releaseall
	end

DittoTower_Lobby_EventScript_Decline:
	msgbox TrainerTower_Lobby_Text_VisitAgain
	closemessage
	applymovement LOCALID_PLAYER, DittoTower_Movement_WalkDown
	waitmovement 0
	releaseall
	end

DittoTower_Movement_FaceRight:
	face_right
	step_end

DittoTower_Movement_WalkDown:
	walk_down
	step_end

DittoTower_Lobby_EventScript_Receptionist::
	lock
	faceplayer
	ttower TTOWER_BEAT
	goto_if_eq VAR_RESULT, TRUE, DittoTower_Lobby_EventScript_Thanks
	msgbox TrainerTower_Lobby_Text_GiveItYourBest
	release
	end

DittoTower_Lobby_EventScript_Thanks:
	msgbox TrainerTower_Lobby_Text_Thanks
	release
	end

DittoTower_Lobby_EventScript_Records::
	lockall
	ttower TTOWER_SHOW_BOARD
	waitbuttonpress
	ttower TTOWER_CLOSE_BOARD
	releaseall
	end

@ ---- Text (FireRed's, without the e-Reader's) ----

TrainerTower_Lobby_Text_Welcome:
	.string "Hello!\p"
	.string "Welcome to TRAINER TOWER where\n"
	.string "TRAINERS gather from all over!$"

TrainerTower_Lobby_Text_UpToEighthFloor:
	.string "TRAINERS are awaiting your\n"
	.string "challenge up to the eighth floor.$"

TrainerTower_Lobby_Text_LikeToChallenge:
	.string "Would you like to challenge the\n"
	.string "waiting TRAINERS?$"

TrainerTower_Lobby_Text_GetSetGo:
	.string "Okay, I'll get the clock started,\n"
	.string "so give it everything you have.\p"
	.string "On your marks…\p"
	.string "Get set…\p"
	.string "Go!$"

TrainerTower_Lobby_Text_VisitAgain:
	.string "Please do visit us again!$"

TrainerTower_Lobby_Text_TooBad:
	.string "That was too bad.\p"
	.string "I think you put in a tremendous\n"
	.string "effort in your battling.\p"
	.string "Please come back and try again!$"

TrainerTower_Lobby_Text_GiveItYourBest:
	.string "I hope you give it your best.$"

TrainerTower_Lobby_Text_Thanks:
	.string "Thank you for competing!$"

TrainerTower_Lobby_Text_Explain:
	.string "Here at TRAINER TOWER, there is an\n"
	.string "event called TIME ATTACK.\p"
	.string "You will be timed on how quickly\n"
	.string "you can get from the reception\l"
	.string "counter to the OWNER on the roof.\p"
	.string "The best times will be recorded on\n"
	.string "the Time Board.\p"
	.string "Try competing with friends to see\n"
	.string "who can beat it the fastest.\p"
	.string "You will not earn any EXP. Points\n"
	.string "or money by beating TRAINERS here.$"

TrainerTower_Roof_Text_ImOwner:
	.string "Hello…\p"
	.string "I am the owner of this TOWER…\p"
	.string "How the sky soars above this\n"
	.string "rooftop…\p"
	.string "The caress of the winds up here…\p"
	.string "It's all so perfect…\p"
	.string "The way you battled…\n"
	.string "It, too, was perfection…$"

TrainerTower_Roof_Text_ThisIsForYou:
	.string "This is for you…$"

TrainerTower_Roof_Text_RecordTime:
	.string "Oh!\n"
	.string "Stupendous!\p"
	.string "It's marvelous how you've come up\n"
	.string "here so quickly.\p"
	.string "The fact is, you've done it in\n"
	.string "record time…\p"
	.string "I'll have your record posted at\n"
	.string "the reception counter.$"

TrainerTower_Roof_Text_SweetTime:
	.string "You seem to have taken your sweet\n"
	.string "time getting here…$"

TrainerTower_Roof_Text_BetterTime:
	.string "What I would like to see is a\n"
	.string "better time out of you…\p"
	.string "I'm counting on you.\p"
	.string "Until then, farewell…$"

@ Project Ditto: NEW LINE for Sasha's review
DittoTower_Text_ObtainedPrize:
	.string "{PLAYER} obtained the\n"
	.string "{STR_VAR_2}!$"

DittoTower_Text_NeedTwoMons:
	.string "This is a two-on-two battle.\p"
	.string "You may not battle unless you have\n"
	.string "at least two POKéMON.$"

DittoTower_Text_Time:
	.string "{STR_VAR_1} min. {STR_VAR_2}.{STR_VAR_3} sec.$"
