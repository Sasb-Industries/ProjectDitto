
@ ---- Area 2 hand scripts (Project Ditto). Object numbers are Crystal's object order, which the importer keeps.
.set SlowpokeWellB1F_Obj_Rocket1, 1
.set SlowpokeWellB1F_Obj_Rocket2, 2
.set SlowpokeWellB1F_Obj_Rocket3, 3
.set SlowpokeWellB1F_Obj_RocketGirl, 4
.set SlowpokeWellB1F_Obj_Kurt, 7

@ Crystal's TrainerGruntM1: the head grunt. Beating him sends the Rockets away, Kurt thanks the player, and the
@ player wakes up in Kurt's house with a healed party (Crystal's ending of the Slowpoke Well).
SlowpokeWellB1F_TrainerGruntM1::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_1, SlowpokeWellB1F_Text_GruntM1SeenText, SlowpokeWellB1F_Text_GruntM1BeatenText, SlowpokeWellB1F_EventScript_RocketsLeave
	msgbox SlowpokeWellB1F_Text_TrainerGruntM1WhenTalkText, MSGBOX_AUTOCLOSE
	end

SlowpokeWellB1F_EventScript_RocketsLeave::
	msgbox SlowpokeWellB1F_Text_TrainerGruntM1WhenTalkText, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject SlowpokeWellB1F_Obj_Rocket1
	removeobject SlowpokeWellB1F_Obj_Rocket2
	removeobject SlowpokeWellB1F_Obj_Rocket3
	removeobject SlowpokeWellB1F_Obj_RocketGirl
	setflag FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS
	removeobject SlowpokeWellB1F_Obj_Kurt
	setobjectxyperm SlowpokeWellB1F_Obj_Kurt, 11, 6
	addobject SlowpokeWellB1F_Obj_Kurt
	delay 15
	fadescreen FADE_FROM_BLACK
	@ Kurt's walk goes second: `waitmovement 0` waits for the last one started, and his is the long one.
	applymovement OBJ_EVENT_ID_PLAYER, SlowpokeWellB1F_Movement_PlayerFaceRight
	applymovement SlowpokeWellB1F_Obj_Kurt, SlowpokeWellB1F_Movement_KurtVictory
	waitmovement 0
	@ Spoken to from the west, the player stands a tile short of where Crystal has him: Kurt comes round to him.
	call_if_eq VAR_FACING, DIR_EAST, SlowpokeWellB1F_EventScript_KurtComesRound
	msgbox SlowpokeWellB1F_Text_KurtLeaveSlowpokeWellText, MSGBOX_DEFAULT
	closemessage
	@ Crystal's flags for the rescue: the Well is cleared, SILVER waits in Azalea, the Ilex Forest quest starts, the
	@ Slowpokes are home and Kurt is back in his house.
	setflag FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED
	setflag FLAG_JOHTO_HIDE_SLOWPOKE_WELL_KURT
	setflag FLAG_JOHTO_HIDE_SLOWPOKE_WELL_SLOWPOKES
	setvar VAR_JOHTO_A2_AZALEA_SCENE, 1
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 1
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_APPRENTICE
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setflag FLAG_JOHTO_HIDE_CHARCOAL_KILN_FARFETCH_D
	setflag FLAG_JOHTO_HIDE_CHARCOAL_KILN_APPRENTICE
	clearflag FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKES
	clearflag FLAG_JOHTO_HIDE_KURTS_HOUSE_SLOWPOKE
	clearflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	delay 15
	warp MAP_KURTS_HOUSE, 3, 3
	waitstate
	end

SlowpokeWellB1F_EventScript_KurtComesRound::
	applymovement SlowpokeWellB1F_Obj_Kurt, SlowpokeWellB1F_Movement_KurtComesRound
	waitmovement 0
	return

SlowpokeWellB1F_Movement_KurtComesRound:
	walk_left
	walk_up
	face_left
	step_end

SlowpokeWellB1F_Movement_PlayerFaceRight:
	face_right
	step_end

SlowpokeWellB1F_Movement_KurtVictory:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	delay_8
	delay_8
	delay_8
	walk_left
	walk_up
	walk_up
	delay_8
	delay_8
	delay_8
	face_left
	step_end

@ Crystal's SlowpokeWellB1FSlowpokeWithMailScript: offers to read the MAIL.
SlowpokeWellB1F_SlowpokeWithMailScript::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox SlowpokeWellB1F_Text_SlowpokeWellB1FSlowpokeWithMailText, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, SlowpokeWellB1F_SlowpokeWithMailScript_Done
	msgbox SlowpokeWellB1F_Text_SlowpokeWellB1FSlowpokeMailText, MSGBOX_DEFAULT
SlowpokeWellB1F_SlowpokeWithMailScript_Done::
	release
	end

SlowpokeWellB1F_Text_GruntM1SeenText:
	.string "What do you want?\p"
	.string "If you interrupt our work, don't expect\n"
	.string "any mercy!$"

