
@ Hand scripts (Project Ditto, Johto area 6). Crystal's TeamRocketBaseB3F.asm. Local ids: 1 Lance,
@ 2 the executive (in his office from the start, walks out to meet the player), 3 the Murkrow (a stand-in sprite), 4 the Slowpoke Tail grunt,
@ 5 the Raticate Tail grunt, 6-7 scientists, 8 a Rocket, 9 the rival. VAR_JOHTO_A6_B3F_SCENE:
@ 0 Lance gets the passwords, 1 the rival, 2 the executive, 3 done.
TeamRocketBaseB3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TeamRocketBaseB3F_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, TeamRocketBaseB3F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TeamRocketBaseB3F_OnFrame
	.byte 0

TeamRocketBaseB3F_OnFrame:
	map_script_2 VAR_JOHTO_A6_B3F_SCENE, 0, TeamRocketBaseB3F_LanceGetPasswordScript
	.2byte 0

@ Four stairs lead down here. Crystal's LANCE waits by the bottom right one (27,14) whichever is
@ taken; by another he would talk from off screen, so he waits beside the stairs that were used.
TeamRocketBaseB3F_OnTransition:
	call_if_eq VAR_JOHTO_A6_B3F_SCENE, 0, TeamRocketBaseB3F_PlaceLance
	end

TeamRocketBaseB3F_PlaceLance:
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8005, 10, TeamRocketBaseB3F_PlaceLanceDone @ bottom right: where he stands
	goto_if_ge VAR_0x8004, 10, TeamRocketBaseB3F_PlaceLanceTopRight
	goto_if_ge VAR_0x8005, 4, TeamRocketBaseB3F_PlaceLanceLowerLeft
	setobjectxyperm 1, 1, 2
	return

TeamRocketBaseB3F_PlaceLanceLowerLeft:
	setobjectxyperm 1, 1, 6
	return

TeamRocketBaseB3F_PlaceLanceTopRight:
	setobjectxyperm 1, 25, 2
TeamRocketBaseB3F_PlaceLanceDone:
	return

TeamRocketBaseB3F_OnLoad::
	goto_if_set FLAG_JOHTO_A6_OFFICE_DOOR_OPEN, TeamRocketBaseB3F_OpenOfficeDoor
	end

TeamRocketBaseB3F_OpenOfficeDoor::
	setmetatile 10, 8, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 11, 8, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 10, 9, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 11, 9, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	end

TeamRocketBaseB3F_ObjectEvent::
	end

TeamRocketBaseB3F_LanceGetPasswordScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	delay 5
	applymovement 3, Common_Movement_FaceRight
	waitmovement 0
	delay 20
	applymovement 1, TeamRocketBaseB3F_Movement_LanceApproachesPlayer
	waitmovement 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8005, 10, TeamRocketBaseB3F_LanceOtherStairs
	msgbox TeamRocketBaseB3F_Text_LanceGetPassword, MSGBOX_DEFAULT
	closemessage
	applymovement 1, TeamRocketBaseB3F_Movement_LanceLeaves
	waitmovement 0
	removeobject 1
	goto TeamRocketBaseB3F_LanceGone

TeamRocketBaseB3F_LanceOtherStairs::
	msgbox TeamRocketBaseB3F_Text_LanceGetPasswordElsewhere, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 1
	fadescreen FADE_FROM_BLACK
TeamRocketBaseB3F_LanceGone::
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B3F_LANCE_PASSWORDS
	setvar VAR_JOHTO_A6_B3F_SCENE, 1
	releaseall
	end

