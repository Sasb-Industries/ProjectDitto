
@ Hand scripts (Project Ditto, Johto area 6). Crystal's TeamRocketBaseB2F.asm. Local ids: 1 grunt with
@ the executive, 2 executive, 3 Lance, 4 Dragonite (a stand-in sprite), 5-7 the Electrodes that fight,
@ 8-10 their idle twins, 11-13 grunts. VAR_JOHTO_A6_B2F_SCENE: 0 Lance heals, 1 executive, 2 Electrodes, 3 done.
TeamRocketBaseB2F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TeamRocketBaseB2F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TeamRocketBaseB2F_OnFrame
	.byte 0

TeamRocketBaseB2F_OnFrame:
	.2byte 0

TeamRocketBaseB2F_OnLoad::
	goto_if_set FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN, TeamRocketBaseB2F_OpenDoorTiles
	end

TeamRocketBaseB2F_OpenDoorTiles::
	setmetatile 14, 12, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 15, 12, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 14, 13, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 15, 13, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	end

TeamRocketBaseB2F_ObjectEvent::
	end

TeamRocketBaseB2F_LanceHealsScript1::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	goto TeamRocketBaseB2F_LanceHealsCommon

TeamRocketBaseB2F_LanceHealsScript2::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	applymovement 3, Common_Movement_FaceLeft
	waitmovement 0
TeamRocketBaseB2F_LanceHealsCommon::
	msgbox TeamRocketBaseB2F_Text_LanceHealsText1, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_WHITE
	playse SE_USE_ITEM
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	msgbox TeamRocketBaseB2F_Text_LanceHealsText2, MSGBOX_DEFAULT
	setvar VAR_JOHTO_A6_B2F_SCENE, 1
	setflag FLAG_JOHTO_A6_LANCE_HEALED_PLAYER
	applymovement 3, TeamRocketBaseB2F_Movement_LanceLeavesAfterHeal
	waitmovement 0
	removeobject 3
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_LANCE
	releaseall
	end

@ The executive. Right (15,11) stands the Rockets at (21,16), as in Crystal. The Dragonite and Lance
@ start three steps farther left than in Crystal (off this screen), so they are not seen to appear.
TeamRocketBaseB2F_BossLeft::
	lockall
	setobjectxyperm 4, 6, 13
	setobjectxyperm 3, 6, 13
	goto TeamRocketBaseB2F_BossScript

TeamRocketBaseB2F_BossRight::
	lockall
	setobjectxyperm 2, 21, 16
	setobjectxyperm 1, 21, 16
	setobjectxyperm 4, 7, 13
	setobjectxyperm 3, 7, 13
	goto TeamRocketBaseB2F_BossScript