SlowpokeWellB1F_Text_GruntM1BeatenText:
	.string "You did OK today, but wait till next\n"
	.string "time!$"

@ Project Ditto: NEW LINE for Sasha's review
SlowpokeWellB1F_Text_TrainerGruntM1WhenTalkText:
	.string "Think SILPH CO. finished us? We've got\n"
	.string "plenty going on down here.\p"
	.string "Now you can have fun watching us stir\n"
	.string "up trouble!$"

SlowpokeWellB1F_Text_KurtLeaveSlowpokeWellText:
	.string "KURT: Way to go, {PLAYER}!\p"
	.string "TEAM ROCKET has taken off.\p"
	.string "My back's better too. Let's get out of\n"
	.string "here.$"

SlowpokeWellB1F_Text_SlowpokeWellB1FSlowpokeWithMailText:
	.string "A SLOWPOKE with its TAIL cut off…\p"
	.string "Huh? It has MAIL. Read it?$"

SlowpokeWellB1F_Text_SlowpokeWellB1FSlowpokeMailText:
	.string "{PLAYER} read the MAIL.\p"
	.string "Be good and look after the house with\n"
	.string "Grandpa and SLOWPOKE.\p"
	.string "Love, Dad$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SlowpokeWellB1F, translated by tools/ditto/import_crystal_events.py.

SlowpokeWellB1F_MapScripts::
	.byte 0

SlowpokeWellB1F_TrainerGruntM29::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_29, SlowpokeWellB1F_GruntM29SeenText, SlowpokeWellB1F_GruntM29BeatenText
	msgbox SlowpokeWellB1F_GruntM29AfterBattleText, MSGBOX_AUTOCLOSE
	end

SlowpokeWellB1F_TrainerGruntM2::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_2, SlowpokeWellB1F_GruntM2SeenText, SlowpokeWellB1F_GruntM2BeatenText
	msgbox SlowpokeWellB1F_GruntM2AfterBattleText, MSGBOX_AUTOCLOSE
	end

SlowpokeWellB1F_TrainerGruntF1::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_1, SlowpokeWellB1F_GruntF1SeenText, SlowpokeWellB1F_GruntF1BeatenText
	msgbox SlowpokeWellB1F_GruntF1AfterBattleText, MSGBOX_AUTOCLOSE
	end

SlowpokeWellB1F_TaillessSlowpokeScript::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox SlowpokeWellB1F_TaillessSlowpokeText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SlowpokeWellB1F_KurtScript::
	msgbox SlowpokeWellB1F_KurtText, MSGBOX_NPC
	end

SlowpokeWellB1F_SuperPotion::
	finditem ITEM_BIG_PEARL
	end

SlowpokeWellB1F_GruntM29SeenText:
	.string "Darn! I was standing guard up top when\n"
	.string "some old coot yelled at me.\p"
	.string "He startled me so much that I fell down\n"
	.string "here.\p"
	.string "I think I'll vent my anger by taking it\n"
	.string "out on you!$"

SlowpokeWellB1F_GruntM29BeatenText:
	.string "Arrgh! This is NOT my day!$"

SlowpokeWellB1F_GruntM29AfterBattleText:
	.string "Sure, we've been hacking the tails off\n"
	.string "SLOWPOKE and selling them.\p"
	.string "Everything we do is for profit.\p"
	.string "That's right! We're TEAM ROCKET, and\n"
	.string "we'll do anything for money!$"

SlowpokeWellB1F_GruntM2SeenText:
	.string "Quit taking SLOWPOKETAILS?\p"
	.string "If we obeyed you, TEAM ROCKET's rep\n"
	.string "would be ruined!$"

SlowpokeWellB1F_GruntM2BeatenText:
	.string "Just… Too strong…$"

SlowpokeWellB1F_GruntM2AfterBattleText:
	.string "We need the money, but selling\n"
	.string "SLOWPOKETAILS?\p"
	.string "It's tough being a ROCKET GRUNT!$"

SlowpokeWellB1F_GruntF1SeenText:
	.string "Stop taking TAILS?\p"
	.string "Yeah, just try to defeat all of us!$"

SlowpokeWellB1F_GruntF1BeatenText:
	.string "You rotten brat!$"

SlowpokeWellB1F_GruntF1AfterBattleText:
	.string "SLOWPOKETAILS grow back fast!\p"
	.string "What's wrong with selling them?$"

SlowpokeWellB1F_TaillessSlowpokeText:
	.string "A SLOWPOKE with its TAIL cut off…$"

SlowpokeWellB1F_KurtText:
	.string "KURT: Hey there, {PLAYER}!\p"
	.string "The guard up top took off when I\n"
	.string "shouted at him.\p"
	.string "But then I took a tumble down the WELL.\p"
	.string "I slammed down hard on my back, so I\n"
	.string "can't move.\p"
	.string "Rats! If I were fit, my POKéMON would've\n"
	.string "punished them…\p"
	.string "Ah, it can't be helped.\p"
	.string "{PLAYER}, show them how gutsy you are in\n"
	.string "my place!$"
@ END ditto:import_crystal_events