@ The rival (Crystal's SILVER, here only a conversation and a shove): no battle.
TeamRocketBaseB3F_RivalScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 0
	clearflag FLAG_JOHTO_HIDE_RIVAL_TEAM_ROCKET_BASE
	addobject 9
	applymovement 9, TeamRocketBaseB3F_Movement_RivalEnter
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	msgbox TeamRocketBaseB3F_Text_RivalText, MSGBOX_DEFAULT
	closemessage
	playse SE_M_COMET_PUNCH
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_Movement_RivalShovesPlayer
	waitmovement 0
	applymovement 9, TeamRocketBaseB3F_Movement_RivalLeaves
	waitmovement 0
	removeobject 9
	setflag FLAG_JOHTO_HIDE_RIVAL_TEAM_ROCKET_BASE
	setvar VAR_JOHTO_A6_B3F_SCENE, 2
	fadedefaultbgm
	releaseall
	end

TeamRocketBaseB3F_BossLeft::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_Movement_PlayerApproachesBossLeft
	waitmovement 0
	goto TeamRocketBaseB3F_Boss

TeamRocketBaseB3F_BossRight::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_Movement_PlayerApproachesBossRight
	waitmovement 0
	goto TeamRocketBaseB3F_Boss

TeamRocketBaseB3F_Boss::
	delay 30
	applymovement 2, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement 2, Common_Movement_FaceDown
	waitmovement 0
	msgbox TeamRocketBaseB3F_Text_ExecutiveM4Before, MSGBOX_DEFAULT
	closemessage
	applymovement 2, TeamRocketBaseB3F_Movement_BossApproachesPlayer
	waitmovement 0
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_JOHTO_EXECUTIVEM_4, TeamRocketBaseB3F_Text_ExecutiveM4Beaten
	msgbox TeamRocketBaseB3F_Text_ExecutiveM4After, MSGBOX_DEFAULT
	closemessage
	applymovement 2, TeamRocketBaseB3F_Movement_BossHitsTable
	waitmovement 0
	playse SE_M_COMET_PUNCH
	applymovement 2, TeamRocketBaseB3F_Movement_BossLeaves
	waitmovement 0
	removeobject 2
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B3F_EXECUTIVE
	setvar VAR_JOHTO_A6_B3F_SCENE, 3
	fadedefaultbgm
	releaseall
	end

@ The Murkrow that knows the password: talking to it is how the player learns HAIL GIOVANNI.
TeamRocketBaseB3F_RocketBaseMurkrow::
	lock
	faceplayer
	msgbox TeamRocketBaseB3F_Text_RocketBaseMurkrow, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A6_LEARNED_HAIL_GIOVANNI
	release
	end

TeamRocketBaseB3F_SlowpokeTailGrunt::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_5, TeamRocketBaseB3F_Text_GruntF5Seen, TeamRocketBaseB3F_Text_GruntF5Beaten
	msgbox TeamRocketBaseB3F_Text_GruntF5AfterBattle, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A6_LEARNED_SLOWPOKETAIL
	release
	end

TeamRocketBaseB3F_RaticateTailGrunt::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_28, TeamRocketBaseB3F_Text_GruntM28Seen, TeamRocketBaseB3F_Text_GruntM28Beaten
	msgbox TeamRocketBaseB3F_Text_GruntM28AfterBattle, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A6_LEARNED_RATICATE_TAIL
	release
	end

@ The locked office door (10-11, 9): opens once both tail-grunts' passwords are known.
TeamRocketBaseB3F_LockedDoor::
	lockall
	goto_if_set FLAG_JOHTO_A6_OFFICE_DOOR_OPEN, TeamRocketBaseB3F_LockedDoorDone
	goto_if_unset FLAG_JOHTO_A6_LEARNED_SLOWPOKETAIL, TeamRocketBaseB3F_NeedsPassword
	goto_if_unset FLAG_JOHTO_A6_LEARNED_RATICATE_TAIL, TeamRocketBaseB3F_NeedsPassword
	msgbox TeamRocketBaseB3F_Text_LockedDoorOpenSesame, MSGBOX_DEFAULT
	playse SE_DOOR
	setmetatile 10, 8, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 11, 8, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 10, 9, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	setmetatile 11, 9, METATILE_Johto_Hideout_DOOR_OPEN, FALSE
	special DrawWholeMapView
	setflag FLAG_JOHTO_A6_OFFICE_DOOR_OPEN
	waitse
	releaseall
	end

TeamRocketBaseB3F_NeedsPassword::
	msgbox TeamRocketBaseB3F_Text_LockedDoorNeedsPassword, MSGBOX_DEFAULT
	releaseall
	end

TeamRocketBaseB3F_LockedDoorDone::
	releaseall
	end

TeamRocketBaseB3F_Movement_LanceApproachesPlayer:
	walk_right
	step_end

@ two steps more than Crystal's five: off this screen, not only off a Game Boy's
TeamRocketBaseB3F_Movement_LanceLeaves:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB3F_Movement_PlayerApproachesBossLeft:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB3F_Movement_PlayerApproachesBossRight:
	walk_up
	walk_up
	walk_left
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB3F_Movement_BossApproachesPlayer:
	walk_down
	step_end

TeamRocketBaseB3F_Movement_BossHitsTable:
	walk_fast_right
	walk_fast_right
	step_end

@ Crystal's fast_jump_step is two tiles; with one his way out runs through a wall
TeamRocketBaseB3F_Movement_BossLeaves:
	lock_facing_direction
	jump_2_left
	unlock_facing_direction
	delay_8
	delay_8
	walk_slow_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB3F_Movement_RivalEnter:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB3F_Movement_RivalLeaves:
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB3F_Movement_RivalShovesPlayer:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

TeamRocketBaseB3F_Text_LanceGetPassword:
	.string "LANCE: It takes two passwords to get\n"
	.string "into the boss's quarters.\p"
	.string "Those passwords are known only to a\n"
	.string "few ROCKETS.\p"
	.string "That ROCKET there very graciously told\n"
	.string "me so.\p"
	.string "{PLAYER}, let's go get the passwords.$"

@ Project Ditto: NEW LINE for Sasha's review
TeamRocketBaseB3F_Text_LanceGetPasswordElsewhere:
	.string "LANCE: It takes two passwords to get\n"
	.string "into the boss's quarters.\p"
	.string "Those passwords are known only to a\n"
	.string "few ROCKETS.\p"
	.string "A ROCKET downstairs very graciously\n"
	.string "told me so.\p"
	.string "{PLAYER}, let's go get the passwords.$"

TeamRocketBaseB3F_Text_RivalText:
	.string "…\p"
	.string "Didn't I tell you that I was going to\n"
	.string "destroy TEAM ROCKET?\p"
	.string "…Tell me, who was the guy in the cape\n"
	.string "who used dragon POKéMON?\p"
	.string "My POKéMON were no match at all.\p"
	.string "I don't care that I lost. I can beat him\n"
	.string "by getting stronger POKéMON.\p"
	.string "It's what he said that bothers me…\p"
	.string "He told me that I don't love and trust\n"
	.string "my POKéMON enough.\p"
	.string "I'm furious that I lost to a bleeding\n"
	.string "heart like him.\p"
	.string "…Humph! I don't have the time for the\n"
	.string "likes of you!$"

@ Project Ditto: NEW LINE for Sasha's review (third and fourth lines: GIOVANNI fell at SILPH CO.)
TeamRocketBaseB3F_Text_ExecutiveM4Before:
	.string "What? Who are you? This is the office\n"
	.string "of our leader, GIOVANNI.\p"
	.string "He has been away since SILPH CO. fell\n"
	.string "in KANTO.\p"
	.string "But we're certain he will be back some\n"
	.string "day to assume command again.\p"
	.string "That's why we're standing guard.\p"
	.string "I won't let anyone disturb this place!$"

TeamRocketBaseB3F_Text_ExecutiveM4Beaten:
	.string "I… I couldn't do a thing…\p"
	.string "GIOVANNI, please forgive me…$"

TeamRocketBaseB3F_Text_ExecutiveM4After:
	.string "No, I can't let this affect me.\p"
	.string "I have to inform the others…$"

TeamRocketBaseB3F_Text_RocketBaseMurkrow:
	.string "MURKROW: The password is…\p"
	.string "HAIL GIOVANNI.$"

TeamRocketBaseB3F_Text_GruntF5Seen:
	.string "Do I know the password?\p"
	.string "Maybe.\p"
	.string "But no weakling's going to get it!$"

TeamRocketBaseB3F_Text_GruntF5Beaten:
	.string "All right. Stop. I'll tell you.$"

TeamRocketBaseB3F_Text_GruntF5AfterBattle:
	.string "The password to the boss's room is\n"
	.string "SLOWPOKETAIL.\p"
	.string "But it's useless unless you have two\n"
	.string "passwords.$"

TeamRocketBaseB3F_Text_GruntM28Seen:
	.string "Hyuck-hyuck-hyuck!\p"
	.string "You're challenging me to a battle?\p"
	.string "Hah! You're nuts, but you have guts!\p"
	.string "I like that!\p"
	.string "If you can beat me, I'll tell you a\n"
	.string "password to the boss's room!$"

TeamRocketBaseB3F_Text_GruntM28Beaten:
	.string "Hyuck-hyuck-hyuck! You're good!$"

TeamRocketBaseB3F_Text_GruntM28AfterBattle:
	.string "Hyuck-hyuck-hyuck!\p"
	.string "The password to the boss's room…\p"
	.string "Uh…, I think it is RATICATE TAIL.$"

TeamRocketBaseB3F_Text_LockedDoorNeedsPassword:
	.string "The door's closed…\p"
	.string "It needs two passwords to open.$"

TeamRocketBaseB3F_Text_LockedDoorOpenSesame:
	.string "The door's closed…\p"
	.string "{PLAYER} entered the two passwords.\p"
	.string "The door opened!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TeamRocketBaseB3F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): TeamRocketBaseB3FLanceGetsPasswordScene, SCENE_TEAMROCKETBASEB3F_LANCE_GETS_PASSWORD
@ Crystal scene script not ported (story state): TeamRocketBaseB3FNoop1Scene, SCENE_TEAMROCKETBASEB3F_RIVAL_ENCOUNTER
@ Crystal scene script not ported (story state): TeamRocketBaseB3FNoop2Scene, SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS
@ Crystal scene script not ported (story state): TeamRocketBaseB3FNoop3Scene, SCENE_TEAMROCKETBASEB3F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, TeamRocketBaseB3FCheckGiovanniDoorCallback
@ Crystal trigger not placed: (10, 8) SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS -> RocketBaseBossLeft
@ Crystal trigger not placed: (11, 8) SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS -> RocketBaseBossRight
@ Crystal trigger not placed: (8, 10) SCENE_TEAMROCKETBASEB3F_RIVAL_ENCOUNTER -> RocketBaseRival

TeamRocketBaseB3F_TrainerScientistRoss::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_ROSS, TeamRocketBaseB3F_ScientistRossSeenText, TeamRocketBaseB3F_ScientistRossBeatenText
	msgbox TeamRocketBaseB3F_ScientistRossAfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB3F_TrainerScientistMitch::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_MITCH, TeamRocketBaseB3F_ScientistMitchSeenText, TeamRocketBaseB3F_ScientistMitchBeatenText
	msgbox TeamRocketBaseB3F_ScientistMitchAfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB3F_RocketScript::
	msgbox TeamRocketBaseB3F_RocketText, MSGBOX_NPC
	end

TeamRocketBaseB3F_Protein::
	finditem ITEM_PROTEIN
	end

TeamRocketBaseB3F_XSpecial::
	finditem ITEM_CALCIUM
	end

TeamRocketBaseB3F_FullHeal::
	finditem ITEM_FULL_HEAL
	end

TeamRocketBaseB3F_IceHeal::
	finditem ITEM_FULL_RESTORE
	end

TeamRocketBaseB3F_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

TeamRocketBaseB3F_OathScript::
	goto DittoJohto_EventScript_TeamRocketOath

TeamRocketBaseB3F_ScientistRossSeenText:
	.string "I used to work for SILPH, but now I run\n"
	.string "research for TEAM ROCKET.\p"
	.string "A meddlesome child like you needs to be\n"
	.string "punished.$"

TeamRocketBaseB3F_ScientistRossBeatenText:
	.string "A mere tactical error cost me…$"

TeamRocketBaseB3F_ScientistRossAfterBattleText:
	.string "A radio signal that drives POKéMON mad…\p"
	.string "My experiment is a complete success.\p"
	.string "My promotion is assured. This loss\n"
	.string "means absolutely nothing.$"

TeamRocketBaseB3F_ScientistMitchSeenText:
	.string "I don't care that POKéMON are hurt by\n"
	.string "our experiment.$"

TeamRocketBaseB3F_ScientistMitchBeatenText:
	.string "Thinking is my strong suit, not\n"
	.string "battling.$"

TeamRocketBaseB3F_ScientistMitchAfterBattleText:
	.string "If we turn up the power of our radio\n"
	.string "signal for broadcast nationwide…\p"
	.string "The very thought excites me!$"

TeamRocketBaseB3F_RocketText:
	.string "Urrggh… The guy in the cape is\n"
	.string "incredibly tough…$"
@ END ditto:import_crystal_events