TeamRocketBaseB2F_BossScript::
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_EXECUTIVE
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_GRUNT_WITH_EXECUTIVE
	addobject 2
	addobject 1
	msgbox TeamRocketBaseB2F_Text_ExecutiveFHoldIt, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_Movement_PlayerApproachesBossF
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement 2, TeamRocketBaseB2F_Movement_BossFApproachesPlayer
	waitmovement 0 @ as in Crystal, her grunt sets off when she has arrived
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement 1, TeamRocketBaseB2F_Movement_GruntApproachesPlayer
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_BossFThrash, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
	applymovement 2, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_DRAGONITE
	addobject 4
	applymovement 4, TeamRocketBaseB2F_Movement_DragoniteAttacks
	waitmovement 0
	applymovement 2, TeamRocketBaseB2F_Movement_BossFHit
	waitmovement 0
	applymovement 1, TeamRocketBaseB2F_Movement_GruntProtectsBossF
	waitmovement 0
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_LANCE
	addobject 3
	applymovement 3, TeamRocketBaseB2F_Movement_LanceApproachesBossF
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_LanceShareFun, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	applymovement 2, TeamRocketBaseB2F_Movement_BossFFacesPlayer
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_BossDontMeddle, MSGBOX_DEFAULT
	closemessage
	applymovement 1, TeamRocketBaseB2F_Movement_GruntBattlesLance
	waitmovement 0
	applymovement 2, TeamRocketBaseB2F_Movement_BossFBattlesPlayer
	waitmovement 0
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_JOHTO_EXECUTIVEF_2, TeamRocketBaseB2F_Text_BossWin
	removeobject 4
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_DRAGONITE
	msgbox TeamRocketBaseB2F_Text_BossRetreat, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 1
	removeobject 2
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_EXECUTIVE
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_GRUNT_WITH_EXECUTIVE
	removeobject 11
	removeobject 12
	removeobject 13
	delay 15
	fadescreen FADE_FROM_BLACK
	setvar VAR_JOHTO_A6_B2F_SCENE, 2
	applymovement 3, Common_Movement_FaceDown
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_LancePostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement 3, TeamRocketBaseB2F_Movement_LanceChecksPlayer
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_LancePowerOff, MSGBOX_DEFAULT
	closemessage
	@ Crystal's follow: the player walks up behind him, a frame later so each tile is free
	applymovement 3, TeamRocketBaseB2F_Movement_LanceApproachesMachine
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_Movement_PlayerFollowsLance
	waitmovement 0
	applymovement 3, TeamRocketBaseB2F_Movement_LancePaces
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_LanceElectrodeFaint, MSGBOX_DEFAULT
	closemessage
	applymovement 3, TeamRocketBaseB2F_Movement_LanceApproachesElectrodes
	waitmovement 0
	removeobject 3
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_LANCE
	releaseall
	end

TeamRocketBaseB2F_CantLeaveScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_Movement_PlayerCantLeaveElectrodes
	waitmovement 0
	releaseall
	end

TeamRocketBaseB2F_LancesSideScript::
	lockall
	msgbox TeamRocketBaseB2F_Text_LancesSide, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_Movement_PlayerCantGoRight
	waitmovement 0
	releaseall
	end

@ The three Electrodes are static encounters at Lv 65 (a multiple of 5; Pryce stage, wild band 64-67).
@ Each hides its twin (ids 8-10) too. Winning or catching all three ends the scene.
TeamRocketBaseB2F_RocketElectrode1::
	lock
	setvar VAR_0x8005, 1
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ELECTRODE, 65
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, TeamRocketBaseB2F_ElectrodeEnd
	removeobject 5
	removeobject 8
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_1
	goto TeamRocketBaseB2F_ElectrodeCheckAll

TeamRocketBaseB2F_RocketElectrode2::
	lock
	setvar VAR_0x8005, 2
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ELECTRODE, 65
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, TeamRocketBaseB2F_ElectrodeEnd
	removeobject 6
	removeobject 9
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_2
	goto TeamRocketBaseB2F_ElectrodeCheckAll

TeamRocketBaseB2F_RocketElectrode3::
	lock
	setvar VAR_0x8005, 3
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ELECTRODE, 65
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, TeamRocketBaseB2F_ElectrodeEnd
	removeobject 7
	removeobject 10
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_3
	goto TeamRocketBaseB2F_ElectrodeCheckAll

TeamRocketBaseB2F_ElectrodeEnd::
	release
	end

TeamRocketBaseB2F_ElectrodeCheckAll::
	goto_if_unset FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_1, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_unset FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_2, TeamRocketBaseB2F_ElectrodeEnd
	goto_if_unset FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_3, TeamRocketBaseB2F_ElectrodeEnd
	lockall
	playbgm MUS_GSC_ROCKET_HIDEOUT, FALSE
	@ Crystal walks the player from the last Electrode back to the room's door side
	call_if_eq VAR_0x8005, 1, TeamRocketBaseB2F_PlayerLeavesElectrode1
	call_if_eq VAR_0x8005, 2, TeamRocketBaseB2F_PlayerLeavesElectrode2
	call_if_eq VAR_0x8005, 3, TeamRocketBaseB2F_PlayerLeavesElectrode3
	waitmovement 0
	setobjectxyperm 3, 18, 6
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_LANCE
	addobject 3
	applymovement 3, TeamRocketBaseB2F_Movement_LanceLeavesElectrodes
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_LanceElectrodeDone, MSGBOX_DEFAULT
	call TeamRocketBaseB2F_GiveHM09
	msgbox TeamRocketBaseB2F_Text_LanceWhirlpool, MSGBOX_DEFAULT
	closemessage
	applymovement 3, Common_Movement_FaceDown
	waitmovement 0
	msgbox TeamRocketBaseB2F_Text_LanceMonMaster, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	applymovement 3, TeamRocketBaseB2F_Movement_LanceLeavesBase
	waitmovement 0
	removeobject 3
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_LANCE
	setflag FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED
	setflag FLAG_JOHTO_STORY_ROCKET_TAKEOVER
	setflag FLAG_JOHTO_HIDE_ROUTE_43_GATE_ROCKETS
	setflag FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM
	clearflag FLAG_JOHTO_HIDE_LAKE_OF_RAGE_CIVILIANS
	setflag FLAG_JOHTO_A6_CAMERAS_OFF
	setflag FLAG_JOHTO_A6_CAMERA_1
	setflag FLAG_JOHTO_A6_CAMERA_2
	setflag FLAG_JOHTO_A6_CAMERA_3
	setflag FLAG_JOHTO_A6_CAMERA_4
	setflag FLAG_JOHTO_A6_CAMERA_5
	setvar VAR_JOHTO_A6_B2F_SCENE, 3
	releaseall
	end

TeamRocketBaseB2F_PlayerLeavesElectrode1::
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_Movement_PlayerLeavesElectrode1
	return

TeamRocketBaseB2F_PlayerLeavesElectrode2::
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_Movement_PlayerLeavesElectrode2
	return

TeamRocketBaseB2F_PlayerLeavesElectrode3::
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_Movement_PlayerLeavesElectrode3
	return

TeamRocketBaseB2F_Movement_PlayerLeavesElectrode1:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_Movement_PlayerLeavesElectrode2:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_Movement_PlayerLeavesElectrode3:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ HM09 Whirlpool, from Lance. The bag-and-PC check and FLAG_DITTO_RECEIVED_HM09 are as for the
@ Kanto HM givers: a player who already holds HM09 is not given a second.
TeamRocketBaseB2F_GiveHM09::
	checkitem ITEM_HM09
	goto_if_eq VAR_RESULT, TRUE, TeamRocketBaseB2F_HM09Held
	checkpcitem ITEM_HM09
	goto_if_eq VAR_RESULT, TRUE, TeamRocketBaseB2F_HM09Held
	giveitem ITEM_HM09
	goto_if_eq VAR_RESULT, FALSE, TeamRocketBaseB2F_HM09BagFull
	setflag FLAG_DITTO_RECEIVED_HM09
	return

TeamRocketBaseB2F_HM09Held::
	setflag FLAG_DITTO_RECEIVED_HM09
	return

@ A full bag does not lose the HM: it goes to the PC instead (Crystal has no such case).
TeamRocketBaseB2F_HM09BagFull::
	msgbox TeamRocketBaseB2F_Text_HM09BagFull, MSGBOX_DEFAULT
	addpcitem ITEM_HM09
	setflag FLAG_DITTO_RECEIVED_HM09
	return

@ The locked door (14-15, 12): opens with the HAIL GIOVANNI password from B3F.
TeamRocketBaseB2F_LockedDoor::
	lockall
	goto_if_set FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN, TeamRocketBaseB2F_LockedDoorOpen
	goto_if_set FLAG_JOHTO_A6_LEARNED_HAIL_GIOVANNI, TeamRocketBaseB2F_KnowsPassword
	msgbox TeamRocketBaseB2F_Text_DoorNoPassword, MSGBOX_DEFAULT
	releaseall
	end

TeamRocketBaseB2F_KnowsPassword::
	msgbox TeamRocketBaseB2F_Text_DoorKnowPassword, MSGBOX_DEFAULT
	playse SE_DOOR
	setmetatile 14, 12, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 15, 12, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 14, 13, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 15, 13, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	special DrawWholeMapView
	setflag FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN
	waitse
	releaseall
	end

TeamRocketBaseB2F_LockedDoorOpen::
	releaseall
	end

TeamRocketBaseB2F_TransmitterScript::
	lockall
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, TeamRocketBaseB2F_TransmitterOff
	msgbox TeamRocketBaseB2F_Text_B2FTransmitter, MSGBOX_DEFAULT
	releaseall
	end

TeamRocketBaseB2F_TransmitterOff::
	msgbox TeamRocketBaseB2F_Text_B2FDeactivateTransmitter, MSGBOX_DEFAULT
	releaseall
	end

@ Crystal's walk is 6 (or 5) steps, which leaves a Game Boy's screen; 9 leaves this one.
TeamRocketBaseB2F_Movement_LanceLeavesAfterHeal:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_Movement_PlayerApproachesBossF:
	walk_down
	walk_down
	walk_down
	face_right
	step_end

TeamRocketBaseB2F_Movement_BossFApproachesPlayer:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_down
	step_end

TeamRocketBaseB2F_Movement_GruntApproachesPlayer:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB2F_Movement_DragoniteAttacks:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ Crystal's jump_step is two tiles: with one she and her grunt end on the same tile.
TeamRocketBaseB2F_Movement_BossFHit:
	lock_facing_direction
	jump_2_right
	unlock_facing_direction
	step_end

TeamRocketBaseB2F_Movement_BossFFacesPlayer:
	walk_slow_down
	face_left
	step_end

TeamRocketBaseB2F_Movement_LanceApproachesBossF:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_Movement_BossFBattlesPlayer:
	walk_fast_left
	step_end

TeamRocketBaseB2F_Movement_GruntBattlesLance:
	walk_fast_left
	step_end

TeamRocketBaseB2F_Movement_GruntProtectsBossF:
	walk_fast_left
	walk_fast_up
	face_left
	step_end

TeamRocketBaseB2F_Movement_LanceChecksPlayer:
	walk_right
	walk_right
	face_down
	step_end

TeamRocketBaseB2F_Movement_LanceApproachesMachine:
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB2F_Movement_PlayerFollowsLance:
	delay_1
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB2F_Movement_LancePaces:
	delay_8
	walk_left
	walk_left
	face_up
	delay_8
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	delay_8
	walk_left
	walk_left
	face_down
	step_end

TeamRocketBaseB2F_Movement_LanceApproachesElectrodes:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB2F_Movement_PlayerCantLeaveElectrodes:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB2F_Movement_PlayerCantGoRight:
	walk_left
	step_end

TeamRocketBaseB2F_Movement_LanceLeavesElectrodes:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB2F_Movement_LanceLeavesBase:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB2F_Text_ExecutiveFHoldIt:
	.string "Hold it right there!$"

TeamRocketBaseB2F_Text_BossFThrash:
	.string "We can't have a brat like you on the\n"
	.string "loose.\p"
	.string "It's harmful to TEAM ROCKET's pride, you\n"
	.string "see.\p"
	.string "However strong you may be, you can't\n"
	.string "take both of us at the same time.\p"
	.string "Sorry, baby. Now get ready to be\n"
	.string "thrashed.$"

TeamRocketBaseB2F_Text_LanceShareFun:
	.string "Hey! Don't be so selfish. Spread the fun\n"
	.string "around.$"

TeamRocketBaseB2F_Text_BossDontMeddle:
	.string "What? You had an accomplice?\p"
	.string "Where is your sense of honor?\p"
	.string "As the interim boss in place of\n"
	.string "GIOVANNI, I'll show you how wrong it is\l"
	.string "to meddle with TEAM ROCKET!$"

TeamRocketBaseB2F_Text_BossWin:
	.string "Tch, you really are strong.\p"
	.string "It's too bad.\p"
	.string "If you were to join TEAM ROCKET, you\n"
	.string "could become an EXECUTIVE.$"

TeamRocketBaseB2F_Text_BossRetreat:
	.string "…This hideout is done for…\p"
	.string "But that's fine. The broadcast\n"
	.string "experiment was a total success.\p"
	.string "It doesn't matter what happens to this\n"
	.string "hideout now.\p"
	.string "We have much bigger plans.\p"
	.string "You'll come to appreciate TEAM ROCKET's\n"
	.string "true power soon enough.\p"
	.string "Enjoy yourself while you can…\p"
	.string "Fufufufu…$"

TeamRocketBaseB2F_Text_LancePostBattle:
	.string "LANCE: That did it. We defeated all the\n"
	.string "ROCKETS here.\p"
	.string "But I'm concerned about the young guy\n"
	.string "I battled in the process…$"

TeamRocketBaseB2F_Text_LancePowerOff:
	.string "Sorry, {PLAYER}. I saw how well you were\n"
	.string "doing, so I just hung back.\p"
	.string "Now all there is left to do is to turn\n"
	.string "off that odd radio signal.$"

TeamRocketBaseB2F_Text_LanceElectrodeFaint:
	.string "It's this machine that's causing all the\n"
	.string "problems.\p"
	.string "I don't see a switch on it…\p"
	.string "We have no choice. We have to make all\n"
	.string "the ELECTRODE faint.\p"
	.string "That should stop this machine from\n"
	.string "transmitting that strange signal.\p"
	.string "It's no fault of the POKéMON, so it\n"
	.string "makes me feel guilty.\p"
	.string "{PLAYER}, let's split the job.$"

TeamRocketBaseB2F_Text_LancesSide:
	.string "LANCE: Leave this side to me.$"

TeamRocketBaseB2F_Text_LanceElectrodeDone:
	.string "LANCE: That odd signal has finally\n"
	.string "stopped.\p"
	.string "The LAKE should be back to normal.\p"
	.string "You're the hero! Let me thank you on\n"
	.string "behalf of all the POKéMON.\p"
	.string "Oh, yes. You should take this.\p"
	.string "I found it here, but I don't have any\n"
	.string "need for it.$"

TeamRocketBaseB2F_Text_LanceWhirlpool:
	.string "That's WHIRLPOOL. Teach it to a POKéMON\n"
	.string "to get across wild water.\p"
	.string "But keep this in mind.\p"
	.string "You can use that out of battle only\n"
	.string "with the BADGE from MAHOGANY GYM.$"

TeamRocketBaseB2F_Text_LanceMonMaster:
	.string "{PLAYER}…\p"
	.string "The journey to becoming the POKéMON\n"
	.string "MASTER is long and difficult.\p"
	.string "Knowing that, will you keep going?\p"
	.string "…\p"
	.string "I see. No, you're right.\p"
	.string "If you would give up that easily, you\n"
	.string "would have never chased that dream in\l"
	.string "the first place.\p"
	.string "I look forward to seeing you again!$"

TeamRocketBaseB2F_Text_DoorNoPassword:
	.string "The door's closed…\p"
	.string "It needs a password to open.$"

TeamRocketBaseB2F_Text_DoorKnowPassword:
	.string "The door's closed…\p"
	.string "{PLAYER} entered the password.\p"
	.string "The door opened!$"

TeamRocketBaseB2F_Text_B2FTransmitter:
	.string "It's the radio transmitter that's\n"
	.string "sending the sinister signal.\p"
	.string "It's working at full capacity.$"

TeamRocketBaseB2F_Text_B2FDeactivateTransmitter:
	.string "The radio transmitter has finally\n"
	.string "stopped its evil broadcast.$"

TeamRocketBaseB2F_Text_LanceHealsText1:
	.string "LANCE: Are you all right?\p"
	.string "Your POKéMON are hurt and tired.\p"
	.string "Here, give them some of my medicine.$"

TeamRocketBaseB2F_Text_LanceHealsText2:
	.string "LANCE: {PLAYER}, let's give it our best\n"
	.string "for POKéMON.$"


@ Project Ditto: NEW LINE for Sasha's review
TeamRocketBaseB2F_Text_HM09BagFull:
	.string "LANCE: Your BAG is full.\n"
	.string "I'll have the HM sent to your PC.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TeamRocketBaseB2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop1Scene, SCENE_TEAMROCKETBASEB2F_LANCE_HEALS
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop2Scene, SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop3Scene, SCENE_TEAMROCKETBASEB2F_ELECTRODES
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop4Scene, SCENE_TEAMROCKETBASEB2F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, TeamRocketBaseB2FTransmitterDoorCallback
@ Crystal trigger not placed: (5, 14) SCENE_TEAMROCKETBASEB2F_LANCE_HEALS -> LanceHealsScript1
@ Crystal trigger not placed: (4, 13) SCENE_TEAMROCKETBASEB2F_LANCE_HEALS -> LanceHealsScript2
@ Crystal trigger not placed: (14, 11) SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS -> RocketBaseBossFLeft
@ Crystal trigger not placed: (15, 11) SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS -> RocketBaseBossFRight
@ Crystal trigger not placed: (14, 12) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseCantLeaveScript
@ Crystal trigger not placed: (15, 12) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseCantLeaveScript
@ Crystal trigger not placed: (12, 3) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseLancesSideScript
@ Crystal trigger not placed: (12, 10) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseLancesSideScript
@ Crystal trigger not placed: (12, 11) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseLancesSideScript

TeamRocketBaseB2F_TrainerGruntM17::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_17, TeamRocketBaseB2F_GruntM17SeenText, TeamRocketBaseB2F_GruntM17BeatenText
	msgbox TeamRocketBaseB2F_GruntM17AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB2F_TrainerGruntM18::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_18, TeamRocketBaseB2F_GruntM18SeenText, TeamRocketBaseB2F_GruntM18BeatenText
	msgbox TeamRocketBaseB2F_GruntM18AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB2F_TrainerGruntM19::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_19, TeamRocketBaseB2F_GruntM19SeenText, TeamRocketBaseB2F_GruntM19BeatenText
	msgbox TeamRocketBaseB2F_GruntM19AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB2F_GruntM17SeenText:
	.string "The door won't open?\p"
	.string "Well, duh. It has to have a password\n"
	.string "that only TEAM ROCKET knows.$"

TeamRocketBaseB2F_GruntM17BeatenText:
	.string "What? I lost?$"

TeamRocketBaseB2F_GruntM17AfterBattleText:
	.string "Heh, I'm just a GRUNT.\p"
	.string "I don't know the password. Too bad for\n"
	.string "you.$"

TeamRocketBaseB2F_GruntM18SeenText:
	.string "Oh, a kid? I don't really like this, but\n"
	.string "eliminate you I must.$"

TeamRocketBaseB2F_GruntM18BeatenText:
	.string "I knew I'd lose…$"

TeamRocketBaseB2F_GruntM18AfterBattleText:
	.string "I got wiped out on the last mission by a\n"
	.string "kid too.\p"
	.string "When we were abducting POKéMON, this\n"
	.string "kid with long red hair and mean-looking\l"
	.string "eyes just creamed me…$"

TeamRocketBaseB2F_GruntM19SeenText:
	.string "You rotten little pest!$"

TeamRocketBaseB2F_GruntM19BeatenText:
	.string "Grrrr…$"

TeamRocketBaseB2F_GruntM19AfterBattleText:
	.string "Heh, only the boss knows the password\n"
	.string "for that door.\p"
	.string "Where's the boss? Who knows? Go look\n"
	.string "for yourself.$"
@ END ditto:import_crystal_events
